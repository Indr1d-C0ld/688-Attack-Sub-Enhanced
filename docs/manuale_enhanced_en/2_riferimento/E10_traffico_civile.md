# E10. Civilian Traffic

*Author: disassembler (routes and model); its presence in the mission is the runtime's. Review of 28/10/2026.
Status: reviewed (editor: kit).*

## 1. What it is for

The sea of the theaters is not empty. There are:
- merchant ships and tankers on the shipping routes;
- scheduled ferries on their timetable;
- fishing vessels on the banks;
- in winter, the icebreakers.

Every ship is a real contact, with its own signature, for you and for the AI.

The first job of a real sonar operator is to hold the target among the ships, and here it becomes yours too:
- **on the waterfall:** the BTR is full of merchant traces, and the quiet one has to be searched for among them;
- **on the LOFAR:** two ships of the same type have different lines;
- **in tactics:** a merchant passing close masks you, and a tanker is a target you must not mistake.

## 2. The model

### 2.1 The routes of the theaters

The file `data/motore/teatri/<teatro>.traffico.toml` (written by `tools/pipeline/traffico.py`) has, on the theater
plane:
- **lanes:** the polyline, the width, one-way or two-way, the ships per day per direction, the mix of types,
  the months, and for scheduled ferries the departure times;
- **fishing zones:** the points of good water, how many fishing vessels, the working speed, the mix, the months.

The pipeline checks the lanes against the seabed:
- the water must be at least the deepest draft of the types plus one meter (less in the Baltic ports);
- ports are snapped to the nearest usable water, and the legs that touch land are routed along the shortest water path
  (A* on the seabed grid).

The zones are points every 3 km between the depths of the zone.

| Theater | Merchants | Ferries and lines | Fishing | Other |
|---|---|---|---|---|
| Gibraltar | the strait's traffic separation scheme, the fans toward the Atlantic and the Mediterranean: 140 a day | Algeciras-Ceuta, Algeciras-Tangier, Tarifa-Tangier, Málaga-Melilla | Gulf of Cádiz, Alborán, Morocco | — |
| Otranto | the Adriatic axis with the branches toward the Ionian and Messina, the Apulian coastal route, Durrës | Brindisi and Bari toward Greece (dense in summer), Dubrovnik, Bar | South Adriatic Pit, Apulian shelf, Leuca, the lampara boats of Epirus | — |
| Celtic | the Atlantic flows of Ushant, Ireland-Iberia | — | the shelf edge (Gran Sol); albacore in summer | Ushant is east of the frame |
| Baltic | Route T, Kiel, Lübeck, Rostock, the Sound toward Bornholm and Szczecin | Puttgarden-Rødby, the Great Belt, Gedser, Trelleborg, Mukran-Klaipėda, Bornholm | Arkona and Bornholm, Kiel Bay | the icebreaker from January to March |
| Barents | from the Kola Inlet toward the White Sea, the Northern Sea Route, Vardø, Svalbard | — | the Murman banks, the Grey Zone | the icebreaker from November to June |
| Faroe | the gap toward Iceland, Norway | Tórshavn-Scotland, Lerwick, Seyðisfjörður (in summer) | shelf, Faroe Bank, pelagic fish from January to April | Soviet fishing vessels in transit |
| Kunashir | a few Soviet ships for Yekaterina and Shikotan, the Japanese coasters of Nemuro | — | saury (August-November), kombu (September), crab, cod, salmon | — |

### 2.2 The ships

`nucleo/traffico.hpp`, class `Traffico`. Traffic is a function of time and of the game seed: the same ships in the
same game, even on a resume.

**Lanes.**
- Every lane is a conveyor belt: the arrivals at each end are a Poisson process with the lane's flow, in 10-minute
  slots with a fixed seed. Scheduled ferries instead leave at the local times of the timetable.
- Every ship has its type from the mix, the service speed of its individual (85-100%) and a lateral offset:
  - two-way, it keeps to the right of the axis, from one tenth of the width outward (σ one quarter of the width);
  - one-way, it is around the axis.
