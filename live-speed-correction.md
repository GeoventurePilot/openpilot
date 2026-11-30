# Live Learning Speed Correction

**Applies to:** any car where sunnypilot controls the speed (openpilot longitudinal control). On a Rivian R1T / R1S that needs the xnor longitudinal harness (xnor.shop).

Wheel speed is not the true speed. Tyre size, wear and pressure all shift it, so a car set to 70 can quietly hold 68 or 72. Live Learning Speed Correction lets the car learn how far its wheel speed is from GPS, then aims the cruise set speed at the GPS figure instead.

**Where it has landed:** the GeoventurePilot `dev` and `dev-a` branches. Not on AdventurePilot yet.

---

## What it does

With it on, the car compares its wheel speed with GPS during ordinary steady cruising and learns the difference. It then adds that difference to the cruise target, so the speed you set is the speed you actually travel at.

On a comma 3 / 3X with **Speedometer: Always Display True Speed** also on, the speedometer is corrected the same way, so the number on screen, the speed being held and GPS all agree. The comma 4 always shows the dash cluster's speed, so there only the cruise target is corrected.

On a stock car the learned difference is usually 0 and nothing changes. It earns its keep after a tyre change, on worn tyres, or with non-standard tyre sizes.

---

## Turning it on

1. Park the car. The settings can only be changed while parked (OffRoad).
2. Open the **Cruise** menu on the device, or the **Cruise** page in Sunnylink.
3. Turn on **Live Learning Speed Correction**. It is off by default.

A second setting then appears: **Speed Correction Offset**, from -5 to +5. This is what has been learned so far, in whole km/h (on a car set to mph the device also shows the mph it amounts to, for example "+2 km/h (+1.2 mph)"). Positive means the wheels read high. You can also set it by hand if you already know your tyre bias; learning carries on from your value.

Turning the setting on or off, or changing the offset by hand, takes effect after changing from OffRoad to OnRoad.

---

## When it learns

The car only learns when every one of these is true, so it ignores the moments when GPS and wheel speed are not comparable:

| Condition | Requirement |
| :---- | :---- |
| GPS fix | Good: speed accuracy 0.5 m/s or better |
| Speed | Above about 29 km/h (18 mph) |
| Acceleration | Steady: less than 0.3 m/s^2 |
| Steering | Near straight: under 5 degrees |
| openpilot | Engaged and controlling the speed |

The learning is deliberately slow, because tyre bias is a property of the tyres, not of one drive. A few seconds of steady cruising moves it a little; it settles after roughly half a minute of qualifying driving and keeps refining after that. The stored value is updated during the drive and is never more than 5 km/h either way.

---

## Things to keep in mind

- **Needs openpilot longitudinal control.** The settings are unavailable without it.
- **Only the cruise set speed is corrected.** Speed-limit and curve speed targets are not shifted.
- **Off means off.** With the setting off, neither the cruise target nor the speedometer uses the stored offset.
- **Kept through an unrecognized start.** A drive where the car was not recognized does not clear these settings.
- **Works with:** [GPS / WHEEL Speed Badge](speed-badge.md), which shows whether the speed on screen is confirmed by GPS, and on a Rivian the [stalk set speed](rivian-set-speed-snap.md), which uses the corrected figure.
- This assists you; it does not replace attention. Watch your actual speed, especially just after changing tyres.
