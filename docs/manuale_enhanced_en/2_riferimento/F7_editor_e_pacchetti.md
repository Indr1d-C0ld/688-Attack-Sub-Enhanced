# F7. Editor and Packages

*Author: trailer-1. Review of 31/10/2026 (the “unit classifies” and “player near” conditions, the “depth” and “noise” actions, safed and shore-controlled mines, the “command mines” action, the library at 41 missions, the variable comparisons, the “remove unit” and “rescued” actions, close trailing) and of 06/11/2026 (scenes M3, M4 and T5-T9, the date of the scenes, AI missile fire). Status: reviewed.*

## 1. What it is for

The editor lets you build a mission without writing code: theater, units, routes, zones, objectives, “when… then…”
rules, briefing. The result is a mission file like those of the originals, playable at both
levels. The `.m688m` package is used to exchange missions: whoever receives one imports it safely, because of the
package only the description of the mission goes in, never its code. The same tool was used to make the library
of 41 ready-made missions (23 for the 688 and 18 for the Alfa) and the test scenes of interactions between AI units.

## 2. The model

### 2.1 The scenario

The **scenario** is the mission as an author conceives it (`missioni/scenario_missione.hpp`, `ScenarioMissione`). It is
shared by the editor, the quick missions (chapter F6), the library and the test scenes.

| Part | What it contains |
|---|---|
| header | code, title in Italian and English, author, theater, boat (688 or Alfa), date and time, situation (peace, crisis, war), paranoia, difficulty, duration |
| weather | simplified, realistic for the theater, or fixed (wind, sea, visibility…) |
| load | outfit, stowage, weapons in the tubes, mission type, passengers |
| units | class, side, position, depth, course and speed, waypoints (cyclic or with an exit), behavior and parameters, reserve, hidden |
| zones | named circles, for the rules; a zone can also be an area declared by the radio room (operating area, ASW free area, protected area), at the start or with a message |
| objectives | primary and secondary, of the log types (chapter F1): sink, hit, protect, reach, detect, remain undetected, survive, mine, variable, contact, photo, inviolate zone, TLAMs arrived, box; for visual recognition, identify (the last correct visual classification), rangefinder (the ranges read within a relative error) and estimated course (the courses from the AOB within an error in degrees; the ESTIMATE item chooses AOB AT PERISCOPE or TMA ON MATE, chapter C13 §2.3) |
| rules | conditions and actions from a closed vocabulary (§2.3) |
| briefing | the paragraphs of the orders, in both languages |
| radio | the Enhanced radio room messages (chapter C11) |
| other (Enhanced) | minefield already laid, initial damage to the boat, exercise weapons, the situation with the local party, navigation, the TLAM library |

**The Enhanced unit keys:**
- `stato`: disabled, aground (stopped until someone tows it) or wreck (sunk, resting on the bottom, silent);
- `batteria`: the initial charge of an AI diesel boat; below 0.3 it goes to snorkel, at 0.05 it is forced to surface;
- `sonar_speciale`: an active sonar different from that of the class (level, frequency, pulse, transducer);
- `armi_esercitazione`: the weapons the unit launches are inert;
- `emcon`: the starting EMCON (silence, navigation, search, intermittent, engagement); empty, that of the side.
  Events can only raise it;
- `luci`: the navigation lights at night (docs/27): underway (moto), at anchor (fonda), fishing (pesca), restricted in
  ability to maneuver (manovra_limitata), not under command (non_governa), off (spente); empty, the engine chooses them from the type,
  the speed and the war (warships and submarines darken ship in war);
- `cisterne`: the state of a tanker's cargo tanks: ballast (zavorra), inerted ballast (zavorra_inerte, with inert gas); empty, loaded (E2);
- `parte = "luogo"`: the unit belongs to the third armed side, the country of the theater (M7). Its starting situation with the
  other two sides is the mission key `situazione_luogo = { usa, urss }`; without it, the local party is at peace with everyone.

**The Enhanced mission keys** for missiles (chapter D3):
- `navigazione = { sigma_iniziale_nm, realistica_di_serie }`: the starting error of the estimated position, with
  realistic navigation (chapter C12); with `realistica_di_serie = true` the menu offers realistic navigation
  when the mission is chosen, and the player turns it off with N;
