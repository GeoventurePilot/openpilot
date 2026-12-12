"""
Speed Limit Assist on Rivian with openpilot longitudinal: cap mode (issue #23).

Assist never sets the set speed. It caps below the driver's own set speed at limit + offset, follows the approach
profile for a lower limit ahead, steps aside on any set-speed change until the next new limit, and lets go after the
map stops giving a limit for CAP_LIMIT_HOLD.
"""
from openpilot.cereal import custom
from opendbc.car.car_helpers import interfaces
from opendbc.car.rivian.values import CAR as RIVIAN
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.helpers import set_speed_limit_assist_availability
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist, CAP_LIMIT_HOLD, \
  DISABLED_GUARD_PERIOD, V_CRUISE_UNSET
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.common.test import OpenpilotTestCase

SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState
EventNameSP = custom.OnroadEventSP.EventName

MPH = CV.MPH_TO_MS
GUARD_FRAMES = int(DISABLED_GUARD_PERIOD / DT_MDL) + 2


def _rivian_interface(params, op_long: bool):
  CarInterface = interfaces[RIVIAN.RIVIAN_R1]
  CP = CarInterface.get_non_essential_params(RIVIAN.RIVIAN_R1)
  CP_SP = CarInterface.get_non_essential_params_sp(CP, RIVIAN.RIVIAN_R1)
  CI = CarInterface(CP, CP_SP)
  CI.CP.openpilotLongitudinalControl = op_long
  sunnypilot_interfaces.setup_interfaces(CI, params)
  return CI


class TestRivianAvailability(OpenpilotTestCase):
  def setup_method(self):
    self.params = Params()
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)

  def test_allowed_with_openpilot_longitudinal(self):
    CI = _rivian_interface(self.params, op_long=True)
    assert set_speed_limit_assist_availability(CI.CP, CI.CP_SP, self.params)
    assert self.params.get("SpeedLimitMode", return_default=True) == Mode.assist

  def test_blocked_with_stock_longitudinal(self):
    CI = _rivian_interface(self.params, op_long=False)
    assert not set_speed_limit_assist_availability(CI.CP, CI.CP_SP, self.params)
    assert self.params.get("SpeedLimitMode", return_default=True) == Mode.warning


