"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

# A realistic calendar time (December 2026) for unixTimestampMillis, as the GPS daemons publish it.
GPS_UNIX_MILLIS = 1_797_000_000_000


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  cruise_speed_limit = random.uniform(0, 120)
  live_map_data_limit = random.uniform(0, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
  }, mocker)
  # Real GPS messages carry calendar time in unixTimestampMillis and are stamped with time.monotonic() in
  # logMonoTime. Use both as they really are: a stub with monotonic time in unixTimestampMillis hid a bug.
  gps_data = create_mock({
    'unixTimestampMillis': GPS_UNIX_MILLIS,
  }, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
    'gpsLocation': gps_data,
  }[key]
  sm_mock.logMonoTime = {'gpsLocation': int(time.monotonic() * 1e9)}
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    gps_age = 2 * LIMIT_MAX_MAP_DATA_AGE
    sm_mock['gpsLocation'].unixTimestampMillis = GPS_UNIX_MILLIS - gps_age * 1e3
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - gps_age) * 1e9)}
    resolver._get_from_map_data(sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
    assert resolver.distance_solutions[SpeedLimitSource.map] == 0.

  def test_recent_map_data_used(self, resolver_class, mocker):
    # A fresh fix (published 0.5 s ago) with calendar time in unixTimestampMillis must count as fresh.
    resolver = resolver_class()
    resolver.policy = Policy.map_data_only
    sm_mock = setup_sm_mock(mocker)
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    resolver.update(20., sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == sm_mock['liveMapDataSP'].speedLimit

  @parameterized.expand([(50., True), (2000., False)], names=["distance", "expect_switch"])
  def test_lower_limit_ahead_switches_within_braking_distance(self, resolver_class, distance, expect_switch, mocker):
    # 80 km/h zone, 60 km/h ahead, driving at 80 km/h with a 0.5 s old fix. Within braking distance the resolver
    # must switch to the lower limit early; far away it must not. Before the clock fix the distance to the next
    # limit came out huge, so the early switch never happened (confirmed on a recorded drive).
    v_ego = 80 / 3.6
    resolver = resolver_class()
    resolver.policy = Policy.map_data_only
    sm_mock = setup_sm_mock(mocker)
    lmd = sm_mock['liveMapDataSP']
    lmd.speedLimit, lmd.speedLimitValid = 80 / 3.6, True
    lmd.speedLimitAhead, lmd.speedLimitAheadValid, lmd.speedLimitAheadDistance = 60 / 3.6, True, distance
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    resolver.update(v_ego, sm_mock)
    if expect_switch:
      assert resolver.limit_solutions[SpeedLimitSource.map] == lmd.speedLimitAhead
      assert 0. < resolver.distance_solutions[SpeedLimitSource.map] < distance
    else:
      assert resolver.limit_solutions[SpeedLimitSource.map] == lmd.speedLimit
      assert resolver.distance_solutions[SpeedLimitSource.map] == 0.
