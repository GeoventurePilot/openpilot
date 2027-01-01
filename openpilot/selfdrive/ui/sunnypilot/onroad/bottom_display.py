"""
The bottom center of the big UI's driving screen shows one of two things: the steering arc or the lane centering
indicator. A tap there swaps them.

The choice is the two settings that turn them on, "Steering Arc" and "Show Correction On Screen", so it is kept for the
next drive and there is nothing else to set. With both on, lane centering shows.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time
from enum import IntEnum

import raylib_nb as rl

from openpilot.common.params import Params
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.widgets import Widget

# the tap target, as fractions of the driving screen
TAP_WIDTH = 0.5
TAP_HEIGHT = 0.22

HOLD_S = 1.0  # the settings are saved and read back on other threads; until then a read can still give the old choice


class BottomDisplay(IntEnum):
  NONE = 0
  STEERING_ARC = 1
  LANE_CENTERING = 2


def shown_bottom_display() -> BottomDisplay:
  if ui_state.lane_centering_display and ui_state.lane_centering_enabled:
    return BottomDisplay.LANE_CENTERING
  if ui_state.torque_bar:
    return BottomDisplay.STEERING_ARC
  return BottomDisplay.NONE


class BottomDisplayButton(Widget):
  """Invisible tap target over the bottom center. It is only there while it has something to swap to: with Lane Centering
  off, or with neither display on, a tap opens the sidebar as it does on the rest of the screen."""

  def __init__(self):
    super().__init__()
    self._params = Params()
    self._chosen = BottomDisplay.NONE
    self._chosen_at = -HOLD_S

  @staticmethod
  def visible() -> bool:
    return ui_state.lane_centering_enabled and shown_bottom_display() != BottomDisplay.NONE

  @staticmethod
  def place(rect: rl.Rectangle) -> rl.Rectangle:
    w, h = rect.width * TAP_WIDTH, rect.height * TAP_HEIGHT
    return rl.Rectangle(rect.x + (rect.width - w) / 2, rect.y + rect.height - h, w, h)

  def update(self) -> None:
    if time.monotonic() - self._chosen_at < HOLD_S:
      self._apply()

  def _apply(self) -> None:
    ui_state.lane_centering_display = self._chosen == BottomDisplay.LANE_CENTERING
    ui_state.torque_bar = self._chosen == BottomDisplay.STEERING_ARC

  def swap(self) -> None:
    if not self.visible():
      return
    arc = shown_bottom_display() == BottomDisplay.STEERING_ARC
    self._chosen = BottomDisplay.LANE_CENTERING if arc else BottomDisplay.STEERING_ARC
    self._chosen_at = time.monotonic()
    self._apply()
    self._params.put_bool("LaneCenteringDisplay", ui_state.lane_centering_display)
    self._params.put_bool("TorqueBar", ui_state.torque_bar)

  def _handle_mouse_release(self, mouse_pos) -> None:
    super()._handle_mouse_release(mouse_pos)
    self.swap()

  def _render(self, rect: rl.Rectangle) -> None:
    pass
