# F5. Replay and Resume

*Authors: disassembler (trace and replay), main session (resume). Review of 27/10/2026. Status: reviewed (editor: kit) for the resume, reviewed (editor: kit)
also for the trace and the replay.*

## 1. What it is for

The replay shows the game from above, once the mission is over, with the truth or with the picture the player had. The
**resume** (“Resume from here”) puts the player back in command from an instant of the game: the same mission, the
same seed, the same options, the same orders up to that instant, and from then on the player decides again. It is used to try
another choice at the moment things went wrong. The mission as played stays on record exactly as it was: the
resume does not count for the career.

Underneath is the **trace**: while you play, the game is recorded to a file, with the truth of all units and the
picture the player had. The replay, the statistics (chapter F4) and the heatmap come from the trace; the trace
only reads, and the game does not change.

## 2. The model

### 2.1 The trace and the replay screen

The code is in `nucleo/traccia_replay.hpp`, with the adapter from the mission `missioni/traccia_missione.hpp`
(`fotogramma_da`); the screen is `app/replay.hpp` (`SchermataReplay`).

**What is recorded** (`RegistratoreTraccia`): one frame every 5 s, every 2 s if there are aircraft or weapons in the water, and
one at every new event in the log (chapter F1). Each frame has:
- **the truth**: all units, with position, depth, course, speed, state, raised masts (periscope, antenna,
  array), launcher and wire;
- **the player's picture**: the contacts with their letter, quality, bearing, estimated position and believed
  class; the new TMA bearing lines; the target;
- **the interface data** (`DatiApp`, filled in by the app): sonar mode, sensor, beam, filter, station,
  quiet ship, target, firing solution proposed by the MATE;
- **the bookmarks**: the log events in the frame in which they appear (record `E`), with type, texts,
  interest, whether they were known to the player, the unit and the fields the statistics need (target, range,
  classes, side, classification).

**The `.m688tr` file** is self-describing:
- the text header holds the metadata (mission, origin, code, commander, theater, player, `ripresa_da`) and the
  record schema, with the field names, type and quantization. A newer reader reads by name, ignores the
  fields and records it does not know and leaves missing ones at their defaults;
- the bodies are quantized integers in zigzag varints, delta-coded per unit and per contact;
- one keyframe every 60; each frame carries its own length, so a corrupted one is skipped up to the next
  keyframe;
- two hours with some fifty units fit in a little more than one and a half megabytes (1.63 MB with version 2 in a
  synthetic test of 50 units; 1,800 s of sandbox on S4, 26 kB).

**Version 2** (27/10/2026, for the sandbox: chapter F8) adds new records. Version 1 traces can still be read,
with the new fields at their default values, and a version 1 reader skips the records it does not know:
- **`V`**: the estimated position, the full navigation ellipse (semi-axes and orientation), the alert and the emissions
  on the air of every unit. It is written only when they change (the estimate by 10 m, the ellipse by 5 m or 5°) and in
  keyframes;
- **`A`**: the AI's TMA in progress (target, legs, solution with position, course and speed, observability) and the
  weapons on board (weapons remaining, tubes loaded), when they change;
- **`E`**: the bookmarks also take the weapon, the believed class and the position;
- **`I`** (`EventoIa`): the AI facts the log does not have. They are collected by `RaccoltaTraccia`:
  - the new, solid and lost contacts of all units;
  - with `Missione::registra_statistiche` (the sandbox) also the first possible instant, the launches with the
    launcher's estimate, the TMA solution, the evasions with the threat, everyone's emissions, the AI's navigation fixes;
  - the events of the model's torpedoes;
- **`K`** (`ContattoUnita`): the contacts of every unit, with quality, bearing, estimated position, sensor and believed
  class. One line at state changes, at movements at most every 15 s, and a “lost” one after 30 s of absence;
- **`P`** (`QuadroParte`): the picture of every side (`Missione::quadro_parte`), written every 5 s when it changes.

