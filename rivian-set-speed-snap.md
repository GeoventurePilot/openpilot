# Rivian: Stalk Sets the Speed Shown on Screen

**Applies to:** Rivian R1T / R1S. Rivian-only. Needs the xnor longitudinal harness (xnor.shop) and longitudinal control enabled. Matters on a comma 3 / 3X with **Speedometer: Always Display True Speed** turned on.

**Where it has landed:** the GeoventurePilot `dev` and `dev-a` branches. Not on AdventurePilot yet.

---

## What it does

Tapping the cruise stalk down sets cruise to your current speed. That "current speed" is now the number on the comma's speedometer, not the dash cluster's.

The Rivian cluster reads a little high, as most cars do. With **Always Display True Speed** on, the comma shows the true speed instead, and before this change a stalk tap at an indicated 70 could set cruise to 72, with no way to tell which number had won. Now the set speed lands on exactly what you see.

| Always Display True Speed | Live Learning Speed Correction | Speed the stalk uses |
| :---- | :---- | :---- |
| Off | Either | Dash cluster speed (as before) |
| On | Off | True (wheel) speed, as shown |
| On | On | Corrected true speed, as shown |

The same speed is used while cruise is off, when the set speed quietly follows your current speed ready for engaging.

---

## Things to keep in mind

- **No setting of its own.** It follows **Always Display True Speed** (Visuals menu) and [Live Learning Speed Correction](live-speed-correction.md). Changing either while parked takes effect within about a second.
- **comma 4:** its speedometer always shows the cluster speed, so the stalk keeps using the cluster speed there too.
- **A tap never lowers the set speed.** If 75 is set and you are doing 60, a tap down keeps 75, as before.
- The [GPS / WHEEL Speed Badge](speed-badge.md) shows whether the number you are setting is confirmed by GPS.
