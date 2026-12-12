"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.

# Approach profile for a lower speed limit ahead: slow down so the new limit + offset is reached AT the change point.
# Tuned offline (OpenpilotTools/speed-limit/sim_approach.py) against the planner's speed-cap braking and a 0.3 s
# actuator lag, with GPS up to 0.8 s old and the real sign up to 25 m before the map's change point: worst case
# +0.3 km/h at the sign, peak braking 0.8 m/s^2.
APPROACH_ACCEL = 0.8  # m/s^2 Braking rate the profile plans for.
APPROACH_T_LAG = 2.0  # s Planner tracking, actuator and GPS delay, covered as distance at the current speed.
APPROACH_D_MARGIN = 35.  # m Error in where the map puts the change point.

# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}