`Traccia::quadro_unita(osservatore, t)` and `Traccia::quadro_parte(lato, t)` rebuild the picture of a unit and of a
side at an instant, for the “unit” and “side” views. `aggiungi_fotogramma(traccia, fotogramma)` adds to the in-memory trace
what the reader would get from the file, for the sandbox God's-eye view.

**Reading**: `carica_traccia`, then `Traccia::istante(t)` interpolates position, depth and speed in a straight line and the
course on the circle; the player's picture goes in steps, as it was. `segnalibri(traccia, interesse_min, noti)` gives the
events in time order, for the timeline.

**Where it is kept**: in a career, `replay/<comandante>/`, with the file name in the service record (`VoceMissione::replay`); outside
a career and for resumes, `replay/liberi/`, where `pulisci_replay_liberi(20)` keeps the last 20.

**The replay screen** (`SchermataReplay`), on the theater chart (the VGA background, like the editor), without
re-simulating. In replay mode it is in variant C of the visual polish (chapter E9 §2.9; 28/10/2026, main session):
the “ANALYSIS ROOM - REPLAY” console with the large chart in one screen (about 618×358 pixels), two panels above the
chart and the timeline as a thin strip (`grafica/quadro`). The sandbox live replay keeps the
earlier layout (chapter F8). What is there:
- two views, V to toggle between them:
  - **truth**: all units with NTDS and APP-6 symbols by side and domain, the wakes of the last 5 minutes, the weapons
    in the water by type with the wire to whoever guides them, the emissions, the raised masts. The symbols, with their halo, come from the
    common module `grafica/simboli_carta` (chapter E9; Volume 1, §5.6);
  - **player's picture**: the boat, the contacts with their letter and estimated position (or the bearing line
    alone), the TMA lines and the proposed solution;
- I and O zoom; the mouse wheel does the same, in steps of 1.5×, around the point under the pointer
  (`app/trascina_carta.hpp`), but does not turn off following: while the chart follows the boat, at the next step it returns to it.
  Dragging moves the chart, which stops following the boat until you click on the right of the header (“FOLLOW
  THE BOAT (CLICK)”); at bottom right, the 10-mile scale;
- at bottom left on the chart, the **legend** with the real symbols from `simboli_carta`: “WHAT YOU KNEW” in the picture,
  “ALL UNITS” in the truth;
- at top right, the **readout** (256 pixels wide): the last 4 events and the **vertical profile** of the last
  10 minutes, that is, the depth of the boat and of the target with the bottom and the mission's thermoclines;
- under the chart, the **timeline** (`quadro::fascia_tempo`): each event is a tick, the resume a green line.
  The color (`colore_evento`) depends on the type alone, and is that of the log line in the God's-eye view, where the grays are
  written in phosphor. In the readout the reds are in light red (index 12) and everything else in phosphor.
  - **Red** (24), whatever hits, does damage or is a weapon leaving: `lancio_giocatore`, `lancio_nemico`, `lancio_ia`, `colpo`,
    `colpo_esercitazione`, `affondamento`, `artiglieria_salva`, `artiglieria_colpo`, `artiglieria_ia`, `collisione`,
    `collisione_ia`, `incaglio`, `danno_subito`, `scram`, `camera_di_lancio_persa`, `cavo_impigliato`, `avaria_ia`,
    `fuoco_amico`, `fuoco_amico_ia`, `provocazione`, `infrazione_roe`, `mina_posata`, `mina_esplosa`, `esito_tlam`.
  - **Yellow** (27), danger escaped or in progress: `avvistato`, `fix_radiogoniometria`, `evasione_ia`, `ritirata_ia`,
    `emersione_emergenza`, `emersione_forzata`, `siluro_evitato`, `allarme_siluro`, `esca_sedotta`, `esca_ia`, `danno_domato`,
    `posti_di_combattimento`, `artiglieria_vicino`, `quasi_collisione`, `incsea`, `cavo_toccato`, `attacco_simulato`,
    `marcatore_avvistato`, `esposizione_lunga`, `esm_rischio_alto`, `ping_subito`, `ping_sonar_immersione`, `aereo_in_sorvolo`,
    `boa_vicina`, `ingresso_zona`, `acque_territoriali`, `attraversamento_mine`.
  - **Cyan** (5), the discoveries: `scoperta`, `classificazione`, `scoperta_ia`, `ingaggio_ia`, `mina_scoperta`.
  - **White** (2): `inizio` and `fine`.
  - **Gray** (27), the rest: radio, routine, measurements. `intervento` is the only one at full height, because it already has the triangle in the
    color of its family above the bar. `classificazione_ia` is gray on purpose: 74 events in S5, in cyan they would cover the
    real discoveries.

  The type counts, not the case: `posti_di_combattimento` is yellow even for “Secure from battle stations”, which with interest 20 is a
  dot, `acque_territoriali` even when leaving, `esito_tlam` is red even if the missile is lost.
  The height gives the interest (`EventoMissione::interesse`, 0-100): from 70 the whole strip, from 50 two thirds, from 30 one third,
  below that a dot on the line. The most interesting are drawn over the others, the time cursor over all of them. In the
  picture view, unknown events do not appear; in the sandbox God's-eye view they are all there. P plays and pauses; + and − (on the numeric keypad too) and Page Up and Page Down change the speed from
  1× to 64×; the arrows jump 30 s; Tab and Shift+Tab go to the next event and to the previous one; a click on the strip
  jumps there;
