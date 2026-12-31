import json

import pytest

from openpilot.cereal import log
from openpilot.common.params import Params
from openpilot.system.webrtc.device import opview
from opendbc.car.structs import car


class FakeChannel:
  def __init__(self):
    self.sent = []

  def is_open(self):
    return True

  def send(self, data):
    self.sent.append(json.loads(data))
    return True


class FakeSubMaster:
  """hands the proxy one longitudinalPlanSP message per update"""
  def __init__(self):
    self.updated = {"longitudinalPlanSP": True}
    self.logMonoTime = {"longitudinalPlanSP": 1}
    self.valid = {"longitudinalPlanSP": True}
    self.green = False

  def update(self, _timeout):
    pass

  def __getitem__(self, service):
    ev = log.Event.new_message()
    ev.init(service).e2eAlerts.greenLightAlert = self.green
    return getattr(ev.as_reader(), service)


@pytest.fixture
def params(monkeypatch, tmp_path):
  # its own settings folder, so a run on a comma never touches the device's settings
  monkeypatch.setenv("PARAMS_ROOT", str(tmp_path))
  return Params(str(tmp_path))


@pytest.fixture
def proxy(params):
  p = opview.OpviewOutgoingMessageProxy(["longitudinalPlanSP"])
  p.params = params
  return p


def test_settings_follow_the_car(proxy, params):
  # no car seen yet
  assert proxy._opview_params()["OpenpilotLongitudinalControl"] is False
  cp = car.CarParams.new_message()
  cp.brand = "rivian"
  cp.openpilotLongitudinalControl = True
  params.put("CarParamsPersistent", cp.to_bytes(), block=True)
  out = proxy._opview_params()
  assert out["CarBrand"] == "rivian"
  assert out["OpenpilotLongitudinalControl"] is True


def test_sla_pause_and_torque_override(proxy, params):
  out = proxy._opview_params()
  assert out["SpeedLimitAssistPaused"] is False
  assert out["TorqueOverrideFriction"] is None

  params.put_bool("SpeedLimitAssistPaused", True, block=True)
  for key in ("EnforceTorqueControl", "CustomTorqueParams", "TorqueParamsOverrideEnabled"):
    params.put_bool(key, True, block=True)
  params.put("TorqueParamsOverrideFriction", 0.2, block=True)
  out = proxy._opview_params()
  assert out["SpeedLimitAssistPaused"] is True
  assert out["TorqueOverrideFriction"] == pytest.approx(0.2)
  json.dumps(out)


def test_green_light_is_sent_between_the_paced_messages(proxy, monkeypatch):
  now = [100.]
  monkeypatch.setattr(opview.time, "monotonic", lambda: now[0])
  channel = FakeChannel()
  proxy.channels = [channel]
  proxy.sm = FakeSubMaster()

  def plans():
    return [m["data"]["e2eAlerts"]["greenLightAlert"] for m in channel.sent if m["type"] == "longitudinalPlanSP"]

  proxy.update()
  now[0] += 0.05
  proxy.update()  # too soon for the next one
  assert plans() == [False]
  now[0] += 0.05
  proxy.sm.green = True
  proxy.update()
  assert plans() == [False, True]


def test_model_names(proxy, params, monkeypatch):
  link = [False]
  monkeypatch.setattr(opview, "link_on", lambda: link[0])
  out = proxy._opview_params()
  assert out["ModelName"] == f"{opview.DEFAULT_MODEL} (Default)"
  assert out["BigModelName"] == f"{opview.DEFAULT_BIG_MODEL} (Default)"
  link[0] = True  # Jetlink picks its own default
  assert proxy._opview_params()["BigModelName"] is None

  params.put("ModelManager_ActiveBundle", {"displayName": "Small One"}, block=True)
  params.put("ModelManager_ActiveBundleChestnut", {"displayName": "Big One"}, block=True)
  out = proxy._opview_params()
  assert (out["ModelName"], out["BigModelName"]) == ("Small One", "Big One")

  # the stock runner only runs the defaults, whatever is picked
  params.put("ModelRunnerTypeCache", opview.STOCK_RUNNER, block=True)
  assert proxy._opview_params()["ModelName"] == f"{opview.DEFAULT_MODEL} (Default)"


def test_model_message_says_which_model_made_it():
  ev = log.Event.new_message()
  ev.init("modelV2").big = True
  assert opview.opview_model(ev.as_reader().modelV2)["big"] is True
