# A2. Units, coordinates and time

*Author: main session. Review of 26/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

It says in what units the game counts, where things are and what time it is. Inside, everything is in meters, seconds
and degrees on a plane centered on the theater. Outside, the player reads feet, knots, miles and the date-time group of
the messages, as aboard a 688 in 1989. The chapter also explains a peculiarity of the original missions: the world in
them runs faster than real, because the 1989 scripts rely on those timings.

## 2. The model

### 2.1 Units of measure

Inside the simulation: meters, meters per second, seconds, degrees. The constants are in `nucleo/geometria.hpp`.

| Quantity | Value | Where |
|---|---|---|
| knot | 1852/3600 m/s = 0.51444 m/s | `NODO` |
| nautical mile | 1852 m | `MIGLIO` |
| yard | 0.9144 m | `IARDA` |
| foot | 0.3048 m | in the panels (`app/scena_prova.cpp`) and in the mission constants |
| earth radius | 6,371,000 m | `RAGGIO_TERRA` |
| radius for standard refraction | 6,371 km × 7/6 | `RAGGIO_TERRA_RIFRAZIONE` (horizon, ships below the horizon) |

- **Angles**: compass degrees, 0 = north, increasing clockwise. The original used mathematical angles (0 = east,
  counterclockwise); the mission converter writes everything in compass terms, with turns and rates positive to
  starboard (`engine/README.md`).
- **Bearings**: true, from the boat to the contact (`rilevamento(da, a)`).
- **Depths**: meters below the sea surface, positive downward; 0 at the surface. Enhanced aircraft have a negative
  depth in the world to draw (`-quota` meters above the sea).
- **The original's units**: a map of 10,240 × 6,400 units per theater, 1 game nm = 50 units; depths in eighths of a
  foot. They survive in some mission constants, translated into meters: the impact window of 100 feet (30.48 m), the
  surface at 10 eighths of a foot (0.381 m).
- **In the panels**: the Ship Control panel reads depth in feet (`DEPTH 400 FT`), like the original's instruments; the
  target bar shows ranges in nautical miles (`NM`) and speeds in knots; the CONN station writes depth in meters and in
  feet together (`app/scena_prova.cpp`).

### 2.2 The theater plane

`nucleo/fondale.hpp`. Each theater is a regular grid in **azimuthal equidistant projection** on the WGS84 ellipsoid,
centered in the theater.

- **Axes**: x toward east, y toward north, in meters. The origin (0, 0) is the center of the grid, which is the center
  of the projection: the same origin as the mission positions.
- **Cells**: 200 m. Terrain height `z = valore × scala + offset` (scale 0.25 m, offset −11,000 m), positive above the
  sea.
- **Geographic coordinates**: `Fondale::geografiche` and `Fondale::proiettata` solve Vincenty's direct and inverse
  problems from the center (block `GEO1` of the `.fdl` file). In this projection distance and azimuth from the center
  are the geodetic ones. Deviation from pyproj below 1 cm at 230 km (chapter C12).

The seven theaters (read from the files `data/motore/teatri/<teatro>.fdl`):

| Theater | Projection center | Cells | Extent |
|---|---|---|---|
| Baltic | 55.15° N 13.35° E | 1817 × 1392 | 363 × 278 km |
| Barents | 70.15° N 35.00° E | 1515 × 1562 | 303 × 312 km |
| Celtic Sea | 48.25° N 9.75° W | 1671 × 1390 | 334 × 278 km |
| Faroe Islands | 62.00° N 7.00° W | 1571 × 1672 | 314 × 334 km |
| Gibraltar | 35.90° N 5.50° W | 1805 × 999 | 361 × 200 km |
| Kunashir | 44.45° N 146.65° E | 1472 × 1278 | 294 × 256 km |
| Otranto | 41.00° N 18.75° E | 1472 × 1666 | 294 × 333 km |

### 2.3 The placement of the original missions

The 1989 charts are stylized. Each converted mission declares how it is placed on the real theater (`posa` in the Lua
file, format in `docs/09_schema_missioni.md` §3):

- **method**: `georef` (the original chart positioned on the real theater), `ricollocata` (relocated: the land masses
  of the chart laid over the real coast, with translation and scale, without rotation), `scala_di_gioco` (game scale:
  1 nm = 50 units, 37.04 m per unit, centered on the theater);
- **center**: latitude and longitude of the center of the original chart;
- **meters per unit** on the two axes;
- **classic motion**: the meters per second of one knot in this placement.

The converter brings the positions into meters on the theater plane. The engine reads from the placement the meters
per unit (for the chart scale), the center (§2.4) and the classic motion.

**Classic motion.** The original moves units about 3.46 times faster than real, in game scale
(`docs/originale/sensori_e_navigazione.md` §6). To keep the timings and distances of the scripts, a speed in knots
becomes meters per second as follows:

```
v [m/s] = v [kn] · m_nodo          m_nodo = 0.048065 · meters per unit
k = m_nodo / 0.51444               (how many times faster than real the world runs)
```

