# F6. Quick Missions

*Author: trailer-1. Review of 29/10/2026 (the v2 game code and the GPS “1990+” option). Status: reviewed.*

## 1. What it is for

A quick mission is a new mission generated in an instant from a few parameters: theater, type, boat, forces,
difficulty. The generator is deterministic: the same 13-character **mission code** always gives the same
mission, byte for byte. Two players who exchange the code play the same operation. The chapter explains how
the generator chooses places, forces, objectives and texts, and what the parameters change.

## 2. The model

The code is in `missioni/missione_rapida.hpp` and `missioni/src/missione_rapida.cpp`. The data are in
`data/motore/missioni_rapide.toml` and in the player kits `data/motore/missioni_rapide/kit_usa.lua` and `kit_urss.lua`.
The generator does not use the engine state: only the data, the theater bathymetry and the random generator of
`nucleo/casuale.hpp`.

### 2.1 The parameters

| Parameter | Values | Effect |
|---|---|---|
| theater | Faroes, Barents, Celtic, Gibraltar, Otranto, Kunashir, Baltic, or random | the chart, the places, the forces, the possible types |
| season | winter, spring, summer, autumn, or random | the month (three per season) |
| time of day | dawn, day, dusk, night, or random | the hour, from the Sun over the center of the theater |
| weather | simplified or realistic | applied by the game (`Missione::usa_meteo`) |
| type | patrol, hunt, anti-surface, escort, reconnaissance, minelaying, insertion, or random | the mission scheme (§2.5) |
| boat | 688 (US side) or Alfa (Soviet side) | the player and the opposing side |
| forces | 1 light, 2 medium, 3 heavy, or random | how many enemy units and how many aircraft |
| paranoia | 0 distracted, 1 normal, 2 alert, 3 paranoid | the AI; with 2 or more the anti-surface group zigzags |
| difficulty | 1-5, or random | ranges, durations, extra units, surprises, intelligence |
| airborne ASW | yes or no | enemy aircraft and helicopters (Enhanced) |
| career | yes or no | the request to count for the service record |
| seed | 32 bits | everything else |

### 2.2 The mission code

The code holds 65 bits in 13 characters of Crockford's base-32 alphabet (`0-9`, `A-Z` without I, L, O, U). It is
written in three groups: `4G0J-BG00-03WB8`.

| Field | Bits | Notes |
|---|---|---|
| version | 3 | currently 2 (`VERSIONE_RAPIDE`); 1 can still be read |
| theater | 3 | 0 random, 1-7 in the order of the table above |
| season | 3 | 0 random, 1-4 |
| time of day | 3 | 0 random, 1-4 |
| realistic weather | 1 | |
| type | 4 | 0 random, 1-7 |
| boat | 1 | 1 = Alfa |
| forces | 2 | 0 random, 1-3 |
| paranoia | 2 | 0-3 |
| difficulty | 3 | 0 random, 1-5 |
| airborne ASW | 1 | |
| career | 1 | |
| seed | 32 | |
| check | 6 | CRC-6 over the preceding 59 bits |

**The check.** It is a CRC-6 with the primitive polynomial `x⁶ + x + 1`. It always detects a wrong character (an error of
5 bits) and the swap of two adjacent characters: the error is `d(x)(x⁵ + 1)`, which a primitive polynomial of degree 6 does not
divide.

**Parsing** ignores upper case, lower case, spaces and hyphens. O counts as zero, I and L count as one. Version 1
codes can still be read and regenerate the same file as back then, byte for byte; a code of a version that does not
exist is rejected.

**The versions.**
- 1 (25/10/2026): the first.
- 2 (29/10/2026): `R_nave` no longer goes ASW hunting against an enemy surface ship. With the Kidd a solid radar contact,
  the Kara pinged at every turn and illuminated the player's submarine. With the same parameters the mission is the
  same as in version 1: the random generator is seeded with the parameters without the version, and only the `R_nave` script changes.

The code gives the **requested** parameters, with the “random” fields. The mission resolves them from the seed (§2.3), so there is no need
to write them in the code.

### 2.3 From the code to the resolved parameters

The 59 data bits, read as a number, are the **fingerprint** of the parameters. Two random generators come from it:

```
r_scelte    = Casuale(splitmix64(impronta XOR 0x7261706964615f31))
r_missione  = Casuale(splitmix64(impronta XOR splitmix64(seme)))
```

