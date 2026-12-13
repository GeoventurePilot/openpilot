"""
Custom speed limit offset table (issue #23): drive-at speeds per limit, a floor on the percentage for higher limits,
interpolation between table entries.
"""
import math

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import KPH_LIMITS, MPH_LIMITS, MAX_INCREASE, \
  effective_percentages, max_drive_at, offset_for, param_name


def _table(limits, overrides):
  return [float(overrides.get(limit, limit)) for limit in limits]


class TestCustomOffset:
  def test_defaults_add_nothing(self):
    pct = effective_percentages(_table(KPH_LIMITS, {}), KPH_LIMITS)
    assert all(p == 0. for p in pct)
    assert offset_for(60., pct, KPH_LIMITS) == 0.

  def test_entry_used_as_set(self):
    pct = effective_percentages(_table(KPH_LIMITS, {60: 66}), KPH_LIMITS)
    assert math.isclose(offset_for(60., pct, KPH_LIMITS), 6.)
    assert offset_for(50., pct, KPH_LIMITS) == 0.  # lower limits are unaffected

  def test_floor_raises_higher_limits(self):
    # 50 -> 55 is +10%: every higher limit gets at least +10%; one already set higher keeps its own value.
    pct = effective_percentages(_table(KPH_LIMITS, {50: 55, 100: 116}), KPH_LIMITS)
    assert math.isclose(offset_for(80., pct, KPH_LIMITS), 8.)
    assert math.isclose(offset_for(100., pct, KPH_LIMITS), 16.)
    assert math.isclose(offset_for(120., pct, KPH_LIMITS), 120 * 0.16)  # the floor is now 16%

  def test_values_clipped_to_range(self):
    pct = effective_percentages(_table(KPH_LIMITS, {40: 30, 60: 90}), KPH_LIMITS)
    assert pct[KPH_LIMITS.index(40)] == 0.
    assert pct[KPH_LIMITS.index(60)] == MAX_INCREASE

  def test_interpolated_between_entries(self):
    pct = effective_percentages(_table(KPH_LIMITS, {40: 44, 50: 56}), KPH_LIMITS)
    assert math.isclose(offset_for(45., pct, KPH_LIMITS), 5.)

  def test_outside_table_uses_end_percentage(self):
    pct = effective_percentages(_table(KPH_LIMITS, {20: 24, 150: 165}), KPH_LIMITS)
    assert math.isclose(offset_for(10., pct, KPH_LIMITS), 2.)  # 20%
    assert math.isclose(offset_for(160., pct, KPH_LIMITS), 160 * 0.2)  # the floor from 20 km/h carries up

  def test_mph_table(self):
    pct = effective_percentages(_table(MPH_LIMITS, {25: 28, 45: 49}), MPH_LIMITS)
    assert math.isclose(offset_for(25., pct, MPH_LIMITS), 3.)
    assert math.isclose(offset_for(45., pct, MPH_LIMITS), 45 * 0.12)  # 49 is +8.9%, raised to the 12% floor

  def test_param_names_and_ranges(self):
    assert param_name(True, 60) == "SpeedLimitCustomKph60"
    assert param_name(False, 85) == "SpeedLimitCustomMph85"
    assert max_drive_at(50) == 60
    assert max_drive_at(25) == 30
