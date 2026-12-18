# Rivian: Speed Limit Assist

**Applies to:** Rivian R1T / R1S with openpilot longitudinal control (the longitudinal or angle harness, or, on a Gen 1 truck, alpha longitudinal on the comma harness). With the truck's own cruise control (stock longitudinal), Assist stays unavailable.

**Where it has landed:** GeoventurePilot `dev` (`dev-a` has been retired) and AdventurePilot `dev` / `dev-a`. The comma-harness changes described below (the 5 km hold, the limit setting the cruising speed, and Maximum Cruise Speed) are on GeoventurePilot `dev`. They are in pull requests into AdventurePilot `dev` / `dev-a` that are waiting for bench tests and an owner drive. Not on `stg` / `stg-a` or `rel` / `rel-a` yet. Discussion and road-test reports: [AdventurePilot issue #23](https://github.com/AdventurePilotDev/AdventurePilot/issues/23).

**Menu location:** Settings > Cruise > Speed Limit > Speed Limit (on the comma 3X); Cruise > Speed Limits > Speed Limit Assist Mode (Sunnylink, the only way on a comma 4).

---

## What it does

With **Speed Limit = Assist**, the truck is held at or below the speed limit plus your offset, and it slows down *before* a lower speed limit so that it reaches the new limit at the sign.

- **With the longitudinal kit, Assist never sets your cruise speed.** You choose your set speed as usual: buttons, stalk, Cruise Button Offset, Resume. Assist only caps the speed below it. It never takes you above your set speed.
- **On the comma harness (no longitudinal kit), the limit sets the cruising speed.** With a limit, the truck cruises at the limit plus offset, up or down as the limit changes, even above the speed you set with the stalk (never above 90 mph, or your Maximum Cruise Speed if you set one). With no limit it falls back to the stalk speed: engaging sets your current speed, a stalk-down tap raises it to your current speed (it never lowers it), and Resume restores the last one. You don't need to tap the stalk when the limit changes; a tap steps Assist aside (see below) and the truck holds the tapped speed until the next new limit. Before this, the comma harness had a fixed 90 mph set speed, so with no limit the truck headed for 90. With Assist off, the stalk speed always applies.
- **Lower limits apply automatically**, with one "Auto adjusting to speed limit" alert each time Assist starts heading for a new limit below your set speed.
- **Slowing for a lower limit starts early** and gently, so the new limit plus offset is reached at the change point. It allows about a second for GPS delay and the truck's response, plus a small margin for error in where the map puts the change. In road tests the truck reached the new speed roughly 35 to 60 m before the map's change point. The trade-off is that you can cross a sign a few km/h or mph over when the map puts the change late.
- **Higher limits** apply once the map shows you have passed the change point. With the kit they never take you above your set speed.
- **Stepping Assist aside:** change your set speed in any way (+/-, stalk, Resume) and Assist stops capping until the **next new limit**, then comes back by itself. Use this when the map is wrong. Pressing the accelerator overrides it as usual.
- **What counts as a new limit:** a new reading from the camera, a new map limit, or the start of a slow-down for a lower limit ahead. A source dropping out does not count: the camera's held reading expiring, or the map limit vanishing and coming back at the same value.
- **ADJUSTED box (comma 3X):** while Assist is holding you below your set speed, a box under MAX shows the speed it is holding you to. On the comma harness it also shows when the limit takes you above the stalk speed. MAX always shows your own set speed.
- **SLA badge (comma 3X):** a green "SLA" badge under the speed limit sign (or under the AHEAD box, when that shows) whenever Speed Limit is set to Assist. It shows the mode only; the ADJUSTED box shows when Assist is actually lowering the speed.
- **No limit at all:** Assist keeps the last limit for 5 km (about 3 miles) of driving, which covers gaps in the map and between signs on a highway, then lets go and your own set speed applies.

### Where the limits come from

There are two sources, chosen with **Speed Limit Source**:

- **Map data** (OpenStreetMap, from the offline maps). It knows about a lower limit *ahead*, so it is the only source that lets Assist slow down before the sign.
- **The truck's camera:** the limit the truck reads from signs and shows on the dash. It changes as you pass the sign, so with a camera limit Assist slows down *after* the sign, settling over roughly the next 100 to 150 m. The camera value often goes blank part way along a road; openpilot keeps the last reading until a new sign, an "unlimited" sign or Park, and drops it after 1 km without a new reading or when you turn the wheel more than 90 degrees, as at a junction.

**Advisory signs:** the camera also reads yellow "recommended speed" signs, for example 25 km/h on a highway exit ramp, and reports them like a real limit. A camera reading below half the limit in force is therefore ignored unless the map agrees. It stays ignored until the camera shows something different. A real drop to half or more (80 to 40 km/h) still counts.

| Speed Limit Source (3X / Sunnylink) | What applies |
|---|---|
| Map First / Map Data Priority (default) | The map's limit; the camera's where the map has none |
| Combined | The lower of the two. Also covers the map being too high, but takes a camera reading that does not apply (see the school-zone caution below) |
| Car First / Car State Priority | The camera's limit; the map's where the camera has none |
| Map Only, Car Only / Map Data Only, Car State Only | One source only. Car Only never slows early |

In drives logged by a tester, OpenStreetMap had no limit at all at most of the limit changes the camera saw, so the camera fills a lot of gaps.

This differs from upstream sunnypilot, where Assist on cars like the Rivian asks you to park the set speed at 70/80 mph (120/130 km/h) and confirm lower limits. That approach does not work well on a Rivian (see issue #23 for the comparison).

---

## Settings that matter

| Setting | Where | Effect |
|---|---|---|
| Speed Limit | Cruise > Speed Limit | Off / Info / Warning / **Assist** |
| Speed Limit Source | Speed Limit > Source | Map, camera ("Car") or a combination, see above. Slowing early for a limit ahead needs map data in the source. |
| Speed Limit Offset | Speed Limit > Offset | None, Fixed (km/h or mph), % or **Custom** (see below). Assist aims for limit plus offset, also at the sign. Use None to cross signs at the posted limit. The limit plus offset is rounded down to a whole km/h or mph (35 mph + 10% drives at 38). |
| Custom offsets | Speed Limit > Offset = Custom > Customize Offsets (3X); Cruise > Speed Limits > Custom Speed Limit Offsets (Sunnylink) | The speed to drive at for each limit. |
| Rivian: Maximum Cruise Speed | Cruise (3X); Vehicle > Rivian (Sunnylink) | Comma harness only, off by default. A top speed in km/h or mph, whichever the device shows (20 to 85 mph / 32 to 137 km/h; check it after switching units): Assist still raises the speed to the limit plus offset and slows for lower limits, but never above it, and the stalk can't set a speed above it (engaging faster brings the truck down to it). Useful when towing. Takes effect on the next drive. |
| Offline OSM maps | Settings > OSM | Map speed limits need the maps downloaded for your area. |

New settings appear after a reboot on the new build.

### Custom offsets

With **Offset = Custom**, you choose the speed to drive at for each common limit:

- km/h: limits 20 to 150 in tens, each adjustable from the limit itself up to 20% above it, in steps of 2 km/h
- mph: limits 10 to 95 in fives, the same range in steps of 1 mph

The table for your display units applies. Every entry starts at the limit itself (no offset).

- **A higher limit never drives at a smaller increase than a lower one.** The increase carries up the table in km/h or mph, not as a percentage. If 50 km/h is set to 55 (+5), every higher limit drives at least 5 km/h over; one already set higher keeps its own value. On the 3X page each control shows the speed actually used and starts from it: with 60 km/h set to 70 (+10), the 70 km/h row shows 80, + takes it to 82, and - stops at 80 (to go lower, lower the 60 row first). It works the same whichever order you set the values in. Sunnylink shows each row's own setting, which may be below the value used.
- **Limits between the table's values** (45 km/h, or a mph limit converted to km/h) use the increase in between the entries either side: 40 at 44 and 50 at 56 give 45 at 50. Below or above the table, the increase continues the trend of the two end entries, kept between no increase and 20%: 140 at 154 and 150 at 168 give 160 at 182.
- Custom works for any car, not just Rivian.

---

## Caution: map and camera data

A limit under 5 mph (8 km/h) from the map or the camera is treated as no limit, so a bad map value can't slow the truck to a crawl.

Map speed limits come from **OpenStreetMap**. It is crowd-sourced and often wrong: limits missing or out of date, limits placed on the wrong side of a junction, and construction or school zones rarely included. The limit "ahead" is also a guess about which road you will stay on, so a turn can bring a limit you never meet. **You remain responsible for your speed.** Step Assist aside with a set-speed change whenever the map is wrong.

The camera reads real signs, but it reports conditional limits all the time: a "20 when children present" school-zone sign is reported exactly like a plain 20, so openpilot cannot tell them apart. With Combined or Car State Priority, Assist will slow to that limit outside school hours too. Step it aside with a set-speed change. (The advisory-sign rule above ignores such a reading when it is below half the limit in force, for example a 20 mph zone on a 45 mph road, unless the map agrees.)

---

## Known limits

- Camera limits have been confirmed on two R1S trucks (one Gen 1). Other harness setups may not see them; they then simply never appear.
- The comma 4 has no speed limit settings page; set the mode through Sunnylink. The ADJUSTED box and SLA badge are comma 3X only.
- Map limits are dropped after about 10 s without GPS, in Information and Warning modes too.