- the common **footer**: ESC EXIT, V VIEW, ENTER RESUME HERE, also on click; the game code at the end
  of the help line;
- the AI events (launches, AI discoveries) are on the timeline, but in the player's picture they are not known.

For the resume only this matters: the replay screen, opened with P from the debriefing, returns with Enter the instant
shown (`SchermataReplay::riprendi_da`), and exits.

### 2.2 Where you resume from

| From | How | Confirmation |
|---|---|---|
| debriefing | R (or the “R  RESUME FROM HERE” button) on the current event; disabled on the outcome page | yes: “RESUME COMMAND FROM T+HH:MM:SS?”, Enter yes, Esc no |
| full replay | P from the debriefing, then Enter at the chosen instant | no: Enter is the choice |
| command line | `--missione X --ordini FILE --riprendi-da T` (with or without a window) | — |

The replay reopened from the service record, in the Captains' Roster, does not resume: the mission is no longer there.

### 2.3 What is kept

`app/main.cpp`, `ripresa_da` and the game loop. The game is recreated from scratch with:
- the same **mission** and the same folder;
- the same **seed** and the same **simulation rule**;
- the same **options**: 1989 or modern stations, period chart or real bathymetry, weather, ASW, sonar operator, acoustic
  variations, chart style;
- the same **start date and time** and the same position of the Sun;
- the **starting load** of the Torpedo Room, which is in the order history and is applied before the first step
  (the briefing and the Torpedo Room are not repeated);
- the **orders** in the history with an instant **less than** T (that of the event or of the replay). Orders from T on are
  discarded.

From the file (`ripresa_da_testo`): order lines with instant ≥ T are discarded; load and comments remain.

Not kept: the chart overlay (lines, marks, events, datum), the MATE's proposal, the time compression (it restarts at
1×). The sonar operator's notebook is re-read from its file, as in every game.

### 2.4 The reconstruction

`app/main.cpp`, `ricostruisci`. The game is replayed without drawing it:

```
while mission time < T:
    view lighting at the time of the step (for effects)
    Partita::avanza(passo)                      passo = 1/9 s (chapter A1)
    every 200 steps: waiting screen
```

- **The orders** come from the history, at the same instants: with the same step the game is the same (chapter A1).
- **The resume begins** at the first step that reaches T, that is, T rounded up to the step. The event at T has already
  happened: you resume right after it.
- **The sonar waterfall** (waterfalls, trackers, recorder for ACINT) is interface only and is the most expensive part:
  it stays frozen until the last 10 minutes of mission before T (600 s), which give it back its recent history.
- **The audio** restarts from the instant of the resume: hits, salvos and thunder already past do not sound.
- **The waiting screen**: on a black background, in the center, “REBUILDING THE SITUATION” in yellow, “RESUMING FROM
  T+HH:MM:SS”, the mission time reached, a 400-pixel bar that fills in green. It is redrawn every 200 steps,
  that is, every 22.2 s of mission replayed.
- **Closing the window** during the reconstruction exits the game.

Without a window (`--istantanea`) the reconstruction is the same, without the screen; then the game continues up to
`--secondi`, and the terminal prints `ripresa da T s (N ordini prima)`.

### 2.5 After the resume

- The player is in command. The new orders are added to the history, after the replayed ones.
- At the end of the mission:
  - the replay trace is saved among the last 20 free ones, never in the commander's folder; it carries the instant of the
    resume;
  - the **statistics** are not recorded, neither the global ones nor the commander's (`registra_statistiche` exits
    immediately with a resume);
  - the **debriefing** opens as always, with the caption “RESUMED FROM T+HH:MM:SS - DOES NOT COUNT FOR THE CAREER” on the
    chart;
  - no **outcome**, ceremonies, achievements or Honor Roll: on leaving the debriefing the game ends.
- **You can also resume from a resume**: R in its debriefing asks again, with the line “THE NEW RESUMPTION DOES NOT
  COUNT FOR THE CAREER EITHER.”. The history is that of the resumed game: the replayed orders plus the new ones.

### 2.6 The career of the original game

Before the first resume the mission goes on record as it is (`app/main.cpp`, debriefing loop):
1. the player asks for the resume in the debriefing;
2. if the career is not closed yet, it is closed now with the mission as played (`chiudi_partita`): score,
   decorations, promotion or disciplinary action, achievements, Honor Roll; the service record is saved;
