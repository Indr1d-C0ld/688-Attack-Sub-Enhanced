# A1. The engine

*Author: main session. Review of 29/10/2026 (game code version 2, with GPS). Status: reviewed (editor: kit).*

## 1. What it is for

The engine advances the world in fixed steps, always the same, whatever the screen's frame rate. Keyboard, mouse and
panels do not touch the simulation: they produce **orders** with the instant at which they take effect, and the engine
delivers them at the start of the step. With the same seed, the same options and the same orders the game is the same,
step by step. This is the basis of the **game code** (replaying the same game), the **replay**, **“Resume from here”**
(chapter F5) and the **regression** that holds the Classic fixed through every change.

## 2. The model

### 2.1 The fixed step

The clock is in `nucleo/orologio.hpp` (`Orologio`). The app creates one with the default step (`app/main.cpp`).

```
passo_µs = round(passo · 10⁶)
accumulato_µs += round(min(dt_reale, 0.25) · compressione · 10⁶)
n = accumulato_µs / passo_µs        (integer division)
```

- **Mission step**: 1/9 s, the rate of the original's VM (`PASSO_S` in `missione.cpp`). It is the same step used by
  the tests and by the 110-game survey, so the game with a window gives the same outcomes as the survey.
  The clock counts in whole microseconds (111,111 µs); the mission receives exactly 1/9 s.
- **Drawing and effects**: drawing interpolates positions and courses between the last two steps (`Mondo::interpolato`,
  with `alfa = accumulato / passo`), so motion is smooth at any frame rate; the interpolation is for the eyes only.
  Smoke, fire, spray and
  columns advance every frame, in substeps of at most 1/30 s (`Partita::anima_effetti`), and stay smooth.
- **Test scene** (no mission): 1/30 s.
- **Accumulation in whole microseconds**: in floating point `0.25 − 0.2 + 0.05` does not give 0.1 and a step would be
  lost.
- **Slow frame**: the real time of a frame counts for at most 0.25 s.
- **Compression**: from 1× to 64×, doubled or halved with Page Up and Page Down (`main.cpp`). At 64× a frame of
  0.25 s asks for 144 steps.
- **Cap**: at most 600 steps per frame (66.7 s of mission at 1/9 s). Beyond that the machine cannot keep up: the
  accumulator is reset and that simulated time is lost. The game stays deterministic, because orders carry the mission
  instant, not the real one.
- **Pause** (P): zero steps.

### 2.2 The mission substep

The mission (`missioni/src/missione.cpp`, `Missione::avanza`) splits each `dt` into substeps of at most
`PASSO_S = 1/9 s`, the step of the original's VM (9 per second). With the app's step (1/9 s) each step is a single
substep. The order within the substep:

1. the original's `DS:5100` counter (from 18 to 1, one per substep);
2. unit motion (`navigazione`), then time advances;
3. torpedoes, mines, AI breakdowns and tows, special sonars, mobile decoys, weapon transients;
4. **visit**: one unit per substep, in rotation (sinkings and player checks);
5. autopilot, **script timers** in order of time and of insertion;
6. weapon impacts (in the Enhanced on every pair), weather;
7. **sensors**: a single observer per substep, in rotation as in the original; crew and AI sonar operators, sonar
   alerts, soundscape;
8. radio, periscopes, electronics, collisions, diesel batteries, BQS-15, gunnery, airborne ASW and evasion;
9. contact history, **event log** (chapter F1), removal of destroyed units.

### 2.3 The game step

`app/partita.cpp`, `Partita::avanza(dt)`, once per step:

1. orders with instant ≤ mission time leave the log (§2.5) and go to the conn, to the interface, to the stations
   (which reject those of failed systems), to the Alfa's damage (vents, Tan), then to the mission;
2. `Missione::avanza(dt)`;
3. stations after the step: TMA (chapter C13), torpedoes, wire;
4. one frame of the replay trace, when needed (Enhanced only, chapter F5);
5. interface after the step (sonar tracker, lines on the chart);
6. damage to ships (`DanniMissione`) and to submarines (`DanniSottomarini`, Enhanced only), collected in the log;
7. world to draw, visual effects, composed alerts (gunnery, collisions, AI units), debriefing tracks every 20 s,
   snapshots for the mini postcards.

### 2.4 The seed and determinism

**The generator** is `Casuale` (`nucleo/casuale.hpp`): xoshiro256** seeded from splitmix64. It gives the same
sequence on every platform and compiler, unlike the `<random>` distributions. The core and the mission never read the
system clock (checked on the sources in `nucleo/src` and `missioni/src`).