class TestRivianCapMode(OpenpilotTestCase):
  def setup_method(self):
    self.params = Params()
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    CI = _rivian_interface(self.params, op_long=True)
    self.sla = SpeedLimitAssist(CI.CP, CI.CP_SP)
    self.events_sp = EventsSP()
    self.alerts = 0

  def step(self, n=1, *, v_ego, cluster, limit, final=None, approach=0., next_final=0., long_enabled=True):
    final = limit if final is None else final
    for _ in range(n):
      self.events_sp.clear()
      self.sla.update(long_enabled, False, v_ego, 0., cluster, limit, final, final > 0., 0., self.events_sp, approach, next_final)
      self.alerts += EventNameSP.speedLimitActive in self.events_sp.events

  def engage(self, *, v_ego, cluster, limit):
    self.step(GUARD_FRAMES, v_ego=v_ego, cluster=cluster, limit=limit)

  def test_cap_mode_selected(self):
    assert self.sla.cap_mode
    assert self.sla.enabled

  def test_caps_below_set_speed_with_one_alert(self):
    self.engage(v_ego=70 * MPH, cluster=70 * MPH, limit=50 * MPH)
    assert self.sla.state == SpeedLimitAssistState.adapting  # above the cap: slowing down
    assert self.sla.output_v_target == 50 * MPH
    self.step(100, v_ego=50 * MPH, cluster=70 * MPH, limit=50 * MPH)
    assert self.sla.state == SpeedLimitAssistState.active
    assert self.alerts == 1

  def test_no_alert_when_limit_above_set_speed(self):
    # The planner takes the lower of the set speed and Assist's target, so a higher limit never speeds the truck up.
    self.engage(v_ego=40 * MPH, cluster=40 * MPH, limit=55 * MPH)
    assert self.sla.output_v_target == 55 * MPH
    assert self.alerts == 0

  def test_set_speed_change_steps_aside_until_next_limit(self):
    self.engage(v_ego=50 * MPH, cluster=70 * MPH, limit=50 * MPH)
    self.step(v_ego=50 * MPH, cluster=71 * MPH, limit=50 * MPH)
    assert self.sla.state == SpeedLimitAssistState.inactive
    assert self.sla.output_v_target == V_CRUISE_UNSET
    self.step(200, v_ego=60 * MPH, cluster=71 * MPH, limit=50 * MPH)
    assert self.sla.state == SpeedLimitAssistState.inactive  # same limit: stays aside
    self.step(v_ego=60 * MPH, cluster=71 * MPH, limit=45 * MPH)
    assert self.sla.state in (SpeedLimitAssistState.active, SpeedLimitAssistState.adapting)
    assert self.sla.output_v_target == 45 * MPH

  def test_engaging_is_not_a_set_speed_change(self):
    # The set speed settles while cruise engages; that must not step Assist aside.
    self.step(v_ego=50 * MPH, cluster=48 * MPH, limit=45 * MPH)
    self.step(v_ego=50 * MPH, cluster=50 * MPH, limit=45 * MPH)
    self.step(GUARD_FRAMES, v_ego=50 * MPH, cluster=50 * MPH, limit=45 * MPH)
    assert self.sla.state != SpeedLimitAssistState.inactive
    assert self.sla.output_v_target == 45 * MPH

  def test_map_dropout_holds_then_lets_go(self):
    self.engage(v_ego=45 * MPH, cluster=70 * MPH, limit=45 * MPH)
    hold_frames = int(CAP_LIMIT_HOLD / DT_MDL)
    self.step(hold_frames - 5, v_ego=45 * MPH, cluster=70 * MPH, limit=0., final=45 * MPH)
    assert self.sla.output_v_target == 45 * MPH
    self.step(10, v_ego=45 * MPH, cluster=70 * MPH, limit=0., final=45 * MPH)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.output_v_target == V_CRUISE_UNSET  # the driver's own set speed applies

  def test_approach_profile_followed_once_below_cap(self):
    self.engage(v_ego=60 * MPH, cluster=70 * MPH, limit=60 * MPH)
    alerts = self.alerts
    # Lower limit announced far ahead: profile still above the current cap, nothing changes, no alert.
    self.step(v_ego=60 * MPH, cluster=70 * MPH, limit=60 * MPH, approach=80 * MPH, next_final=40 * MPH)
    assert self.sla.output_v_target == 60 * MPH
    assert self.alerts == alerts
    # Profile drops below the current cap: follow it, and alert once for the new limit.
    self.step(v_ego=60 * MPH, cluster=70 * MPH, limit=60 * MPH, approach=55 * MPH, next_final=40 * MPH)
    assert self.sla.output_v_target == 55 * MPH
    self.step(v_ego=55 * MPH, cluster=70 * MPH, limit=60 * MPH, approach=50 * MPH, next_final=40 * MPH)
    assert self.sla.output_v_target == 50 * MPH
    assert self.alerts == alerts + 1

  def test_approach_lifts_step_aside(self):
    self.engage(v_ego=60 * MPH, cluster=70 * MPH, limit=60 * MPH)
    self.step(v_ego=60 * MPH, cluster=72 * MPH, limit=60 * MPH)
    assert self.sla.state == SpeedLimitAssistState.inactive
    self.step(v_ego=60 * MPH, cluster=72 * MPH, limit=60 * MPH, approach=55 * MPH, next_final=40 * MPH)
    assert self.sla.output_v_target == 55 * MPH

  def test_disengaged(self):
    self.engage(v_ego=60 * MPH, cluster=70 * MPH, limit=50 * MPH)
    self.step(v_ego=60 * MPH, cluster=70 * MPH, limit=50 * MPH, long_enabled=False)
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET
