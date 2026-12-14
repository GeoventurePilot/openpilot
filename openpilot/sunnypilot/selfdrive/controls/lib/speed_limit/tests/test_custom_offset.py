"""
Custom speed limit offset table (issue #23): drive-at speeds per limit, a floor on the percentage for higher limits,
interpolation between table entries.
"""
import math

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import KPH_LIMITS, MPH_LIMITS, MAX_INCREASE, \
  effective_percentages, lowest_drive_at, max_drive_at, offset_for, param_name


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

  def test_extrapolated_outside_table(self):
    # 140 -> 154 (+10%) and 150 -> 168 (+12%): increments 14 and 18, so 4 more per 10 km/h beyond the table.
    pct = effective_percentages(_table(KPH_LIMITS, {140: 154, 150: 168}), KPH_LIMITS)
    assert math.isclose(offset_for(160., pct, KPH_LIMITS), 22.)
    assert math.isclose(offset_for(200., pct, KPH_LIMITS), 38.)  # +19%
    assert math.isclose(offset_for(250., pct, KPH_LIMITS), 250 * MAX_INCREASE)  # 58 would be +23%: capped at 20%
    # below the table: 20 -> 24 (+4, 20%) raises 30 to 36 (+6), so the line gives +2 at 10 km/h
    pct = effective_percentages(_table(KPH_LIMITS, {20: 24, 30: 34}), KPH_LIMITS)
    assert math.isclose(offset_for(10., pct, KPH_LIMITS), 2.)
    # never negative: 20 -> 20 and 30 -> 36 would extrapolate below zero at 10 km/h
    pct = effective_percentages(_table(KPH_LIMITS, {30: 36}), KPH_LIMITS)
    assert offset_for(10., pct, KPH_LIMITS) == 0.

  def test_no_settings_beyond_table_adds_nothing(self):
    pct = effective_percentages(_table(MPH_LIMITS, {}), MPH_LIMITS)
    assert offset_for(100., pct, MPH_LIMITS) == 0. and offset_for(5., pct, MPH_LIMITS) == 0.

  def test_flat_percentage_carries_beyond_table(self):
    pct = effective_percentages(_table(MPH_LIMITS, {10: 11}), MPH_LIMITS)  # +10% everywhere via the floor
    assert math.isclose(offset_for(100., pct, MPH_LIMITS), 10.)
    assert math.isclose(offset_for(5., pct, MPH_LIMITS), 0.5)

  def test_mph_table(self):
    pct = effective_percentages(_table(MPH_LIMITS, {25: 28, 45: 49}), MPH_LIMITS)
    assert math.isclose(offset_for(25., pct, MPH_LIMITS), 3.)
    assert math.isclose(offset_for(45., pct, MPH_LIMITS), 45 * 0.12)  # 49 is +8.9%, raised to the 12% floor

  def test_param_names_and_ranges(self):
    assert param_name(True, 60) == "SpeedLimitCustomKph60"
    assert param_name(False, 95) == "SpeedLimitCustomMph95"
    assert MPH_LIMITS[-1] == 95
    assert max_drive_at(50) == 60
    assert max_drive_at(25) == 30

  def test_lowest_drive_at_starts_where_a_setting_takes_effect(self):
    # The table on Geomglot's 3X: 60 -> 70 (+16.7%) overrides 70 -> 72, so the 70 control starts at 81 (81.7 rounded
    # down, as the truck drives it), + gives 83.
    drive_at = _table(KPH_LIMITS, {20: 22, 60: 70, 70: 72})
    lowest = dict(zip(KPH_LIMITS, lowest_drive_at(drive_at, KPH_LIMITS), strict=True))
    assert lowest[20] == 20 and lowest[30] == 33 and lowest[60] == 66  # a row's own setting doesn't raise itself
    assert lowest[70] == 81 and lowest[80] == 93 and lowest[150] == 175
    assert all(lowest[lim] <= max_drive_at(lim) for lim in KPH_LIMITS)
    # whatever the control shows is what's used: max(own, lowest) gives the same percentage as the floor rule
    pct = effective_percentages(drive_at, KPH_LIMITS)
    for lim, v, lo, p in zip(KPH_LIMITS, drive_at, lowest_drive_at(drive_at, KPH_LIMITS), pct, strict=True):
      assert 0. <= lim * (1 + p) - max(v, lo) < 1.