**From the game seed** separate streams are derived, each with the seed mixed with a constant:
- the mission: initial variant with the exact probabilities of the original, dice for the scripts and the AI;
- acoustics (fluctuations, bearing errors), the sonar operator, the weather (with the theater, the mission and the
  date);
- damage to ships and submarines;
- the stations (the bearing scatter of the TMA without acoustics);
- the visual effects.

**Where the seed comes from:**

| Start | Seed |
|---|---|
| command line (`--missione`) | `--seme N`, default 1 |
| menu, original or library mission | new for every game (`seme_nuovo`) |
| game code (P on the selection screen, or `--codice`) | the one in the code |
| quick mission | the one in the quick mission's code (chapter F6) |
| editor, “Sea trial” | the editor's (chapter F7) |

`seme_nuovo` (`app/codice_partita.cpp`) mixes two reads of `std::random_device` and the monotonic clock with the
64-bit finalizer of MurmurHash3, and keeps 31 bits, as many as the game code carries. It never gives 0, which in the
career means “none”.

### 2.5 The order history

`nucleo/ordini.hpp`, `RegistroOrdini`. An order is `{istante, tipo, a, b, n, testo}` (instant, type, a, b, n, text);
there are 54 types (maneuvering, sensors, weapons, radio, periscopes, Alfa). The meaning of the parameters is that of
the original's commands.

- **Delivery**: at the start of the step the orders with instant ≤ time come out, in order of instant and, for equal
  instants, of insertion.
- **Late order**: an instant already past takes effect at the step in which it arrives. The history records the
  effective instant, so the replay delivers it at the same step. History is not rewritten.
- **Initial load** of the Torpedo Room: it is in the history and is applied before the first step.
- **Text**: one line per order, `istante nome a b n [testo]`, with numbers to 17 digits (it reads back identically);
  the load at the top on `carico ...` lines; `#` for comments. `--registra FILE` saves the history on exit,
  `--ordini FILE` replays it.
- **Rule**: same seed + same options + same history + same step = same game.

### 2.6 The game fingerprint

`Mondo::impronta()` (`nucleo/src/mondo.cpp`) sums up the state in 64 bits, to check determinism:

```
h = 64-bit FNV-1a over the 8 bytes of: x, y, course, speed of each unit in the world to draw; then the time
```

The windowless tests print it: `istantanea e1.bmp dopo 600 s simulati (impronta 04e232a67bbd1059)`. Not to be
confused with the fingerprint of the mission file in the game code (§2.7) or with the SHA-256 fingerprint of the
packages (chapter F7).

### 2.7 The game code

`app/codice_partita.{hpp,cpp}`. It recreates the same game of an original, library, editor or imported mission.
Quick missions have their own 13-character code, which generates them (chapter F6).

90 bits in 18 characters of the Crockford alphabet (`0123456789ABCDEFGHJKMNPQRSTVWXYZ`), in groups of six:
`XXXXXX-XXXXXX-XXXXXX`.

| Field | Bits | Contents |
|---|---|---|
| version | 3 | 2 (`VERSIONE_CODICE_PARTITA`) |
| origin | 2 | original, library, editor, imported |
| fingerprint | 32 | of the mission file (below) |
| seed | 31 | of the game |
| GPS | 1 | the GPS “1990+” option (chapter C12 §2.6) |
| 1989 stations | 1 | 1989 or modern mode |
| period chart | 1 | period chart or true bathymetry |
| realistic weather | 1 | dynamic or simplified weather |
| ASW | 2 | easy, normal, realistic, threat |
| sonar operator | 2 | none, recruit, average, expert |
| realistic navigation | 1 | perfect or realistic navigation |
| no traffic | 1 | 1: the game has no civilian traffic (chapter E10). Taken from the reserve on October 28, 2026: earlier codes read it as 0, that is, with traffic |
| check | 12 | CRC-12 of the preceding 78 bits |

- **Mission fingerprint**: 32-bit FNV-1a of the id, a null byte and the file without Windows carriage returns
  (`\r`). It changes if the mission changes. A 0 becomes 1.
- **CRC-12**: polynomial x¹² + x¹¹ + x³ + x² + x + 1. It catches every error within 12 consecutive bits: one wrong
  character (5 bits) and two adjacent characters swapped (10 bits).