- At the vertices of the polyline the offset turns over 3 km.
- The offset stays in the water. For every lane, and for each side, the mission computes once the widest offset in
  water (at least 10 m of depth) every 500 m along the axis, in 250 m steps sideways. The limit tightens by at most
  200 m per km run, so a ship wide of the axis closes in on it before a strait and widens out again after, without
  jumps. Before the fix of 24/11/2026 the lane of the Soviet fishing vessels in transit at the Faroes, 27.8 km wide,
  carried BMRTs and fishing vessels up to 12 km from the axis, over the islands.

**Fishing zones.** Every fishing vessel tows from one point of the zone to a nearby one, within 15 km, at the zone's
speed (±20%). The tows start from the beginning of the game, each one halfway through a tow: the same boat even on a
resume. The fishing vessel tows only toward the neighbors it can reach without touching land (one sample every 250 m,
at least 10 m of depth); if it has none, it stays on its point, working. Before, a BMRT of I17 used to tow over
Iturup.

**Months and time.** Lanes and zones with months apply only in those months: the month is that of the mission (its
date, or the theater's fallback month). The local time of the timetables is mean solar time: the mission's UTC time
plus the longitude of the center divided by 15.

**In the scene.**
- `Traffico::avanza` keeps the ships within 100 km of the player, at most 40, the nearest ones. The others remain in the
  distant traffic noise (chapter C3).
- Those beyond 110 km leave, and those overtaken by a ship 10 km closer (two per step). A ship that leaves can come back
  with its index.
- The signature of every ship is the individual of chapter C4, 2.10.
- **Flight:** near an explosion the mission calls `fuggi`. The ship moves away at its individual's maximum speed, and
  when the flight is over it goes back on its course within 10 minutes. If the flight leads toward land, the ship stops
  at the coast.
- **Loss:** hit, sunk or run aground, the ship leaves the traffic for good (`perduta`), and the mission does the rest
  as for any ship.

### 2.3 In the mission

`missioni/src/missione_traffico.cpp` (`Missione::passo_traffico`), with the contract of `docs/20_sonar_blocco1.md` §3.
The module decides, the mission applies.

**When it is present.**
- Only in the Enhanced, with the simulation rule and the acoustics.
- On by default in every game. It is turned off with `--traffico no` on the command line, or with the “CIVILIAN
  TRAFFIC” row of the sandbox settings (chapter F8 §2.2). The choice goes into the game code and the sandbox code, with
  the bit that used to be reserved (chapter A1 §2.7): earlier codes read it as on.
- Never in the test scenes: the `PROVA_*` missions, those in `prove/` and those in the `prove` folder (`main.cpp`).
- A mission always turns it off with the key `traffico = false`.
- A theater without the `<teatro>.traffico.toml` file has no traffic.

**The units.** Once a second `Traffico::avanza` runs on the player's true position, with world time (with the Classic
motion the ships move like the other units). Then:
- for every entry, a real unit: id from 10000, ship category, the class of the type (`ClasseNave::civile`), neutral
  and noncombatant (`flag` 42h), with no sonar. The civilian classes (cargo, mercantile, petroliera, peschereccio,
  portarinfuse, petroliera_costiera, traghetto, rimorchiatore, rompighiaccio, nave_ricerca, bmrt,
  peschereccio_costiero, cianciolo) have in `acustica.toml` a suite declared empty: even a mission that gave them
  `sonar` > 0 does not make them fall back on the SQS-53. Their signatures are those typical of the civilian type,
  generated from the id (FNV-1a) when the catalog is loaded;
- for every exit the unit is removed: it is not a sinking;
- at every step position, course and speed are copied from the module's ships. Traffic ships do not go through the AI
  step: no pilot, no avoidance of shoals;
- a ship hit, sunk, destroyed or run aground leaves the traffic (`Traffico::perduta`) and remains a unit like the
  others;
- an explosion (a hit in the step) within 10 km makes nearby ships flee for 30 minutes (`FUGA_M`, `FUGA_S`,
  **ESTIMATE**).