- `tlam`: the onboard library of TLAM missions, each with the target, the launch point (PLP), the landfall, the
  time on target and its window. The execution order comes in a radio message (`esecuzione_tlam`).

### 2.2 The behaviors

Editor missions use behavior **library 2**; quick missions use library 1, which stays as it was so as not to
change their files.

| Behavior | What it does |
|---|---|
| route only | follows the waypoints and nothing else |
| ship (`R_nave`) | follows the route; on an enemy subsurface contact it turns toward it, pings and, if the rules of engagement allow, attacks (it leaves enemy ships to the engine's gunfire and to missiles; in quick missions from version 2) |
| submarine (`R_sottomarino`) | listens, closes, launches if the rules allow, evades torpedoes by going deep |
| aircraft (`R_aereo`) | the aircraft patrol; with Enhanced airborne ASW it is guided by the air controller (chapter E5) |
| trailing (`R_pedina`) | on the enemy contact it moves to the chosen range and stays there, at the same speed, without being noticed |
| close trailing (`R_pedina_vicino`) | only a submarine and only on the player: with a good track it keeps in the player's baffles at the chosen range, 20 m of depth from the player, and follows the player's maneuvers with a delay; a turn or an abrupt stop can lead to a collision. If the player pings within 3 km it breaks off and leaves (S24) |

**Per-unit parameters** (empty: the mission's value applies): paranoia (0-3: ping, average tracks, closing,
alarm), salvos of a submarine, weapon range in miles, trailing range (default 2 nm).

**In the Enhanced** (docs/18, phases 3 and 4) the behaviors ask the engine for:
- the AI's rules of engagement (`m688.armi_libere`): in crisis only after a hostile act between the sides, never in the
  operating area of a friendly submarine;
- the alert (`m688.allerta`), which rises with events and never drops below the paranoia;
- the solution (`m688.soluzione`): submarines and ships launch only on an estimated position, and until there is one the
  engine runs the TMA legs on its own;
- the torpedoes remaining (`m688.armi_rimaste`);
- whether the target is a noncombatant (`m688.bersaglio_non_combattente`: merchant ships, fishing vessels, spy ships): until
  weapons are free no behavior locks onto it, not even one of an enemy side (the fishing vessel in peacetime); in
  war an enemy convoy remains a target.

In the Classic these functions do not answer, and the paranoia and the situation of the mission apply.

Ships hunt before firing (**ESTIMATES**):
- the first ASW salvo comes after 13 minutes on the current contact (`m688.tempo_contatto`; in the Classic after 330
  hunting passes): it is the hunt up to PROBSUB;
- after each salvo the ship waits 20 passes before the next one;
- after 6 salvos it goes back to listening on its route, and attacks again only after 120 passes on the reacquired contact.

### 2.3 The rules

A rule is “when *all* these conditions are true, then do these actions”. It is checked every **10 s**, on
its unit: that of a “unit in zone” condition, otherwise the player. As a rule it fires only once.

**Conditions** (`CondizioneScenario::Tipo`):

| Condition | True when |
|---|---|
| time | at least N seconds have passed |
| unit hit, unit out | the unit is hit (or sinks); it is no longer in play (sunk or gone) |
| player in zone, out of zone | the player is inside, or outside, a zone |
| unit in zone | the unit is inside the zone |
| alarm | an AI unit has raised the alarm |
| player has launched, hostile has launched | the player has launched a weapon; a hostile unit (or a given one) has launched one |
| variable | an author variable is =, > or < a value (other comparisons, such as >=, are a verification error) |
| rule fired, objective accomplished | another rule has fired; an objective has been achieved |
| player below / above knots | the player goes below, or above, a speed |
| player at depth, on the surface, masts raised | between two depths; on the surface; with periscope or antenna raised |
| contact on, no contact on | the player has had N minutes of contact on a unit; has not heard it for N minutes |
| ping nearby | the player has pinged within N meters of a unit |
| unit sees, unit does not see | an AI unit has had, or has lost, contact on another for N minutes |
| near the cable | the player is near a ship's towed array cable (Enhanced) |
| unit on the surface, disabled, in tow | a surfaced diesel boat; a disabled or grounded unit; in tow |
| player has transmitted | the player has made a transmission of a type (contact, attack, situation, acknowledgment, request, forecast) after N seconds |
| event | the log has an event with that name (grounding, collision, exercise hit…) after N seconds |
| unit classifies | the sonar operator of an AI unit has classified another unit (the player, if not specified) with at least a confidence: NONSUB, POSSUB, PROBSUB, CERTSUB (CERTSUB only visually: from acoustics the sonar operator gets to PROBSUB, C5 §2.5); or its contact is long (Enhanced) |
| player near | the player is less than N meters from a unit (the true position: the rule acts as umpire) |

**Actions** (`AzioneScenario::Tipo`):

| Action | What it does |
|---|---|
| message | an onboard message: a code from the original or a text of one's own (codes from 1000) |
| end mission | ends with an outcome of its own and its text, with the category (success, failure…) |
| variable | assigns, adds to or subtracts from an author variable |
| behavior, go to | changes a unit's behavior; sends it to a point, with a new speed |
| enter the scene | brings in a reserve unit |
| ASW cue | gives the antisubmarine aircraft a point and a radius in which to search |
| alarm | sets off the alarm |
| move zone | moves the center of a zone |
| radio | immediately broadcasts a radio room message |
| situation | changes the AI's weapons: peace, crisis, war; among all the sides, or only between two (USA, USSR, local) |
| lay mines | a unit lays N mines of a type, one every N seconds (Enhanced) |
| breakdown, tow, cast off tow | disables or repairs a unit; a unit takes another in tow; lets it go |
| exercise | makes a unit's weapons inert, or makes them live again |
| attack unit | an AI submarine attacks a target ignoring side, rules of engagement and noncombatants; with value 1 even without a solution, on the true data (the planned exercise shot). It applies only to submarines: ships fire with the war situation between the sides |
| launch missile | a unit fires N model anti-ship missiles (1 if not specified) at a target (the player, if not specified), planned on the position it holds for it; in the Classic it is the script's MISSILE |
| depth | a submarine goes to a depth (in meters) at the model's rate: it dives or comes up (the SSBN of S14, the Charlie of S15) |
| noise | a unit makes an 11-second transient noise: a hand grenade in the water, a charge or a signal grenade (S14, S15, S16) |
| command mines | the shore-controlled mines of a group (all, if not specified) are handed to the station, which detonates them under a submarine passing over them (S18) |
| remove unit | the unit leaves the game without being destroyed: a boat that sinks out of the player's sight (S23) |
| rescued | the rescue: how many men were saved out of how many were in the water. It counts for the “all rescued” achievement and, in peacetime, for the career; the last one applies (S23) |

**The scenario variables**: 1 counts the player's launches (from the kit), 10 is the phase, 11 the alarm, from 100
the salvos per unit, from 200 the rules fired, from 300 the ten author variables.

### 2.4 The writer and the file

A single **writer** (`scrivi_missione_lua`) turns the scenario into the **format 1** Lua file
(`docs/09_schema_missioni.md`), the same as the 22 converted originals:
- the mission table with the units, the Classic-level models per class, the objectives, the texts;
- the scripts for behaviors, routes and rules, with the Classic API `m688.*`;
- the player's commands and weapons from the kit of the player's side (`data/motore/missioni_rapide/kit_*.lua`);
- for editor missions, the declarative block `editor = { formato_editor = 1, scenario = { … } }`, which the engine
  ignores.

The writer is **deterministic**: the same scenario gives the same text, and a scenario re-read and rewritten gives the
same file, byte for byte. `leggi_scenario` re-reads the `editor` block in the sandboxed environment (§2.6), without running the
scripts.

**The identifiers.** The engine treats units 0 and 1 as the two players of the original: the player is always
0, and the library missions number the other units starting from 2.

### 2.5 Verification

`verifica()` lists the problems before saving, each with a stable code and the unit to show.
- **Errors** (the mission is not written or cannot be played): no player or two, units on land, duplicate
  identifiers, unknown classes or behaviors, objectives without a unit or without a zone, rules that name units, zones,
  messages or rules that do not exist, a rule that looks at different units, rules of engagement with unknown names, mines on land,
  initial damage with unknown systems, unknown states and transducers, an attack or a missile launch on an unknown target or on the unit itself.
- **Warnings** (it plays, but perhaps not as intended): routes that cross land, zones or objectives off the
  chart, reserve units that no rule brings in, empty rules, mines on unsuitable bottom depth, odd duration.

### 2.6 The sandboxed Lua environment

Other people's missions must not be able to do harm. Two defenses:

**On reading** (scenarios and packages, `missioni/src/lua_isolato.hpp`):
- libraries: base without `dofile`, `loadfile`, `load`, `require`, `collectgarbage`, `print`; `math`, `string`,
  `table`. No `io`, `os`, `package`, `debug`;
- text only, no precompiled bytecode;
- a fake `m688`, whose functions do nothing;
- a cap of **64 MB** of memory and **50 million** instructions at load time.

**In play** (`LimitiScript`, `app/partita.cpp`): missions in the imported folder run with a cap of
**10 million instructions per call** of a handler and **64 MB** of memory. When the cap is exceeded, the call ends
with an error in the log and the game continues. The editor test (which simulates 10 minutes) uses the same limits.

### 2.7 The `.m688m` package

The package is the mission file with, in addition, the block:

```
pacchetto = { formato_pacchetto, formato_missione, formato_editor, libreria, autore, creato,
              dipendenze = { teatro, impronta_teatro, classi = { … }, impronta_classi, dati_rapide },
              impronta = "sha256:…" }
```

- `impronta`: the SHA-256 of the file with the hash value zeroed. It detects a corrupted or half-modified file;
  it is not a signature.
- `impronta_teatro`, `impronta_classi`: they tell whether the importer has the same bathymetry and the same models.

**Import**, in order:
1. the hash;
2. the formats (package, mission, editor);
3. the scenario, read in the sandboxed environment;
4. the dependencies: the theater and the classes;
5. the `m688` functions used by the code: only known ones;
6. the **rewrite**: the file is regenerated from the scenario with this game's writer. If the package's code
   was different from the regenerated one (modified by hand, or from another version), a warning says so.

A rejected package says so, with the reason, in Italian. The folders sit next to the service records: `missioni_editor`,
`missioni_importate` (with `da_importare`, `importati`, `rifiutati`) and `missioni_esportate`.

### 2.8 From an original mission

`scenario_da_originale` opens in the editor one of the 22 converted missions, in its most likely variant. It takes over theater,
side, units (positions, depths, courses), outfit, tubes, briefing and the objectives that do not depend on the scripts. The
behaviors become those of library 2. The logic of the original scripts is not carried over: a note lists the
units and objectives left out.

### 2.9 The library

The library is made with the editor by a tool (`strumenti/libreria_missioni.cpp`): each mission is a scenario
written in C++, saved as a `.lua` file and as a `.m688m` package in `data/missioni/libreria`. Two series: the
**original** ones (`LIB-I…`) and the **historical** ones, inspired by Cold War episodes (`LIB-S…`, dossier 23). The
subject sheets are in `docs/17_libreria_missioni.md`.

<!-- generato: libreria_missioni -->
| Code | Title | Boat | Theater | Situation | Difficulty | Duration |
|---|---|---|---|---|---|---|
| LIB-I01 | The Iron Whale | 688 | Faroes and Norwegian Sea | peace | 4 | 2 h 30 |
| LIB-I02 | The Teriberka Fisherman | Alfa | Barents Sea, Kola approaches | crisis | 3 | 2 h |
| LIB-I03 | Shallow Water, Taut Nerves | 688 | South-western Baltic Sea | peace | 4 | 2 h |
| LIB-I04 | The Gate of Hercules | Alfa | Strait of Gibraltar | war | 5 | 3 h |
| LIB-I05 | The Defector | 688 | Strait of Otranto | crisis | 3 | 2 h |
| LIB-I06 | The Yekaterina Bridge | Alfa | Kunashir Strait and Sea of Okhotsk | war | 5 | 3 h |
| LIB-I07 | Wounded Wolf | 688 | Celtic Shelf margin | war | 4 | 4 h |
| LIB-I08 | Long Shadow | Alfa | Faroes and Norwegian Sea | peace | 4 | 3 h |
| LIB-I09 | Under the Bastion | 688 | Barents Sea, Kola approaches | peace | 5 | 3 h |
| LIB-I10 | Race to the Wreck | Alfa | Celtic Shelf margin | peace | 2 | 2 h 40 |
| LIB-I11 | The First Echo | 688 | Faroes and Norwegian Sea | war | 3 | 2 h |
| LIB-I12 | Launch Window | 688 | Barents Sea, Kola approaches | war | 4 | 3 h |
| LIB-I13 | Silhouettes in the Strait | 688 | Strait of Gibraltar | peace | 2 | 1 h 30 |
| LIB-I14 | Levanter | 688 | Strait of Gibraltar | peace | 3 | 1 h 30 |
| LIB-I15 | Running Lights | 688 | Strait of Gibraltar | peace | 4 | 1 h 30 |
| LIB-I16 | The White Bastion | 688 | Kunashir Strait and Sea of Okhotsk | peace | 5 | 4 h |
| LIB-I17 | The Yekaterina Sill | Alfa | Kunashir Strait and Sea of Okhotsk | peace | 3 | 3 h |
| LIB-S01 | Vestfjord | 688 | Faroes and Norwegian Sea | peace | 1 | 1 h 30 |
| LIB-S02 | Mining Ship | 688 | Kunashir Strait and Sea of Okhotsk | peace | 2 | 2 h |
| LIB-S03 | Quarantine | 688 | Celtic Shelf margin | crisis | 3 | 3 h |
| LIB-S04 | Ivy Bells | 688 | Kunashir Strait and Sea of Okhotsk | peace | 5 | 4 h 30 |
| LIB-S05 | The Cable Guard | Alfa | Kunashir Strait and Sea of Okhotsk | peace | 3 | 2 h |
| LIB-S06 | Tankers | 688 | Strait of Gibraltar | crisis | 3 | 3 h |
| LIB-S07 | Cork | 688 | Barents Sea, Kola approaches | war | 4 | 2 h 30 |
| LIB-S08 | Valona | Alfa | Strait of Otranto | crisis | 2 | 1 h 30 |
| LIB-S09 | Aport | Alfa | Faroes and Norwegian Sea | peace | 4 | 4 h 30 |
| LIB-S10 | The Frigate's Cable | Alfa | Celtic Shelf margin | peace | 3 | 2 h |
| LIB-S11 | Hold the Line | Alfa | South-western Baltic Sea | crisis | 3 | 2 h |
| LIB-S12 | The Hunter Group | Alfa | Strait of Otranto | war | 3 | 1 h 30 |
| LIB-S13 | Outlaw Shark | 688 | Strait of Otranto | peace | 2 | 1 h 30 |
| LIB-S14 | The Waiting Trailer | Alfa | Celtic Shelf margin | peace | 3 | 2 h 30 |
| LIB-S15 | The Anchorage | 688 | Strait of Otranto | crisis | 4 | 3 h |
| LIB-S16 | The Ladder | Alfa | Faroes and Norwegian Sea | peace | 4 | 2 h |
| LIB-S17 | Under the Bow | Alfa | Kunashir Strait and Sea of Okhotsk | peace | 4 | 3 h |
| LIB-S18 | The Archipelago | 688 | South-western Baltic Sea | peace | 5 | 2 h 30 |
| LIB-S19 | Holy Stone | 688 | Barents Sea, Kola approaches | peace | 4 | 3 h |
| LIB-S20 | Five Hundred Yards | 688 | Celtic Shelf margin | peace | 3 | 2 h 30 |
| LIB-S22 | The Long Way Round | Alfa | Celtic Shelf margin | peace | 4 | 4 h |
| LIB-S23 | Two-Degree Water | Alfa | Barents Sea, Kola approaches | peace | 3 | 4 h 30 |
| LIB-S24 | Zero Depth | Alfa | Kunashir Strait and Sea of Okhotsk | peace | 3 | 2 h |
| LIB-S25 | Boomer's Shadow | 688 | Celtic Shelf margin | peace | 3 | 6 h |
<!-- fine: libreria_missioni -->

### 2.10 The spectator test scenes

The seven scenes of dossier 24 §8.9, plus S8 for the local party (M7), are test missions in
`data/missioni/prove`, in ten files (S1 and S3 also have a variant: S1G in war, S3A seen from the Alfa), written
by the same writer with `strumenti/scene_interazioni.cpp`. They show the interactions between AI units that the
player can see: a KPUG that finds an allied submarine, a frigate trailing a Victor III, a torpedoed
convoy, the crisis that turns into war, a local Koni that at 15 minutes declares war on the USA. In the same
folder the tool writes:
- the two missile scenes, M1 (anti-ship with escort and a neutral) and M2 (TLAM), which serve the firing page
  (chapter D3);
- M3, for the spy experiment (chapter T12 §10): a Slava with a Krivak and, at 120 km, two Perrys, without a script
  that orders the firing;
- M4, for the radio plot to submarines: a Victor III and, at 40 km, a convoy with a Perry. The Victor hears the convoy
  on its own, so it does not measure the hunt on the datum (chapter E6 §7).

The trailer scenes, shot for the periscope:
- T1: a Victor III at 1,500 m, to be hit with `--urto-unita` to see the violent broach (chapter B3);
- T2: a Slava at 1,500 m firing two P-500 missiles at a Perry, with sea state 4 and rain (chapters D3, E7);
- T3: at night, an alerted Perry firing at the Alfa with its periscope raised (chapter E4);
- T4: a Ka-27 hunting the 688 by day, in a hover with its dipping sonar down (chapter E5);
- T5, T6 and T7: under the bastion ice pack with the Delta III ahead, in a polynya, and at the ice edge with the Il-38 hunting;
- T8 and T9: the night of I15 with the ships within reach of the eyepiece, and the Moroccan coast up close.

They are not in the menu: they are played with `--cartella-missioni data/missioni/prove`. Started from the command line or from code they take
the date from their file (`app/data_missione.hpp`), as from the menu, and `--data` and `--ora` override it. The plan is
`docs/18_interazioni_ia.md`.

<!-- generato: scene_prova -->
| File | Scene | Boat | Theater | Situation |
|---|---|---|---|---|
| `PROVA_M1_ANTINAVE` | M1 - Antiship shot with escort and a neutral | 688 | Faroes and Norwegian Sea | war |
| `PROVA_M2_TLAM` | M2 - TLAM: launch area and uncertain navigation | 688 | Barents Sea, Kola approaches | war |
| `PROVA_M3_ORIZZONTE` | M3 - Beyond the horizon | 688 | Faroes and Norwegian Sea | war |
| `PROVA_M4_QUADRO` | M4 - The submarine beyond the horizon | 688 | Faroes and Norwegian Sea | war |
| `PROVA_S1G_KPUG_GUERRA` | S1G - KPUG and allied SSN (war) | 688 | Barents Sea, Kola approaches | war |
| `PROVA_S1_KPUG` | S1 - KPUG and allied SSN | 688 | Barents Sea, Kola approaches | crisis |
| `PROVA_S2_PEDINAMENTO` | S2 - A Perry trails a Victor III | 688 | Faroes and Norwegian Sea | peace |
| `PROVA_S3A_BASTIONE_ALFA` | S3A - The bastion from the Alfa | Alfa | Barents Sea, Kola approaches | war |
| `PROVA_S3_BASTIONE` | S3 - The intruder in the bastion | 688 | Barents Sea, Kola approaches | war |
| `PROVA_S4_DUE_SSN` | S4 - Two friendly SSNs in the same water | 688 | Faroes and Norwegian Sea | war |
| `PROVA_S5_CONVOGLIO` | S5 - A merchant torpedoed in the convoy | 688 | Celtic Shelf margin | war |
| `PROVA_S6_USCITA` | S6 - The Typhoon sails | Alfa | Barents Sea, Kola approaches | peace |
| `PROVA_S7_PORTAEREI` | S7 - The crisis turns to war | 688 | Strait of Gibraltar | crisis |
| `PROVA_S8_LUOGO` | S8 - The local party | 688 | Strait of Otranto | peace |
| `PROVA_S9_STURGEON_PACK` | S9 - The Sturgeon under the pack | Alfa | Kunashir Strait and Sea of Okhotsk | peace |
| `PROVA_T1_EMERSIONE` | T1 - A stricken submarine comes up | 688 | Celtic Shelf margin | peace |
| `PROVA_T2_MISSILI` | T2 - Missiles in a heavy sea | 688 | Faroes and Norwegian Sea | peace |
| `PROVA_T3_FUOCO` | T3 - Gunfire at night | Alfa | Celtic Shelf margin | war |
| `PROVA_T4_ELICOTTERO` | T4 - The helicopter | 688 | Barents Sea, Kola approaches | war |
| `PROVA_T5_VOLTA` | T5 - The ice canopy | 688 | Kunashir Strait and Sea of Okhotsk | peace |
| `PROVA_T6_POLYNYA` | T6 - The polynya | 688 | Kunashir Strait and Sea of Okhotsk | peace |
| `PROVA_T7_MARGINE` | T7 - The ice edge | 688 | Kunashir Strait and Sea of Okhotsk | peace |
| `PROVA_T8_FANALI` | T8 - Running lights up close | 688 | Strait of Gibraltar | peace |
| `PROVA_T9_COSTA` | T9 - The coast up close | 688 | Strait of Gibraltar | peace |
<!-- fine: scene_prova -->

`scene_interazioni --semi N` plays them in the Enhanced on N seeds, with the player stationary, and summarizes who sees whom among hostile
sides and when, the weapons in the water, who is hit. Run without options, the tool rewrites `data/missioni/prove`: for
a test, `--uscita CARTELLA` must be used. `--apertura` writes the two scenes of the opening video into `data/motore/apertura`
(`docs/29_video_apertura.md`), outside the mission lists.

## 3. Sources and confidence

The editor and the packages are tools, not physical models: here the sources are the formats and the security choices.

| Item | Source | Confidence |
|---|---|---|
| Mission format 1 | the 22 converted originals, `docs/09_schema_missioni.md` | high (verified on the originals) |
| Classic-level models per class | `data/motore/missioni_rapide.toml [modelli]`, from the originals; analogies for the new classes | high, **ESTIMATE** (analogies) |
| SHA-256 | FIPS 180-4, tested on the official vectors | exact |
| Sandboxed environment limits (64 MB, 50 and 10 million instructions) | chosen wide for real missions, tight for endless loops | **ESTIMATE** |
| Rule check every 10 s | design choice: often enough for zones, cheap for the scripts | **ESTIMATE** |
| Library subjects | dossier 23 (episodes), dossiers 01-03 (platforms, theaters) | medium |
| Test scenes | dossier 24 §8.9 | medium |

## 4. Classic and Enhanced

The file written by the editor uses the Classic API, so the mission plays at both levels. In the Classic the
Enhanced keys are ignored: radio, laid mines, initial damage, state, battery, special sonar, exercise weapons, airborne
ASW, EMCON, local party, navigation and TLAM. The “launch missile” action in the Classic becomes the script's MISSILE
(log and warning to the player), without the missile model. In 1989 there was no editor: the missions were programs for the scenario VM (chapter A3).

## 5. How it shows in the game

- **Mission selection, “Editor” tab** (Volume 1, ch. 11.2): the list of library missions (LIB.), the
  player's own and imported ones (IMP.), “+ New mission”, “+ From an original”. Enter opens the editor, G plays, I imports.
- **The editor**: the “PLANNING ROOM” console (chapter E9 §2.9.5), with the theater chart in the graphics of the
  Navigation station and eight tabbed pages (Mission, Units, Routes, Areas, Objectives, Rules, Briefing, Test). At the bottom of
  each page, the verification with its indicator light and the first two warnings; the common footer with the keys Esc, S, E and G. In the
  Briefing page there is also the “Radio (Enhanced)” view.
- **The Test page**: simulates 10 minutes in the Classic (units, messages, hits, outcome, script errors), saves (S),
  exports (E), sea trial (G); below, the verification warnings in red (errors) and in yellow (warnings), and a click
  shows the unit.
- **The debriefing** and the Honor Roll mark the origin “editor” or “library”.

## 6. Calibration and tests

- `test/prove_scenario_missione.cpp`: identical writing and re-reading, verification, rules, Enhanced keys
  ((`scenario:`) “state, breakdown and tow…”, “photo, inviolate zone, unit to reach, initial damage and special
  sonar”, “exercise weapons, hit objective, wreck and special sonar transducer”, “the ‘lancia_missile’ action
  is written, read back and verified (I11)”), the radio files of the 22 originals.
- `test/prove_editor_missione.cpp`: “new mission, units with the mouse, texts, saving and reading back”, “a quick mission
  opened in the editor and all the pages drawn”.
- `test/prove_pacchetto_missione.cpp`: “SHA-256 on the FIPS 180-4 vectors”, “exported and imported, the mission is
  the regenerated one”, “rejected: corrupted files, files of other versions, with unknown dependencies or functions”, “the
  to-import folder, imported and rejected moved”.
- `test/prove_libreria_missioni.cpp`: the library files up to date, the packages that import, 30 minutes at both
  levels; for each mission the prepared victory and defeat. For I11, in the Enhanced, the Slava fires its P-500 missiles at the
  surfaced 688 at 35 km (at 340 s, with the radar contact flickering in sea state 4).
- `test/prove_interazioni_scene.cpp`: the test scenes are read, verified, rewritten identical and played on
  two seeds; eight dossier expectations “to be completed” (only with `M688_PROVE_LUNGHE=1`).

## 7. Known limits

- The editor does not place weapons: the `esercitazione` key on a reserve torpedo can only be written by hand.
- The rule vocabulary is closed: no free scripts. This is intentional, for safe packages.
- A rule looks at a single unit: two different units need two rules.
- The library has 41 missions (23 for the 688, 18 for the Alfa): including the three visual recognition ones (Volume 1, ch. 11.3), the two under the ice (I16 and I17, Okhotsk), those of 30/10/2026, from S14 to S20, and the four of 31/10/2026, from S22 to S25.
- Scenario mines can be safed (`sicura = true`: inert forever, but mine-hunting sonars see them) or shore-controlled (`comandata = true`, with a `gruppo`): safe until `m688.comanda_mine` hands them to the station, then they detonate under a submarine passing over them. The “command mines” action hands them to the station, by group (S18).
- The `navigazione` and `tlam` keys are written and re-read by the writer, but the editor does not yet have entries for them: today they are
  used by the library (I12) and scene M2. Nor does the starting alert per side have an entry; the radio zones,
  the radio room rules of engagement and the per-unit EMCON do.
- “Launch missile” fires one salvo per rule: a “once only” rule gives a single salvo. The P-500 does not launch under
  20 km; a salvo outside the plan's limits is wasted.
- AI anti-ship missile fire has existed since 29/10/2026 (chapters D3 §2.7, E6 §2.13.1): a unit with its class's missile, in the Enhanced with the forces, fires on its own.
  The “launch missile” action remains for missions that want the firing at a precise moment.

## 8. References

- Code: `missioni/scenario_missione.hpp`, `missioni/src/scenario_missione.cpp`, `missioni/pacchetto_missione.hpp`,
  `missioni/src/pacchetto_missione.cpp`, `missioni/src/lua_isolato.hpp`, `app/editor_missione.cpp`,
  `app/scelta_missione.cpp`, `app/partita.cpp`, `strumenti/libreria_missioni.cpp`, `strumenti/scene_interazioni.cpp`.
- Data: `data/missioni/libreria`, `data/missioni/prove`, `data/missioni/API.md`, `data/motore/missioni_rapide.toml`.
- Project: `docs/09_schema_missioni.md`, `docs/17_libreria_missioni.md`, `docs/18_interazioni_ia.md`.
- Research: dossier 23 (Cold War episodes), dossier 24 §8.9 (interaction scenes).
- Related chapters: F6 (quick missions), F1 (log and objectives), A3 (original missions), C11 (radio), E5 (airborne
  ASW), Volume 1 ch. 11.