- **Reading**: upper and lower case are equal, hyphens and spaces are ignored, O counts as 0, I and L count as 1.
- **Version 1** (until October 29, 2026) had a 32-bit seed and no GPS: the GPS bit was taken from the seed. V1 codes
  can still be read, with GPS off. The first character carries version and origin, so they can be told apart at a
  glance: v1 codes start with 4-7, v2 codes with 8-B (for example `8XGQT4-…`).
- **When it exists**: only in the Enhanced, for non-quick missions, with a seed of at most 31 bits and a readable
  file. The Classic has none.
- **Mission lookup**: among the originals (`data/missioni`), the library, the editor's missions and the imported ones,
  by fingerprint. With an origin other than “original”, date, time and theater center come from the scenario.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| 1/9 s step for the missions, separate from drawing | rate of the original's VM (`docs/originale/sensori_e_navigazione.md` §3.1) | high |
| VM at 9 steps per second, one observer per step | `docs/originale/sensori_e_navigazione.md` §3.1, from the disassembly | high |
| xoshiro256** and splitmix64 | Blackman and Vigna, published generators | high |
| FNV-1a (32 and 64 bits) | Fowler, Noll, Vo, published constants | high |
| CRC-12 and Crockford alphabet | classic CRC-12 polynomial; D. Crockford's Base32 | high |
| Cap of 600 steps per frame, 0.25 s per frame | design choice | **ESTIMATE** (against the “spiral of death”) |

## 4. Classic and Enhanced

Both use the same clock, the same `Missione::avanza` and the same order history. What changes is what runs inside the
step.