`m_nodo` is in the file (`moto_classico_m_s_per_nodo`); with two different scales on the two axes the converter uses
the mean. If it is missing, the engine takes 0.048065 times the meters per unit of the x axis
(`missioni/src/missione.cpp`).

| Theater | Missions | Method | Meters per unit | m_nodo (m/s) | k |
|---|---|---|---|---|---|
| Baltic | 0 | relocated | 45.930 | 2.2076 | 4.29 |
| Faroe Islands | 1, 2 | relocated | 23.335 | 1.1216 | 2.18 |
| Barents | 3 | game scale | 37.040 | 1.7803 | 3.46 |
| Gibraltar | 4, 5 | georef | 22.969 × 27.780 | 1.2196 | 2.37 |
| Otranto | 6 | georef | 21.522 × 21.703 | 1.0388 | 2.02 |
| Kunashir | 7 | georef | 20.256 × 24.597 | 1.0779 | 2.10 |
| Celtic Sea | 8, 9 | game scale | 37.040 | 1.7803 | 3.46 |

Example: in TORPEX '89 (Faroe Islands) a frigate at 10 knots covers 11.2 m/s, not 5.1: in one minute it travels
673 m, as in 2.2 minutes of real sea.

- **What runs with k**: the motion of all units (`Missione::navigazione`), torpedoes, mines and the soundscape sources
  (which advance with `dt · k`).
- **What stays real**: space (positions are meters on the real theater, distances in miles are real miles), script
  timers, radio, weather, bottom impacts and damage (which use the true speed, knots × 0.51444).
- **Quick, library and editor missions**: placement `rapida`, `m_nodo = 0.514444`, that is k = 1. True speeds in the
  Classic too.

### 2.4 Latitude and longitude in the mission

Besides the plane, the mission keeps a geographic point: the **placement center** (`posa.centro`). It is used by:
- the mission Sun, for the light seen by AI lookouts and periscopes (recomputed every 60 s of mission,
  `missioni/src/missione_periscopi.cpp`);
- the weather (origin of the grid box and local time `UTC + longitude/15`);
- the local time of airborne ASW;
- the boat's latitude for the radio (satellite coverage up to 72°), estimated as:

```
latitude ≈ latitude of the placement center + y / 111,120 m
```

The placement center does not coincide with the projection center (§2.2) in five theaters out of seven (§7).

### 2.5 Mission time

- **Mission time**: seconds from 0 at start, counted by the fixed step (chapter A1). It is `Missione::tempo()`.
- **Start date and time** (`DataOra`, date and decimal UTC hours):

| Mission | Start date and time |
|---|---|
| originals, Enhanced | those of the orders in their radio file (`data/missioni/radio/`, `ordini.data`): TORPEX March 14, 1989 at 10Z; `--data` and `--ora` take precedence |
| originals, Classic | October 15, 1989, 09:00 UTC (`app/main.cpp`); the Classic has neither the radio room nor the DTG |
| quick | those of the generator (chapter F6) |
| editor, library, imported | those of the scenario |
| game code of a non-original mission | those of the scenario |

- The game passes date and time to the mission before the first step (`Missione::imposta_data_ora`, in
  `app/partita.cpp`). They take precedence over the date of the orders in the mission's radio file. Without them (in
  tools such as the 110-game survey) the date of the radio file applies, or October 24, 1989 at 00Z.

**How the time is read:**

| Where | Form | Computation |
|---|---|---|
| debriefing, resume reconstruction | `T+01:23:45` | mission time |
| message log (Ctrl+L) | `01:23:45` | mission time |
| chart (marks, lines, datum, mines) | `1423` | UTC time of day, `(start time + t) mod 24 h` |
| radio room, briefing, debriefing | date-time group (DTG), `241530Z OCT 89` | `SalaRadio::dtg` (below) |

**The date-time group** (`nucleo/src/radio.cpp`, `SalaRadio::dtg(t)`):

```
s = start time [s] + max(t, 0)
while s ≥ 86,400: s −= 86,400; day + 1 (month ends and Gregorian leap years)
GDO = GG HH MM "Z" MESE AA        (GDO = DTG, GG day, AA year; MESE, the month, in English: JAN ... DEC)
```

Example: departure on October 24, 1989 at 15:30 UTC, `t = 0` → `241530Z OCT 89` (`test/prove_radio.cpp`). The radio
room exists only in the Enhanced: without it, the debriefing writes `T+`.

### 2.6 The Sun and the light of the view

`app/main.cpp`, `componi`: the periscope view takes its light from the Sun's elevation (`nucleo/sole.hpp`, simplified
NOAA algorithm) and from `luce_ambiente` (chapter E8).

```
UTC time = (start time + t / 3600) mod 24        the date stays the start date
elevation = elevazione_sole(date, UTC time, latitude, longitude)
```

The Sun's point for the view, in order of precedence:
1. `--lat` and `--lon` from the command line, which also move the mission Sun (`Missione::luogo_del_sole`);
2. Enhanced, original mission: the theater's **projection center** (block `GEO1`), if the bathymetry is
   georeferenced;
3. quick, editor, library and imported missions: the center of the scenario;
4. otherwise (the Classic): 61.5° N 7.0° W, the test scene south of the Faroe Islands.