**The sensors.** The ships are only sources:
- the signature is that of the individual (`UnitaAcustica::firma`, chapter C4 §2.10); the player and the AI hear them;
- every observer evaluates the traffic one turn in four (`TRAFFICO_OGNI_TURNI`), for cost;
- beyond 30 km the loss is that of level A, without the ray field (`TRAFFICO_CAMPO_M`, chapter C2). The step now
  also shows on the waterfall: a ship that passes 30 km loses at one stroke what it had above the background, and its
  trace ends (SCENE5A, in 50 minutes: 8 ships, from 6-17 dB to less than 1.5 dB). It is the same step as the sensor's.
  The contact, however, does not drop together with the trace: the track quality goes down slowly (1,500 at 30.0 km,
  1,436 at 30.6 km);
- the civilian navigation radar is on like that of a merchant (`emettitori.toml`, chapter C10);
- the traffic trawlers tow their nets like the others (chapter C6 §2.9);
- traffic ships emit, but detect nothing.

**The rules of engagement.** The civilian classes belong to the ROE category “merchants”.
- The scripts of the original missions do not see them: none chooses them as a target.
- The AI does not attack them through the identification error at alert 3 that applies to the neutrals declared by the
  mission (chapter E6): with 40 ships around it would be a massacre. The risk stays with the weapon: a searching
  missile can lock onto the wrong ship (chapter D3).
- At war with the neutrals, or with sandbox ROE that release them, they can be attacked like the others.
- They can collide with a submarine (chapter E3); ships do not collide with each other.

**The replay.** The trace records the neutral ships the player does not hold in contact at most every 25 s, and at
once if their state changes (hit, destroyed, masts): `RegistratoreTraccia::PASSO_NEUTRALI_S` in
`nucleo/traccia_replay.hpp`. So the replay still interpolates them (under 30 s) and the file stays small.

## 3. Sources and confidence

| What | Source | Confidence |
|---|---|---|
| Traffic separation schemes of Gibraltar (shape) and Ushant (1980-2003, 2003) | notes 26 §1.1, §3.1 (IMO SN/Circ.232; Mavor 1980) | medium; the 1980s vertices are an **ESTIMATE** |
| Flows of Gibraltar (140 a day in 1979-80), Ushant, the Baltic (HELCOM 2008 scaled back to the 1980s) | notes 26 §1.2, §3.1, §4.2 | medium for the data, the scaling an **ESTIMATE** |
| Lanes of Otranto, Barents, Faroe, Kunashir | notes 26 §2, §5, §6, §7: geography and great-circle arcs | **ESTIMATE** |
| 1980s ferries | notes 26 §1.4, §2.4, §4.3, §6.4 | low-medium for the lines, the frequencies an **ESTIMATE** |
| Fishing zones and seasons | notes 26 §1.3, §2.3, §3.3, §4.4, §5.3, §6.3, §7.3 | medium for the seasons, the numbers an **ESTIMATE** |
| Cap of 40 ships, 100 km, 10 km to overtake | game choice (cost) | — |
| Flight within 10 km of an explosion, for 30 minutes | game choice | **ESTIMATE** |
| One turn in four at the sensors, level A beyond 30 km | game choice (cost) | — |

## 4. Classic and Enhanced

The Classic has no traffic: there are only the mission's ships. Traffic belongs only to the Enhanced, with the
simulation rule and the acoustics.

## 5. How it shows in the game

- **Sonar:** merchant traces on the waterfall and different lines on the LOFAR. The ships are classified with the
  library: the civilian types are entries with clues. The signature analyzer seldom recognizes traffic by class: 3 to 4
  cases out of 78 between 3 and 20 km, with an average of 3-5 lines seen. Beyond 30 km the traffic stays at level A
  (chapter C2 §7).
- **Chart, periscope and radar:** the neutral contacts. The new types have the 3D model of the nearest type.
- **ESM:** the navigation radar of civilian ships (“civilian navigation radar”, `nav_civ`).
- **Options:** `--traffico si|no`, the sandbox's “CIVIL TRAFFIC” row (“MERCHANTS IN THEATERS” or “NOBODY”), the
  game code (Volume 1, chapter 11).
- **Replay:** the traffic ships are there, sparse if the player does not hold them in contact.

Volume 1: chapter 3 (civilian traffic on the sonar) and chapter 11 (the game code).

## 6. Calibration and tests