- `splitmix64` mixes the bits (Vigna's function); the constant is “rapida_1” in ASCII.
- `r_scelte` resolves the random fields, always in the same order and consuming a number even if the field is already
  chosen: theater, type, then season, time of day, forces, difficulty. That way a fixed field does not change the others.
- `r_missione` generates the mission.

**Random theater.** It is chosen among the theaters where the type is played with that side, with the weight of the type; if the type too
is random, every theater with at least one possible type weighs 1. **Random type**: with the weight of the type in the theater and for the
side. A weight of 0 means that type is not played there: with a theater and a type fixed and incompatible, the
generation is rejected.

<!-- generato: rapide_tipi_teatri -->
| Theater | Boat | Patrol | Hunt | Antiship | Escort | Reconnaissance | Minelaying | Insertion |
|---|---|---|---|---|---|---|---|---|
| Faroes and Norwegian Sea | 688 | 4 | 4 | 3 | 3 | — | — | — |
| Faroes and Norwegian Sea | Alfa | 3 | 3 | 4 | 1 | 2 | 2 | 1 |
| Barents Sea, Kola approaches | 688 | 4 | 5 | 1 | — | 3 | 1 | 1 |
| Barents Sea, Kola approaches | Alfa | 4 | 4 | — | 4 | — | — | — |
| Celtic Shelf margin | 688 | 3 | 4 | 4 | 4 | — | — | — |
| Celtic Shelf margin | Alfa | 3 | 3 | 5 | — | — | — | — |
| Strait of Gibraltar | 688 | 4 | 3 | 3 | 3 | 2 | — | — |
| Strait of Gibraltar | Alfa | 2 | 2 | 4 | — | 3 | 3 | 1 |
| Strait of Otranto | 688 | 4 | 3 | 3 | 3 | 2 | — | — |
| Strait of Otranto | Alfa | 2 | 2 | 4 | — | 3 | 3 | 1 |
| Kunashir Strait and Sea of Okhotsk | 688 | 3 | 4 | 2 | 1 | 4 | 1 | 2 |
| Kunashir Strait and Sea of Okhotsk | Alfa | 3 | 4 | 2 | 3 | 1 | — | — |
| South-western Baltic Sea | 688 | 3 | 2 | 3 | — | 3 | 4 | 3 |
| South-western Baltic Sea | Alfa | 2 | 2 | 3 | 2 | 3 | 4 | 2 |
<!-- fine: rapide_tipi_teatri -->

### 2.4 The generation steps

1. **Date and time.** Year 1989; the month among the three of the season, the day from 1 to 28. The hour comes from the Sun over the center
   of the theater (`nucleo/sole.hpp`): dawn and dusk from the elevation crossing zero, searched every 5 minutes.
   - dawn: from half an hour before to a quarter of an hour after;
   - dusk: from a quarter of an hour before to half an hour after;
   - day: true noon ± 3 hours;
   - night: true midnight ± 2.5 hours.
2. **Name of the operation**, from two lists of 24: English for the US Navy (GRAY WIND, COLD HARBOR…), transliterated Russian
   for the VMF (TUMAN, BURJA…).
3. **The player**: a Los Angeles or an Alfa, at 5 knots.
4. **The scheme of the type** (§2.5): situation, area, forces, objectives, duration, end condition.
5. **The common objectives**: “Bring the boat home” (survive) is always added.
6. **The texts**: briefing and objectives from the templates in the data file, with the placeholders (`{zona}`, `{forze}`, `{rotta}`…)
   filled in Italian and in English.
7. **The scenario and the file.** The generator compiles an editor scenario (chapter F7) with behavior
   library 1, and the writer turns it into the format 1 Lua file. The mission is saved in
   `missioni_rapide/RAPIDA_<codice senza trattini>.lua`, next to the service records.

**The places.** Each theater has a list of real places, with coordinates and type (naval base, airfield, port, strait,
sea) and side (NATO, USSR, neutral). The generator projects them onto the chart and looks for the nearest usable water point:
first at random in a circle, then in doubled circles, finally on the 2 km grid. “Usable” means with enough
water depth for whoever has to go there and at least 4 km from the edge of the chart.

**How much water is needed:**

| Who | Minimum water depth |
|---|---|
| submarines | 120 m (Baltic: 30 m) |
| ships | the draft plus 10 m, at least 15 m |
| the player at the start | 80 m (Baltic: 25 m), with a clear path to the area |

**The forces.** The classes come from the theater lists by role and by side. Only classes from `classi.toml`.

<!-- generato: rapide_forze -->
| Theater | Side | High-value units | Escorts | Submarines | Aircraft | Helicopters |
|---|---|---|---|---|---|---|
| Faroes and Norwegian Sea | NATO | Nimitz carrier, Iowa battleship | Spruance destroyer, Kidd destroyer, Perry frigate | Los Angeles submarine, Sturgeon submarine, Trafalgar submarine | P-3C patrol aircraft | SH-60B helicopter |
| Faroes and Norwegian Sea | USSR | Kirov cruiser, Slava cruiser, Kara cruiser | Krivak II frigate, Kara cruiser | Victor III submarine, Akula submarine, Charlie II submarine, Alfa submarine | Tu-142 patrol aircraft, Il-38 patrol aircraft | Ka-27 helicopter |
| Barents Sea, Kola approaches | NATO | Nimitz carrier | Spruance destroyer, Perry frigate | Los Angeles submarine, Sturgeon submarine, Trafalgar submarine | P-3C patrol aircraft | SH-60B helicopter |
| Barents Sea, Kola approaches | USSR | Kirov cruiser, Slava cruiser | Krivak II frigate, Kara cruiser | Victor III submarine, Akula submarine, Alfa submarine, Oscar II submarine, Charlie II submarine | Il-38 patrol aircraft, Tu-142 patrol aircraft, Be-12 amphibian | Ka-27 helicopter, Ka-25 helicopter |
| Celtic Shelf margin | NATO | Nimitz carrier, Iowa battleship | Spruance destroyer, Kidd destroyer, Perry frigate | Los Angeles submarine, Trafalgar submarine | P-3C patrol aircraft, S-3B aircraft | SH-60B helicopter, SH-3H helicopter |
| Celtic Shelf margin | USSR | Kirov cruiser, Slava cruiser | Krivak II frigate, Kara cruiser | Victor III submarine, Akula submarine, Charlie II submarine, Oscar II submarine | Tu-142 patrol aircraft | Ka-27 helicopter |
| Strait of Gibraltar | NATO | Nimitz carrier, Iowa battleship | Spruance destroyer, Kidd destroyer, Perry frigate | Los Angeles submarine, Sturgeon submarine | P-3C patrol aircraft | SH-60B helicopter, SH-3H helicopter |
| Strait of Gibraltar | USSR | Kirov cruiser, Slava cruiser, Kara cruiser | Krivak II frigate, Kara cruiser, Koni frigate | Victor III submarine, Charlie II submarine, Foxtrot submarine, Kilo submarine | Il-38 patrol aircraft | Ka-27 helicopter, Ka-25 helicopter |
| Strait of Otranto | NATO | Nimitz carrier, Iowa battleship | Spruance destroyer, Kidd destroyer, Perry frigate | Los Angeles submarine, Sturgeon submarine | P-3C patrol aircraft | SH-60B helicopter, SH-3H helicopter |
| Strait of Otranto | USSR | Kirov cruiser, Slava cruiser, Kara cruiser | Krivak II frigate, Kara cruiser, Koni frigate | Victor III submarine, Charlie II submarine, Foxtrot submarine, Kilo submarine | Il-38 patrol aircraft | Ka-25 helicopter |
| Kunashir Strait and Sea of Okhotsk | NATO | Nimitz carrier | Spruance destroyer, Kidd destroyer, Perry frigate | Los Angeles submarine, Sturgeon submarine | P-3C patrol aircraft | SH-60B helicopter |
| Kunashir Strait and Sea of Okhotsk | USSR | Kirov cruiser, Slava cruiser, Kara cruiser | Krivak II frigate, Kara cruiser | Victor III submarine, Akula submarine, Charlie II submarine, Oscar II submarine, Kilo submarine | Il-38 patrol aircraft, Tu-142 patrol aircraft, Be-12 amphibian | Ka-27 helicopter, Ka-25 helicopter |
| South-western Baltic Sea | NATO | Perry frigate | Perry frigate | Los Angeles submarine | P-3C patrol aircraft | SH-60B helicopter |
| South-western Baltic Sea | USSR | Krivak II frigate | Koni frigate, Nanuchka corvette, Krivak II frigate | Kilo submarine, Foxtrot submarine | Be-12 amphibian, Il-38 patrol aircraft | Ka-27 helicopter |
<!-- fine: rapide_forze -->

**The elements common to several types:**
- **Start.** The player starts at a range from the area that grows with difficulty (±15%), with the bow toward the
  area, at a depth between 12 and 45 m.
- **ASW aircraft.** With airborne ASW on: one, two with heavy forces. The first is a helicopter if there is a ship that
  carries it; the others take off from an airfield of their side. They orbit over four points around the area.
- **Neutrals.** Merchant ships crossing the area, from 0 to 2 depending on the type, at 9-13 knots.
- **Surprise.** With difficulty 4 or 5 and medium or heavy forces, one extra enemy submarine that the briefing does not
  mention.
- **Intelligence.** The briefing says how reliable it is: certain (difficulty 1-2), good but incomplete (3),
  fragmentary (4-5).

### 2.5 The seven mission types

In the formulas `f` is the forces (1-3) and `d` the difficulty (1-5); ranges are in nautical miles.

| Type | Situation | Area | Forces | Objectives | Duration | End |
|---|---|---|---|---|---|---|
| **Patrol** | peace or crisis (half and half) | a sea or strait location; 6 nm sector | `1 + f` transits (one more with `d` ≥ 4), 60% submarines, staggered along the route | reach the sector within half the time; detect the transits (one fewer with `d` < 4); secondary: remain undetected, do not attack | `2.5 + 0.5 f` hours | when all the transits have left |
| **Hunt** | war (60%) or crisis | sea or strait, water depth ≥ 150 m | a submarine patrolling over four points at 8-12 km; `f − 1` ships | war: sink it; crisis: detect it while remaining undetected and without attacking | `4.5 − 0.3 d` hours | war: the submarine sunk; crisis: on time |
| **Anti-surface** | war | sea or strait | an ocean task group (high-value unit and `max(1, f + d/2 − 1)` escorts) or, in 40% of cases, a convoy with `1 + f` merchant ships; zigzag with paranoia ≥ 2 | sink the high-value unit, or at least `round(n · (0.4 + 0.1 d))` merchant ships | the transit time plus 15 minutes, at most 6 hours | the target sunk or gone |
| **Escort** | war | sea or strait | the friendly group (high-value unit, 1-2 escorts, the logistics ship with heavy forces) at up to 12 knots; `f` submarines lying in wait along the route (one more with `d` ≥ 4) | protect the group; secondary: sink the threats | as anti-surface | the group gone |
| **Reconnaissance** | crisis | an enemy base; the observation point 6 km toward the open sea | `2 + f` units at anchor in the roadstead, patrols | get within 2 nm within 60% of the time; detect the units in the roadstead (one fewer with `d` ≤ 2); remain undetected; do not attack | `4 − 0.2 d` hours | inside the circle, then out to 12 nm |
| **Minelaying** | war | base, port or strait; a point with the right water depth for the mine | 1-3 patrols | lay at least 4 mines (6 with `d` ≥ 3, 8 with `d` = 5) within the 1,500 m circle; secondary: remain undetected | `4 − 0.2 d` hours | inside the circle, then out to 8 nm |
| **Insertion** | crisis | the enemy coast; the landing in 15-40 m of water, as close as possible to the shore | 1-3 coastal patrols | landing within the 1,000 m circle within 60% of the time, then exfiltration to `12 + d` nm toward the open sea; secondary: remain undetected | `4 − 0.2 d` hours | landing done and boat in the exfiltration circle |

**Starting ranges** from the area: patrol `6 + 2d`, hunt `8 + 3d`, anti-surface `8 + d` (ahead of the group, abeam of
its route), escort 4 nm ahead of the group, reconnaissance `12 + d`, minelaying `10 + d`, insertion `16 + d`.

**Mines** (minelaying), chosen by the water depth near the location:

| Side | Mine | Water depth | In stock |
|---|---|---|---|
| 688 | Mk 67 | 25-100 m | 10 |
| 688 | Mk 60 CAPTOR | 200-900 m | 6 |
| Alfa | MDT | 20-50 m | 20 |
| Alfa | PMR-2 | 200-1,000 m | 6 |

**Load.** The 688 carries 22 Mk 48 torpedoes, 2 Harpoons and 6 decoys; for anti-surface 18 Mk 48 torpedoes, 4 Harpoons, 4 anti-ship Tomahawks and
6 decoys; for minelaying it gives up torpedoes for mines. The Alfa carries 18 533 mm torpedoes and 4 decoys, or 4 torpedoes and the mines.
For insertion it embarks 6 passengers (the SEAL team or the naval commandos).

### 2.6 The career

A quick mission counts for the service record only if requested, with difficulty at least 3 and paranoia at least 1. Then the file has
the `carriera` block, with the situation, the opponent (unprepared, regular, veteran or elite according to paranoia), the
difficulty, the special operation (insertion) and the Arctic theater (Barents). The game counts a code only once
per commander (Volume 1, ch. 10; chapter F2).

### 2.7 An example

The code `4G0J-BG00-03WB8` (seed 1989, Faroes, hunt, 688, medium forces, paranoia 1, difficulty 3) gives “Operation
COLD HARBOR”:
- 15 October 1989, 0655Z;
- SOSUS reports a Charlie II near the Iceland-Faroes Ridge, 15 miles bearing 342°;
- forces: the Charlie II and a Krivak II; antisubmarine aircraft in the area;
- war: find it and sink it; 3 hours and 36 minutes (`4.5 − 0.3 · 3`);
- outside the career, because it was not requested.

## 3. Sources and confidence

Quick missions are a game tool, not a physical model: the numbers are design choices.

| Item | Source | Confidence |
|---|---|---|
| Places, bases, airfields of the theaters | nautical charts and real geography | high |
| Forces by theater and side | 1989 orders of battle, dossier 01 (platforms) and 03 (theaters) | medium |
| Type weights by theater | operational plausibility (no Soviet escort in the Celtic, minelaying in the Baltic) | **ESTIMATE** |
| Durations, ranges, numbers of units | tested on hundreds of seeds per type | **ESTIMATE** |
| Classic-level models per class | the 22 converted missions (`tools/rapide/estrai_modelli.lua`); absent classes by analogy | high (originals), **ESTIMATE** (analogies) |
| Player commands and weapons | the kits extracted from the converted missions (`tools/rapide/estrai_kit.py`) | high |
| Dawn and dusk | `nucleo/sole.hpp` (simplified NOAA algorithm, a few tenths of a degree) | high |
| Code and check | Crockford, primitive CRC-6 | exact |

## 4. Classic and Enhanced

The generated file uses the Classic API and the original's models per class (`[modelli]` in the data file), so it
plays at both levels. Airborne ASW and minelaying apply only in the Enhanced. In 1989 there were no quick
missions.

## 5. How it shows in the game

- **Mission selection, “Quick mission” tab** (R; Volume 1, ch. 11.1): the parameters on the left with the random fields
  resolved in parentheses, on the right the operation with the code, the bathymetry preview and the briefing. Enter plays it, E
  opens it in the editor.
- **The code** is typed in the tab (Enter on the code line, or P from any tab) or passed with
  `--codice`. The code of a quick mission is different from the 18-character game code (Volume 1, ch. 11.4), which also gives
  the game seed and the options. A quick mission shows in the briefing, in the debriefing and in the roster its
  13-character code, and the game uses the quick mission's seed.
- **The briefing** is that of the originals: orders, situation, rules of engagement, time, career.
- **The debriefing** and the Honor Roll mark the origin “quick”.

## 6. Calibration and tests

- `test/prove_missione_rapida.cpp`:
  - “the code makes the round trip, upper or lower case, with Crockford's O, I and L”;
  - “the check rejects every wrong character and every swap of two neighbors”;
  - “same code, same file byte for byte; different seeds, different missions”;
  - “types are played where the theater allows them, the others are rejected”;
  - “50 seeds per type, loaded and simulated for 3 minutes in the Classic without errors”;
  - “a few seeds per type in the Enhanced, 2 minutes without errors”;
  - “ending after the area (reconnaissance, insertion) and when time is up”;
  - “the career only if requested, with difficulty 3 and paranoia 1 or more”.
- The tool `missione_rapida --verifica N [--enhanced]` generates N seeds per type, loads them and simulates them.
- The writer stays identical byte for byte for quick missions (behavior library 1): the scenario tests
  check it.

## 7. Known limits and planned work

- **Frozen version.** A change that alters the generated missions requires a new version in the code
  (`VERSIONE_RAPIDE`); `missioni_rapide.toml` has its own (`VERSIONE_DATI_RAPIDE`, currently 1). The generator keeps the
  behavior of the old versions, so their codes regenerate the same files (the version 1 reference test,
  40 codes).
- The theaters' `ssbn` lists are there but no type uses them yet.
- Quick missions use behavior library 1: no per-unit parameters, rules or zones from the editor. They can be
  opened in the editor and enriched, and then they become editor missions.
- Fixed weather and initial damage are not quick-mission parameters.
- The quick-mission code does not carry the menu options: 1989 stations, period chart, realistic weather, ASW,
  sonar operator, realistic navigation, GPS “1990+”, civilian traffic. Two players with the same code play the same
  mission; for the same game they must choose the same options. The v2 game code, which carries them, applies to the
  original, library, editor and imported missions.

## 8. References

- Code: `missioni/missione_rapida.hpp`, `missioni/src/missione_rapida.cpp`, `app/scelta_missione.cpp`,
  `strumenti/missione_rapida.cpp`.
- Data: `data/motore/missioni_rapide.toml`, `data/motore/missioni_rapide/kit_usa.lua`, `kit_urss.lua`.
- Project: `docs/09_schema_missioni.md` (format 1), roadmap item 10.
- Related chapters: F7 (scenario and writer), F2 (career), Volume 1 ch. 11.