At every frame (and at every step during the resume reconstruction) the same light goes to the game
(`Partita::imposta_luce`): it is used by the airborne ASW markers, which at night (light below 0.3) switch to the night
ones. It is view only: the simulation has its own light (§2.4).

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Knot, mile, yard, foot | international definitions | high |
| Azimuthal equidistant projection, Vincenty | Vincenty (1975); checked against pyproj | high |
| Bathymetry and theater centers | EMODnet, ETOPO 2022 (chapter C12) | high |
| Placement of the original charts | `docs/09_schema_missioni.md` §3 (`georef` high for Gibraltar, medium for Otranto and Kunashir; `ricollocata` medium; `scala_di_gioco` low) | see alongside |
| Classic motion, 0.048065 units per second per knot | `docs/originale/sensori_e_navigazione.md` §6, from the disassembly | high |
| Start date of the originals | the orders in the R3 radio files (written for the Enhanced) | game **ESTIMATE**, consistent with the orders |
| Sun position | simplified NOAA algorithm | high (a few tenths of a degree) |

## 4. Classic and Enhanced

- Units, theater plane, placement and classic motion are the same in both modes.
- Start date and time are the same; the DTG exists only in the Enhanced, with the radio room.
- The Sun of the view: in the Classic always at the Faroe Islands (61.5° N 7.0° W), except with `--lat` and `--lon`;
  in the Enhanced over the real theater.
- Quick, library and editor missions have true speeds in both modes.

## 5. How it shows in the game

- The panel and the target bar: depth in feet, range in miles, speed in knots (Volume 1, ch. 2).
- The chart: real miles, four-digit UTC times on the marks and on the bearing lines (Volume 1, ch. 5).
- The radio room and the briefing: the DTG of the orders and of the radio windows (Volume 1, §4.7).
- The debriefing: the `T+` time and the DTG of the event (chapter F1).
- The light of the view: dawn, sunset and night over the real theater (chapter E8).

## 6. Calibration and tests

- `test/prove_nucleo.cpp`: “normalized angles”, “nautical bearings: 0 north, 90 east”, “angle on the bow and side”,
  “horizon with standard refraction”, “bathymetry: azimuthal equidistant georeferencing on the WGS84 ellipsoid”
  (against pyproj in three theaters).
- `test/prove_radio.cpp`: the DTG at the start (`241530Z OCT 89`) and its day changes.
- The placement of the original charts: results and visual comparison in `re/surf/` (`docs/09_schema_missioni.md` §3).

## 7. Known limits and planned work

- **The date of the originals** (corrected on October 26, 2026). Before, they all started on October 15, 1989 at
  09:00 UTC. Now the Enhanced takes the date and time of the orders in their radio file: light, seasonal weather and
  DTG follow the orders read in the briefing.
- **The date does not advance at midnight** for the Sun: the time wraps around 24 h with the start date. The DTG,
  instead, changes day. In missions of a few hours the effect is a few minutes of arc on the Sun.
- **Two centers.** The view uses the projection center; the simulation uses the placement center (periscope light,
  weather, ASW, radio). They differ in five theaters: Baltic −0.24° of latitude and +1.73° of longitude, Faroe Islands
  −0.08° and +0.10°, Gibraltar −0.13° and −0.34°, Otranto −0.56° and −0.07°, Kunashir −0.57° and −1.33°; equal in the
  Barents and in the Celtic Sea. The radio latitude also starts from the placement center, not from the origin of the
  plane: it matters only for satellite coverage beyond 72°, which no theater exceeds.
- **Classic motion** makes the speeds of the originals non-physical on the real plane (k from 2.02 to 4.29). Tools
  that convert meters per second into true knots must be read with k (chapter C13, MATE).
- **The DTG month** is in English (`OCT`); the translation glossary proposes `OTT`.
- **Planned**: the uncertain position of the boat (chapter C12), which will separate the true position from the
  estimated one.

## 8. References

- Code: `nucleo/geometria.hpp`, `nucleo/fondale.hpp` and `nucleo/src/fondale.cpp`, `nucleo/sole.hpp`,
  `nucleo/src/radio.cpp` (`SalaRadio::dtg`), `missioni/src/missione.cpp` (placement, `metri_al_secondo`,
  `navigazione`, `imposta_data_ora` in `missione.hpp`), `missioni/src/missione_periscopi.cpp`,
  `missioni/src/missione_meteo.cpp`, `app/main.cpp` (`componi`, date and place), `app/partita.cpp`, `app/carta.cpp`
  (`ora_hhmm`).
- Data: `data/motore/teatri/<teatro>.fdl` (block `GEO1`), `data/missioni/SCENE*.lua` (`posa`),
  `data/missioni/radio/` (dates of the orders).
- Project: `docs/09_schema_missioni.md` §3, `docs/08_fondali_e_navigazione.md`, `engine/README.md`.
- Original: `docs/originale/sensori_e_navigazione.md` §6 (motion), `docs/originale/numeri_eseguibile.md` §3.3-§4
  (angles).
- Chapters: C12 (bathymetry and chart), E8 (light), A1 (fixed step).