`test/prove_traffico.cpp` (`traffico:`):
- “at steady state the ships are as many as the flow says, repeatable”;
- “the ships move along, to the right on two-way lanes, and the fishing vessels stay on the bank”;
- “the cap keeps the nearest ones, exits and entries follow the player”;
- “scheduled ferries leave on time, and ships flee and are lost”;
- “the theater files load and the lanes have known types”;
- “with the water check the fishing vessels' tows do not cross an island”: 7,586 steps on the island without
  the check, 0 with it;
- “a fishing vessel with no reachable neighbors stays on its point”;
- “with the water check the lateral offset of the lanes stays off the islands”: a strait 3 km wide on a lane
  20 km wide, 5,909 steps on the islands without the check and 0 with it. The ship moves sideways at most 0.2 m per
  meter forward, and a ship fleeing toward the island stops at the coast.

The check on all missions (24/11/2026, `tools/re/prove/sonarista_b/terra.sh`): every mission of the library and
original scene on seeds 1 and 2, plus the test scenes, 7,200 s with traffic, with the position of every unit every
10 minutes. Before the lane fix there were 148 ship positions with less than 3 m of water; after it, none, and no
submarine below the seabed.

`test/prove_traffico_missione.cpp` (`traffico nella missione:`; “by default” here is the `Missione` on its own, which keeps
the traffic off until `usa_traffico` is called: the game turns it on in every match, §2.3):
- “off by default, on with real ships under the cap”;
- “the key traffico = false turns it off”;
- “same seed, same ships”.

Other tests:
- `test/diag_originali.cpp`: `traffico:` “commander and AI do not fire at the traffic ships” (three originals at war,
  two seeds, 40 minutes);
- `test/prove_traccia_replay.cpp`: `traccia:` “the neutral ships without contact every 25 s, at once if the state changes
  (sonar block 1)”;
- `test/prove_navi_civili.cpp` (`navi civili:`): the types and the signatures of the individuals (chapter C4).

The pipeline prints a warning (“ATTENZIONE”) if a lane finds no usable water, or if a zone has fewer than 5 points;
the file is written anyway.

## 7. Known limits and planned work

- Ships do not avoid each other: the lateral offset separates them, but two overtaking at the same offset can overlap.
  They do not collide, because the mission does not look at collisions between ships (chapter E3).
- Traffic ships do not avoid the player. They avoid shoals only through the lane validated by the pipeline and the
  water check on the offset. If the axis itself touches land, it is a data error to be fixed in the pipeline: today the
  check finds none.
- The water check applies only in the mission, which has the seabed. The module alone, in the tests, behaves as
  before, bit for bit.
- The time of the timetables is the mean solar time of the center of the theater, not the port's legal time.
- No time of day for fishing: the lampara boats at night and the return to port in the evening are not there. No ice
  closing the routes, apart from the icebreakers' months.
- The routes are one per lane: the fans outside the straits are separate lanes.
- Mission selection has no item for traffic: outside the sandbox it is turned off only from the command line.

## 8. References

- Code: `nucleo/traffico.hpp`, `nucleo/src/traffico.cpp`, `nucleo/navi_civili.hpp`;
  `missioni/src/missione_traffico.cpp` (`passo_traffico`), `missioni/src/missione.cpp` (the signature, the sensors, the
  scripts, the nets), `missioni/src/missione_forze.cpp` (`armi_libere_ia`), `nucleo/traccia_replay.hpp`
  (`PASSO_NEUTRALI_S`), `app/main.cpp` (`--traffico`, the test scenes), `app/codice_partita.hpp`,
  `app/regolazioni_sandbox.cpp`.
- Data: `data/motore/teatri/<teatro>.traffico.toml` (from `tools/pipeline/traffico.py`), `[civili.*]` in
  `data/motore/acustica.toml` (from `tools/pipeline/civili.py`), the civilian classes in `data/motore/classi.toml`, the
  radar in `data/motore/emettitori.toml`.
- Research: dossier 26 (`docs/ricerca/26_navi_civili_traffico.md`, notes `26_note/rotte_traffico.md`); dossier 03,
  dossier 09 §5.7.
- Project: `docs/20_sonar_blocco1.md` §3.
- Volume 2: chapters A1, C2, C3, C4, C6, C10, D3, E3, E6, F8.
