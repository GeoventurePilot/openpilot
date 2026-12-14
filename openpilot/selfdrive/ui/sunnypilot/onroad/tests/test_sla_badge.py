"""The "SLA" badge under the speed limit sign on the big UI (issue #23): shown while Speed Limit Assist is engaged,
below the sign (or below the AHEAD box when that is showing), for both the km/h and mph signs.

Built without a window: every raylib draw call is recorded instead of drawn.
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

from openpilot.selfdrive.ui.sunnypilot.onroad import speed_limit as sl
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode

AssistState = sl.AssistState


class Recorder:
  def __init__(self, real):
    self._real = real
    self.texts = []  # (text, y)
    self.rects = []
    self.colors = []

  def draw_text_ex(self, font, text, pos, size, spacing, color):
    self.texts.append((text, pos.y))

  def draw_rectangle_rounded(self, rect, roundness, segments, color):
    self.rects.append(rect)
    self.colors.append(color)

  def __getattr__(self, name):
    if name.startswith("draw_"):
      return lambda *args, **kwargs: None
    return getattr(self._real, name)


@pytest.fixture
def render(monkeypatch):
  rec = Recorder(sl.rl)
  monkeypatch.setattr(sl, "rl", rec)
  monkeypatch.setattr(sl, "measure_text_cached", lambda font, text, size: SimpleNamespace(x=len(text) * size * 0.5, y=size))
  monkeypatch.setattr(ui_state, "speed_limit_mode", Mode.assist)

  def _render(state, *, metric=True, ahead=False, override=False):
    monkeypatch.setattr(ui_state, "is_metric", metric)
    r = sl.SpeedLimitRenderer.__new__(sl.SpeedLimitRenderer)
    r.font_bold = r.font_demi = r.font_norm = None
    r._pre_active_fade = SimpleNamespace(alpha=1.0)
    r._sla_fade = SimpleNamespace(alpha=1.0)
    r._draw_pre_active_arrow = lambda rect: None  # needs textures; not under test
    r.speed_limit_assist_state = state
    r.long_override = override
    r.speed_limit = r.speed_limit_last = r.speed_limit_final_last = 60.
    r.speed_limit_offset, r.speed = 0., 50.
    r.speed_limit_valid = r.speed_limit_last_valid = True
    r.speed_limit_source = sl.SpeedLimitSource.map
    r.speed_limit_ahead_valid, r.speed_limit_ahead, r.speed_limit_ahead_dist = ahead, 80., 300.
    rec.texts.clear()
    rec.rects.clear()
    rec.colors.clear()
    r._render(sl.rl.Rectangle(0, 0, 2160, 1080))
    return rec
  return _render


def _badge_y(rec):
  ys = [y for text, y in rec.texts if text == "SLA"]
  return ys[0] if ys else None


@pytest.mark.parametrize("state", [AssistState.pending, AssistState.adapting, AssistState.active])
def test_shown_while_engaged(render, state):
  assert _badge_y(render(state)) is not None


@pytest.mark.parametrize("state", [AssistState.disabled, AssistState.inactive, AssistState.preActive])
def test_hidden_otherwise(render, state):
  assert _badge_y(render(state)) is None


@pytest.mark.parametrize("metric", [True, False])
def test_below_the_sign_in_both_units(render, metric):
  width = sl.UI_CONFIG.set_speed_width_metric if metric else sl.UI_CONFIG.set_speed_width_imperial
  sign_top, sign_height = 45 - 6, sl.UI_CONFIG.set_speed_height + 12
  bottom = sign_top + sign_height / 2 + (width + 18) / 2 if metric else sign_top + sign_height
  rec = render(AssistState.active, metric=metric)
  badge = rec.rects[-1]
  assert badge.y == bottom + sl.SLA_BADGE_GAP
  sign_center_x = 60 + width + 30 - 6 + width / 2
  assert badge.x + badge.width / 2 == sign_center_x


def test_below_the_ahead_box(render):
  without = render(AssistState.active).rects[-1].y
  rec = render(AssistState.active, ahead=True)
  assert "AHEAD" in [t for t, _ in rec.texts]
  assert rec.rects[-1].y > without + sl.AHEAD_BOX_HEIGHT - 20


def test_override_color(render):
  # green normally; the override color, as on the SCC badges, while the accelerator overrides
  green = render(AssistState.active).colors[-1]
  assert (green.r, green.g, green.b) == (0, 255, 0)
  over = render(AssistState.active, override=True).colors[-1]
  assert (over.r, over.g, over.b) == (sl.COLORS.OVERRIDE.r, sl.COLORS.OVERRIDE.g, sl.COLORS.OVERRIDE.b)