| | Classic | Enhanced |
|---|---|---|
| Start | command line, `--missione X` | menu, or `--regola simulazione` |
| Seed | `--seme`, default 1 | new for every game from the menu |
| Weapon impacts | those of the original (the step's observer) | every pair at every step |
| Detection | the original's additive formula | sonar equation (chapter C1) |
| Submarine motion | the original's kinematics | dynamics (chapter B1) |
| Damage | classic ship rule | physics of ships and submarines |
| Radio, weather, electronics, torpedoes, ASW, periscopes, gunnery, collisions, batteries | no | yes |
| Replay trace, TMA, game code, message queue | no | yes |

In the Enhanced these models switch on at the end of the first step, in the first `DanniMissione::avanza`
(`missioni/src/danni_missione.cpp`). The radio room and the weather are created earlier, because the briefing reads
them.

## 5. How it shows in the game

- **Time**: Page Up and Page Down for compression, P for pause. In the Enhanced compression returns to 1× by itself
  at every important event (chapter F1). Volume 1, §2.7.
- **The game code**: at the bottom of the briefing, on the outcome page of the debriefing (E), in the Honor Roll, in
  the replay data; on the terminal at startup (`codice partita: ...`). P on the mission selection screen, on every
  tab, lets you type one in. Volume 1, §11.4.
- **Resume from here**: chapter F5; Volume 1, §10.4.
- **Command line** for checks: `--istantanea FILE --secondi N` (windowless, prints the fingerprint), `--ordini`,
  `--registra`, `--seme`, `--codice`, `--riprendi-da T`, `--salva-traccia`. The game options can also be given on the
  command line, as in the menu: for example `--navigazione realistica` and `--gps` (chapter C12).
- **Measuring stutter:** the environment variable `MELCHIOR_REGISTRO_TEMPI=file` writes one line per frame, in the
  film and in the game, with times in ms; the columns are in the file header (`app/registro_tempi.hpp`). It keeps the
  lines in memory and writes them when the buffer is full and on exit, appending: a forced exit can lose the last ones.
  Off, it costs one comparison, and games do not see it.
- **The opening video is prepared in advance** (`CodaFilm`, `app/video_apertura.hpp`): a thread prepares frames and
  sound, and what is shown is tied to the samples already played, so picture and sound do not drift apart. It starts
  with 3 s ready, that is a few seconds of black at startup (5-7 measured), then runs at a fixed 30 frames per second.
  The queue reaches 20 s, up to 190 MB more, on top of the roughly 340 MB of the film's two games.

## 6. Calibration and tests

Automatic tests:
- `test/prove_menu_modo.cpp` (target `prove_menu`, separate from `prove` because it links to SDL): the mode, the
  Classic tabs, the form and deletion with keys and clicks. `--menu-prova FILE` runs the real menu hands-free (with
  `SDL_VIDEODRIVER=dummy`); the end-to-end tests are in `tools/re/prove/menu/e2e/`;
- `test/prove_nucleo.cpp`: “fixed-step clock”, “reproducible random generator”, “deterministic simulation” (two
  identical worlds, 3000 steps, the same fingerprint);
- `test/prove_ordini.cpp`: delivery by instant and by arrival, late order, saved history that reads back identically
  and gives the same deliveries again, load in the history;
- `test/prove_codice_partita.cpp`: round trip, one wrong character or two swapped ones do not pass, the fingerprint
  finds the mission and changes with the file, version 1 codes can still be read, without GPS;
- `test/prove_registro.cpp` (`registro:`): “deterministic, and the Classic does not change”;
- `test/prove_replay.cpp`: same seed, orders and load give back the log events with the same ids.

The regression lives in `tools/regressione/`. Each script takes the binary as an argument and works on a copy,
because the shared build may recompile while it runs.

| Script | What it does | Must give |
|---|---|---|
| `casi.sh` | 7 windowless games: fingerprint and md5 of the snapshot | the lines of `riferimento.txt` |
| `rilievo_classico.sh` | the 110 Classic games | “0 partite diverse su 110” (0 games differing out of 110) |
| `suite.sh` | all the engine tests | no red test |

The seven cases of `casi.sh`:

| Case | Game |
|---|---|
| c1 | SCENE1A, Classic, 600 s, Ship Control station |
| c2 | SCENE2A, Classic, 900 s, tube 1 loaded at 1 s and fired at 40 s |
| e1 | SCENE1A, Enhanced, 600 s, Sonar station |
| e2 | SCENE4A, Enhanced, 900 s, the same orders as c2 |
| e3 | SCENE1A, Enhanced, 30 s, test shock of 200 kg at 20 m, 90° |
| e4 | SCENE1B, Enhanced, 500 s, periscope trained on unit 2 |
| p1 | test scene, torpedo under the keel, 20 s |

**The 110 games** (`engine/strumenti/rilievo_missioni.cpp`): the 22 original scenes times 5 seeds, 3600 s each, with
a passive player, in substeps of 1/9 s like the VM. Per game: outcome and when, weapon hits, successful attacks out of
attempted, units destroyed, first detection of the player and by the player. `confronta_rilievo.py` compares them
with `engine/strumenti/riferimento/rilievo_missioni.tsv` (October 24, 2026). In the reference: 142 weapon hits, 117
successful attacks out of 170, 79 units destroyed; 62 games end with an outcome within the hour.

## 7. Known limits and planned work

- **Rate corrected on October 26, 2026.** Until then the app advanced the missions at 1/30 s. Each step was a VM
  substep, and sensors, visits and step counters ran 3.3 times more often than in the original: TORPEX with seed 1
  ended before 600 s with outcome 2, instead of at 900 s with outcome 5 as in the survey. Now the app runs at 1/9 s and
  the outcomes match.
- **Same build**: determinism holds with the same executable. Sines, cosines and square roots of the math library
  can change with the compiler, and the game code does not carry the engine version.
- **The fingerprint** looks only at position, course and speed of the units in the world to draw, and at the time. A
  different internal state (damage, contacts) shows only when the motion changes.
- **Two random streams have a fixed seed**, not the game's: the noises of AI breakdowns and the errors of the BQS-15
  (`missioni/include/missioni/missione.hpp`). They are deterministic, but the same in every game.
- **The first step of the Enhanced** (0.111 s) runs with the Classic rules (§4).
- A seed over 31 bits (`--seme`) has no game code.
- **Planned**: periodic snapshots of the state, to make replay and resume faster (`docs/00_ROADMAP.md`, item 16).

## 8. References

- Code: `nucleo/orologio.hpp`, `nucleo/casuale.hpp`, `nucleo/ordini.hpp` and `nucleo/src/ordini.cpp`,
  `nucleo/mondo.hpp` and `nucleo/src/mondo.cpp` (`impronta`, `interpolato`); `app/main.cpp` (clock, compression,
  seed, game code), `app/partita.cpp` (`Partita::avanza`), `app/codice_partita.{hpp,cpp}`;
  `missioni/src/missione.cpp` (`Missione::avanza`), `missioni/src/danni_missione.cpp` (switching on the Enhanced).
- Regression: `tools/regressione/casi.sh`, `riferimento.txt`, `rilievo_classico.sh`, `suite.sh`;
  `engine/strumenti/rilievo_missioni.cpp`, `confronta_rilievo.py`, `riferimento/rilievo_missioni.tsv`.
- Project: `engine/README.md`, `docs/00_ROADMAP.md`, `docs/11_comandi_e_stazioni.md` §2 (orders).
- Original: `docs/originale/sensori_e_navigazione.md` §3.1 (VM rate).