3. the trace of the original game is saved (in the commander's folder if the mission counts);
4. the reconstruction starts.

If the player asks for the resume before having seen the outcome pages, those pages are not shown: their
effect is already in the service record, and the service record remembers them.

**Why the resume does not count.** The career measures a mission played once, in the fog. Whoever resumes has
already seen the debriefing, often with the truth: they know where the units were and what they did. And if the resume
counted, you could replay the stretch that went wrong until it went right. That is why the original mission stays on
record as it was, and the resume is worth only as an exercise (`docs/00_ROADMAP.md`, item 16: “before the resume the mission
goes on record as it is”).

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Resume by deterministic reconstruction from the history | roadmap requirement 16; chapter A1 | high (verified, §6) |
| Waterfall frozen until the last 10 minutes | game design choice, measured | **ESTIMATE**: enough history for the waterfall on screen |
| Screen every 200 steps | game design choice | — |
| The resume outside career and outside statistics | project rule (`docs/00_ROADMAP.md` item 16) | — |

The trace and the replay screen have no parameters to calibrate: the recording rates (5 s, 2 s with aircraft and
weapons in the water, one keyframe every 60) are design choices, measured on the file size (shared note
`replay-traccia-proposta.md`, approved on 26/10/2026).

## 4. Classic and Enhanced

- **Resume from the debriefing and from the replay**: only in the Enhanced, because only there are there a debriefing and a trace.
- **From the command line** (`--ordini FILE --riprendi-da T`) it also works in the Classic; the starting load applies
  only in the Enhanced.
- The 1989 Classic had nothing like it.

- **The trace** is recorded only with the Enhanced simulation rule. It only reads: the survey of the 110
  Classic games stays identical.

## 5. How it shows in the game

- Volume 1, §10.4 “Resume from here and the replay”; §10.2 for the debriefing.
- The debriefing: the “R  RESUME FROM HERE” button and the question in the center of the chart; the resume caption at top
  left.
- The reconstruction waiting screen (§2.4).

- The replay screen, P from the debriefing or from the service record in the Captains' Roster: chart, views with V, timeline,
  vertical profile (§2.1; Volume 1, §10.4).

## 6. Calibration and tests

- **Resume check** (25/10/2026, `docs/00_ROADMAP.md` item 16): without a window, with
  `--ordini FILE --riprendi-da T`, the game resumed after the last order ends with the same fingerprint and the same
  image as the whole game.
- **Cost** (same source, measured with the old step of 1/30 s; at 1/9 s there are 3.3 times fewer steps): 1,600 s of
  Enhanced (SCENE1A) are reconstructed in 169 s with the waterfall frozen until the
  last 10 minutes, against 314 s with the waterfall always on. 60% of the time goes to the acoustic spectrum (sonar operator and
  waterfall).
- Related automated tests:
  - `test/prove_replay.cpp`: (`replay:`) “same seed, orders and load give back the log events up to the chosen
    instant”, that is, the same events with the same ids, load included;
  - `test/prove_replay_schermo.cpp`: Enter in the replay screen gives the instant (300 s) for the resume; Esc does not;
  - `test/prove_statistiche.cpp`: a resume does not enter the statistics;
  - `test/prove_ordini.cpp`: the saved history is read back identical.
- The reconstruction in `app/main.cpp` has no automated test of its own.

- Trace tests, `test/prove_traccia_replay.cpp`:
  - (`traccia:`) “two hours with 50 units fit in a little over one mega; it is read back and interpolated”;
  - (`traccia:`) “the by-name schema withstands renamed fields, new types and a corrupted frame”;
  - (`traccia:`) “a real mission, the frame from the mission, the file and the folders”;
  - the “traccia v2” tests:
    - round trip of the new records;
    - a v1 trace written by hand with the old schema;
    - the collection on an Enhanced scene and on SCENE1A, Classic and Enhanced, from the first step;
    - the God's-eye view against the re-read file;
    - the K record and the picture of a unit;
    - the P record, empty too.
- Screen tests, `test/prove_replay_schermo.cpp`: the theater and the chart; play and pause, speed, jumps, events,
  click on the timeline; the AI events on the timeline and not known to the player.

## 7. Known limits and planned work

- **Replaying costs**: the time grows with T (about one tenth of the mission time, on the machine used for the measurement).
  **Planned**: periodic snapshots of the state, from which to restart without replaying everything.
- **The sonar history** before the last 10 minutes is missing: waterfalls, trackers and the ACINT recorder lose
  it, and with them the tracker reports in the message log and the tracker lines on the chart.
- **The player's picture in the trace** of the resumed game comes from the reconstructed interface: for the
  replayed part it is poorer than the original.
- **Overlay and MATE** are not reconstructed: the chart restarts clean.
- **The outcome pages** of the original game are not seen if you resume before leafing through them (§2.6).
- **The game code** shown in the debriefing of the resume is that of the original game: it recreates it from scratch, not
  from the instant of the resume.
- **Same version**: the resume is exact with the same executable (chapter A1).

- **The trace samples**: between two frames the replay interpolates, so a short turn or a weapon passing in
  less than 2 s are seen smoothed.
- **The contacts of every unit (record K)** are lines at changes, not a state at every frame. An estimated position
  that moves less than 100 m in 15 s stays that of the last line.
- **The replay does not re-simulate**: it shows what was recorded, without the acoustics or the waterfall of that moment.
  To listen again there is only the resume.

## 8. References

- Code: `app/main.cpp` (`Ripresa`, `ripresa_da`, `ripresa_da_testo`, `ricostruisci`, waiting screen, debriefing
  loop), `app/debriefing.cpp` (R, confirmation, `imposta_ripresa`), `app/replay.cpp` (`riprendi_da`),
  `app/interfaccia.cpp` (`ricostruzione`), `app/partita.cpp` (`ImpostazioniPartita::ripresa_da`),
  `nucleo/ordini.hpp` (`RegistroOrdini`), `nucleo/src/statistiche.cpp` (`registra_statistiche`).
- Project: `docs/00_ROADMAP.md` item 16, `docs/12_schermate_di_missione.md` (M5).
- Chapters: A1 (fixed step and history), F1 (debriefing and outcome), F2 (career).

- Trace and replay code: `nucleo/traccia_replay.hpp`, `nucleo/src/traccia_replay.cpp`,
  `missioni/traccia_missione.hpp`, `app/replay.hpp`, `app/replay.cpp`.
- Project: shared note `replay-traccia-proposta.md`.
