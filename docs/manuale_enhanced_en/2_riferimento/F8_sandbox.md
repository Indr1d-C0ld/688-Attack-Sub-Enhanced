# F8. The Sandbox

*Author: kit (editor), from the code of main session, runtime, trailer-1 and disassembler. Review of 29/10/2026.
Status: reviewed (editor: kit); V1, V2 and V3 (series, ready-made slides and plan for the originals) hooked in. Update
of 18/11/2026: the sweeps of the mine and ice sonars in the technical statistics (§2.5).*

## 1. What it is for

The sandbox is a game without a player. You choose a mission, adjust its sides and watch it unfold.
The boat is commanded by an AI captain with the same sensors and the same rules as everyone else, and the spectator sees the
truth that no unit sees. It serves to see doctrines at work and to measure them: who detected whom and when,
how long it took to react, how good its TMA was, how the weapons performed. The plan is
`docs/19_sandbox.md`; Volume 1 explains it in chapter 12.

## 2. The model

### 2.1 The game without a player

- **Start** (`app/main.cpp`). V in mission selection (`scelta_missione.cpp`) opens `SchermataRegolazioni`
  (`app/regolazioni_sandbox`), then the game starts with `o.sandbox`. From the command line: `--sandbox`, which enforces the
  Enhanced simulation rule; `--codice` also accepts the sandbox code.
- **The mission** runs with `Missione::senza_giocatore(true)`, which `Missione::sandbox()` reads back:
  - off the career: no service record, roster, achievements, outcome or ceremonies, and not even the cumulative statistics,
    global or the commander's. The trace goes among the free replays (the last 20);
  - the log tells the boat's story in the third person (chapter F1);
  - the AI captain (`missioni/comandante_ia`, chapter E6 §2.17) commands the boat with the player's `Ordine` orders,
    which pass through the order log. Its level is that of the boat's side (the Pact if
    `flag & 0x10`, otherwise NATO).
- **The settings** are applied before the first step:
  - `Missione::regolazioni` per side (`RegolazioniParte`: situation, ROE, level, alert, loadout; chapter E6
    §2.17);
  - `Missione::interruttori_ia` for the switches (chapter E6 §2.18);
  - `registra_statistiche(true)` for lists R1-R6 (chapter F1 §2.1).
- **The end:** the game ends at the maximum duration (`durata_min`), at the outcome if `ferma_all_esito`, or with Esc;
  the same way without a window.
- **Civilian traffic** is turned off anyway in the test scenes (`prove/`, `PROVA_`).

### 2.2 The settings

`RegolazioniSandbox` (`app/regolazioni_sandbox.hpp`), 29 rows. The screen is in variant A of the visual
polish (chapter E9 §2.9): the three sides in columns, the game, the parts of the AI as toggle switches with indicator lights; cyan for a
value changed from the defaults, yellow for the selected row; the common footer (Esc, S, Enter). Up and Down pick the
row, Left and Right change the value; a click on the selected row changes it.

| Field | Values | Default |
|---|---|---|
| per side (`nato`, `patto`, `neutrali`): `situazione` | mission, peace, crisis, war | mission |
| `roe` | mission, weapons hold, weapons free | mission |
| `livello` | mission, recruit, regular, expert | mission |
| `allerta` | -1 (the mission's), A0-A3 | -1 |
| `carico_per_classe` | false, true | false |
| `meteo_realistico` | true: by theater and season; false: sea state 3, clear | true |
| `navigazione_realistica` | true: realistic; false: perfect | false |
| `anni_89` | true: 1989 stations and sensors; false: modern | false |
| `seme` | empty (new every game), then 1, 2, 3... | empty |
| `durata_min` | from 15 min to 24 h, in quarter hours | 120 |
| `ferma_all_esito` | | true |
| `ferma_eventi` | in a window, time compression drops back to 1× at every `lancio_giocatore`, `lancio_nemico`, `lancio_ia`, `colpo`, `affondamento`, `emersione_emergenza`, `mina_esplosa` (`main.cpp`); currently without effect in the God's-eye view (§7) | false |
| `traffico` | the theaters' civilian traffic (chapter E10); off anyway in the test scenes | true |
| `difesa`, `armi`, `reazioni`, `forze`, `esm_ia`, `sonaristi_ia` | AI switches | all on |

### 2.3 The sandbox code

`scrivi_codice_sandbox` and `leggi_codice_sandbox` (`app/codice_partita`): 30 characters, 150 bits.
- **The base** is shared with the game code: mission, seed, options (weather, navigation, era...).
- **For each side:** situation 2 bits, ROE 2, level 2, alert 3, loadout 1.
- **The rest:** the duration in quarter hours (7 bits, from 1 to 96), “stop at the outcome” and the six switches (7 bits),
  `ferma_eventi` (1 bit, taken from the reserve: older codes read it as off), `traffico` (1 bit, 1 = without,
  taken from the reserve: older codes read it as on), the reserve up to 138 bits and a 12-bit CRC.
- **The base** of the sandbox code does not carry the game code's traffic bit: this field carries it. Weather,
  navigation, sensors and seed of the slide are in the base.

The sandbox code has no version of its own: it uses that of the game code (`VERSIONE_CODICE_PARTITA`) and is
recognized by its length (intentional). P in mission selection reads it and reopens the settings already filled in; from the command
line `--codice` plays it, and `--seme` overrides the seed in the code, which is how series play N seeds of the
same slide. The codes of the test missions (`data/missioni/prove`) can be found again from `--codice` and from the menu.

The per-side settings, the duration and the switches have no command-line options of their own: the way is the
sandbox code, which carries them all. `--sandbox --missione X` without a code uses the defaults.

### 2.4 The God's-eye view

`SchermataReplay` with `dal_vivo(true)` (`app/replay`, by trailer-1), in place of the stations.
- **The data:** it receives every frame the game writes to the trace (`dopo_fotogramma`). Beyond the last
  sample the units advance by dead reckoning, for at most 6 s.
- **Time:** advanced by `main`, from 1× to 256× (`RichiesteVivo`).
- **The views**, with V:
  - `verita`;
  - `parte_nato`, `parte_patto`: the side's picture, record P of the trace (`quadro_parte`, `VoceQuadro`);
  - `unita`: a unit's contacts, record K, with its TMA and tubes (`tma_ia`, `tubi_carichi`).

  In the side views C puts the truth of the others underneath, in gray.

  In the after-action replay the views are only `verita` and `quadro`.
- **The log:** from the E records (the log events, `testo_it`) and from some I facts: solid track, contact
  lost, acquisition, decoy, explosion and target lost by torpedoes.
  - Identical lines from the same unit within 60 s of the last identical one are merged, with “(XN)”.
  - The side filter and the type filter split the lines by substring of the event type. The classes are:
    detections, weapons, maneuvers, alert and radio, captain.
- **The symbols:** those of `grafica/simboli_carta` (chapter E9; Volume 1, §5.6).
- **The look:** the God's-eye view keeps the earlier layout (header, chart, log column, time
  line); variant C of the visual polish applies to the after-action replay, to the statistics and to the series (chapter
  E9 §2.9), not yet to the God's-eye view.

### 2.5 The technical statistics

`statistiche_sandbox(traccia)` (`nucleo/statistiche_sandbox`, by the disassembler) and the screen
`SchermataStatisticheSandbox` (`app/statistiche`), which opens with S from the spectator debriefing.

**The sources:**
- the U samples of the trace, with the raised masts, and their V records (position estimate, ellipse, alert,
  emissions). The A records (the TMA in progress and the weapons on board) serve the “unit” view, not the statistics;
- the E events of the log;
- the I facts from the collection and from lists R1-R6: `contatto_nuovo`, `contatto_solido`, `possibile`, `lancio`,
  `evasione`, `emissione`, `emissione_fine`, `punto_nave`, `siluro` (`contatto_perso` serves the God's-eye view
  log, not the statistics);
- the player's pictures.

The P and K records are not used by the statistics. Without I records (an old trace) detections fall back on the
`scoperta_ia` and `scoperta` events, and the screen warns about it.

**The definitions:**
- **Detection chain**, for each observer-target pair from different sides (weapons excluded):
  - contact, with the sensor and the true range, from the first `contatto_nuovo`; solid from the first `contatto_solido`;
  - possible from the first `possibile` of any sensor;
  - classification from the first `classificazione_ia` (or the player's `classificazione`), right or wrong.
  - **The delay** is contact minus possible: how long it took the observer to detect what physics already
    allowed it to.
- **TMA**, from the `tma_ia` events: the legs; the solution (code 1), from first contact; abandonment (code 2). The error
  at the first launch on that target is the distance between the position estimated at launch (R3) and the true one, plus the course
  and speed errors. For the player, without R3, the MATE's proposed solution is used.
- **Weapons:** every unit of the weapon category that is not a decoy.
  - The duration runs from the first to the last sample; the wire is the time with a valid `collegata`.
  - The outcome is one of these: hit (a `colpo` with that weapon), kill (the last hit before the sinking),
    decoyed (seduced), ran out, still running at the end, otherwise missed.
  - Depth charges and rockets without a weapon unit count as one attack per `colpo`, a hit if the blow did
    damage (a failed charge explodes with damage 0). Gunfire between AI units counts the same way,
    with the gun as the weapon class: the log writes the `colpo` also for missed shots, with value 0, and the
    debriefing calls them “Missed shot”.
- **Pk**, per side and per weapon class: hits over launched. A weapon's side is that of the launcher. A decoy is
  effective if it seduced a torpedo.
- **Reactions**, only between hostile sides: NATO and Pact with each other, the local party with either one (the trace does not have the
  situation of every pair: it is an estimate):
  - detection: the first contact on a hostile;
  - alert: the first rising `allerta_forza`;
  - engagement: `tma_ia`, `ingaggio_ia`, or the captain in TMA or in attack;
  - launch: `lancio_ia` or `lancio_giocatore`;
  - threat: the first contact on a hostile weapon;
  - evasion: `evasione_ia`, `esca_ia`, `ritirata_ia`, the captain in defense, or R4, whichever comes first.
- **Exposure:**
  - the time with periscope, antenna or array out, from the samples, excluding gaps over 30 s;
  - radar, ping and radio from R5; without R5 the radar comes from the samples' emissions (record V), ping and radio from the
    log (`ping_attivo`, `trasmissione`, `messaggio_ia`);
  - the sweeps of the mine- and ice-avoidance sonars (BQS-15, the Sturgeons' BQS-8, MG-70, MG-24), from R5 (`sonar:<sensore>`,
    since 18/11/2026): the SONAR column of the exposure page, separate from pings;
  - counter-detection: a new contact from another side via ESM, or while the unit was emitting, or within 60 s of one of
    its pings or sweeps.
- **Navigation:** the error between estimated and true position, time-averaged and maximum, and the navigation fixes (events
  `punto_nave` for the player, R6 for the AI).
- **Per side:** losses are the sinkings; kills inflicted go to whoever fired the last hit. The exchange is
  inflicted over lost (the inflicted if it lost none). Detections made and suffered count only between hostile sides. The sides
  are NATO (cyan), Pact (red), neutrals (green) and, in missions that have it, the local party, “LOCAL” in
  yellow (see §7).

**The screen** (variant C of the visual polish, chapter E9 §2.9): the “ANALYSIS ROOM - SANDBOX
STATISTICS” console with the pieces from `grafica/quadro`. Five tabs (summary by side, detection chains, weapons, reactions and
TMA, exposure and navigation), with Tab or a click on the tabs; the arrows scroll the tables; alternate rows
are shaded. Page 1 has two screens: on the left the table, on the right “GRAPHS” (detections made and suffered, launches
and decoys, the mean times from detection to alert, to solution and to engagement). Pages 2-5 have one wide
screen. The common footer has TAB NEXT PAGE and ESC BACK, also on click. The tabs are described in Volume 1
§12.6. A click on a row with a time opens the replay from there (`SchermataReplay::vai`).

### 2.6 The series

**The tool**, `strumenti/serie_sandbox` (trailer-1):

```
serie_sandbox --semi N [--da S] [--lavori J] [--uscita CARTELLA] [--secondi T] [--motore melchior688]
              (--codice <sandbox code> | -- <melchior688 --sandbox arguments>)
```

- **How it plays:** each game is played by `melchior688 --sandbox --codice ... --seme k --salva-traccia` in its own
  process, so it is identical to the slide with its code and the sandbox setup stays in one place only, in `main.cpp`.
  `--secondi` is only a ceiling (normally 4 hours): the game ends by itself at the outcome or at the settings' `durata_min`,
  120 minutes if nobody changes it, even with a longer `--secondi` and even if the mission has a longer written
  duration. To play it all, raise `durata_min` in the code. `--da` defaults to 1,
  `--lavori` to the number of processors minus one.
- **The summary:** for each trace it computes `statistiche_sandbox`, which also gives the outcome of the game (`esito`,
  `esito_testo`), then aggregates them with `riassunto_partite`:
  - for each number, mean, deviation, minimum, maximum, q10, median, q90 and n, that is, the games that have the value;
  - the frequencies of the outcomes, with the unfinished games (outcome -1);
  - the Pk per side and per weapon class, summed over the games.

  The per-side numbers (`StatParte`, `numeri_parte`) are: exchange, lost, inflicted, detections made and suffered, mean detection
  delay and range, launches and hits, decoys, the mean times of reaction, engagement, launch, solution and
  evasion, the mean legs, the error at launch, exposure (periscope, antenna, radar, ping, sonar
  sweeps, radio, counter-detections), the navigation error and the navigation fixes. It writes `serie.toml` (format in `app/serie_dati.hpp`):
  - `[serie]`: mission, code, first seed, seeds, duration, date;
  - `[esiti]`: per outcome code, games, text and frequency;
  - `[parti.nato]`, `[parti.patto]`, `[parti.neutrali]`: the summary of each number;
  - `[pk.X]`: per side and per weapon class, hits and launched;
  - `[[partita]]`: seed, outcome, trace, and the game's numbers per side (-1 if missing).

  Next to it are the traces `partita_N.m688tr` and each game's output, `partita_N.txt`. From the game there is also
  `serie.txt`, the tool's output.
- **The exit status:** 0 if all games have their trace, 1 otherwise. Missing games do not enter the summary, and
  the seeds in the summary must be consecutive: after a gap the summary stops.

**From the game** (S in the settings, `main.cpp`):
- 10 seeds, from 1 to 10, with `--lavori` equal to the processors minus one, at most 4, and `--secondi 90000`; meanwhile the
  window counts the games done;
- the folder is `serie/<missione>_<data e ora>/` in the game's data folder (`~/.local/share/melchior688`,
  next to `replay/`);
- when the series is over the screen opens; `melchior688 --serie CARTELLA/serie.toml` reopens it, and with `--pagina K
  --istantanea X` draws it without a window.

**The screen** (`app/schermata_serie`, trailer-1) is in variant C of the analysis room (chapter E9 §2.9.3): the
“ANALYSIS ROOM - SANDBOX SERIES” console, the screen with the header (mission, games and seeds) and the tabs,
the common footer with the help line “TAB PAGE   ARROWS FIGURE OR SCROLL   CLICK A GAME: THE REPLAY” and two
keys, TAB NEXT PAGE and ESC BACK, also with a click; Tab, the click on the tabs, Esc and Enter as in Volume
1, §12.8. NATO is in light cyan (index 11), the Pact in light red (12). It has three pages. The charts are by
kit (`grafica/grafici_serie`):
- **outcomes:** `barre_esiti`, with the outcome code and name and “times OF total”, because the 1989 font does not
  draw the “%”; below, the Pk by weapon of each side (“hits OF launched”, summed over the games), the code and
  the date;
- **by side:** `riga_dispersione` for each number in `numeri_parte`, NATO and Pact on the same scale: mean ± dev,
  min-max, and a small chart with the min-max line, the p10-p90 bar and the median tick. The table scrolls
  with the arrows (a “V” or a “^” says there is more); at the bottom the page 1 summary stays fixed: the most
  frequent outcome, the Pk by weapon and the series code (the user's choice of 28/10/2026);
- **histograms:** `istogramma` per side of the chosen number (Up and Down). It has 10 bins, or one per integer with small
  counts, the median dashed and the p10-p90 band under the axis. Below, `barre_partite`: one bar per game,
  and the click opens the replay of its trace.

The percentiles are linearly interpolated between the sorted values; the deviation is the sample deviation. Missing
values (-1 in the file) are skipped.

### 2.7 The ready-made slides

`data/missioni/prove/vetrini.toml`, written by `strumenti/scene_interazioni` (trailer-1) together with the scenes. Each entry
has the mission, the title and the text that says what it shows (in Italian and in English), `pronto` (false: being
recalibrated, and the entry does not appear), the duration and the recommended settings, that is, the fields of `RegolazioniSandbox`; the
absent fields stay at their defaults. Currently the app (`leggi_vetrini`) reads `durata_min`, `meteo_realistico`,
`navigazione_realistica`, `anni_89`, `ferma_all_esito` and `ferma_eventi` from it; an entry without the mission file does not
appear.

Mission selection (`app/scelta_missione`) shows them on the Editor tab, after “New mission” and “From an
original”, with the green caption “GOD'S-EYE SLIDE”. V, G, Enter or a click open the settings already filled in, then the
slide. The list of slides,
with their texts, is in Volume 1, §12.8. Since 28/10/2026 all nine are ready: S1 has the solid track between 1 and 6
minutes, and in S6 the SSN waits on the mud of the slope at 70.1N 32.4E; within the two hours it finds the Typhoon on seeds 1 and 2,
not on 3.

### 2.7b The God's-eye slide

The design is in `docs/28_vetrino_dio.md`. The interventions are the catalog of `missioni/src/missione_interventi.cpp`
(`catalogo_interventi`):
- forces: `unita_nuova`, `togli`, `ordine`, `cambia_parte`, `situazione`, `roe`, `allerta`;
- failures: `macchine`, `sensore`, `tubi`, `timone`;
- environment: `meteo`, `ora`, `strato`, `ghiaccio_deriva`, `polynya`;
- communications: `disturbo_radio`, `ordine_falso`;
- deception: `incidente`, `false_flag`, `spia`, `contatto_falso`.

The panel is `app/pannello_interventi.cpp`. Every intervention ends up in the log and in the trace (record X, with the
phase: scheduled, applied, ended, failed), and the replay redraws it. The marks on the chart are in `grafica/simboli_carta`
(`disegna_intervento` per family, `disegna_doppia_freccia` for the false contact, from the true source to where it is believed to be, `disegna_portata_ridotta` for the
failed sensor); the panel sits in the `pannello_interventi` frame of `grafica/cornici`. The color of the interventions
is light magenta (index 13).

The false contact is an `UnitaAcustica` with a fidelity from 0 to 1 (chapter C5 §2.7 and §2.11): lines that are missing or
weakened, no blade rate below 0.7, the echo of a decoy.

**The experiments (D2).** The `.m688v` file (`app/esperimento.hpp`, in TOML) carries the sandbox code and the scheduled
interventions. The A/B series (`app/esperimento_ab.hpp`, `strumenti/serie_ab`) plays the pairs with and without interventions on the
same seeds. The comparison screen (`app/schermata_confronto`) opens the side-by-side replays (`app/replay_affiancati`). The
two charts move together, with I and O, the wheel and dragging. On the timeline the ticks are B's applied
interventions, at full height, in the family's color, and a yellow line marks the point of divergence.

The false flag (D4) gives the true attacker's torpedo the side of another: whoever is hit attributes the attack to the
believed side (`missione_forze.cpp`, `attribuisce_*` events).

**The spy and who receives it (D3).** While it lasts, every 60 s (**ESTIMATE**) the side receives the true picture of the other, as reports
with the true position and class. Ships and aircraft get it at once. Submarines, outside the original missions,
receive it from the channel: at the side's cycle, at antenna depth, with the loss and delay of jamming (chapter E6 §2.8).
The data point them in the right direction; it is not enough for a torpedo. In M3 the spy makes the Slava fire; in S5 the Victor does not come up and nothing
changes; M4 does not measure the hunt on the datum (chapter E6 §7). The figures are in chapter T12 §10.

**The side change (D4).** `cambia_parte` (FORCES, instantaneous, ships and submarines only) immediately changes the side bits
(`flag`), for the spectator and for the unit. The text `parte` is the new side, `annuncio` who knows it: `nuova_parte`
(default), `tutti` or `nessuno`. Those who do not know it believe it belongs to the previous side (`Missione::parte_nota`): this is used by the
hostiles, the believed side (chapter E6 §2.4) and the scripts' `f_bersaglio_nemico`. It becomes known from the announcement or if
the unit attacks: at a launch or a hit with a target, the victim knows it at once and its side after `formazione_s`
(event `cambio_saputo`). When a whole side, NATO or Pact, knows it, there is a `cambio_saputo_usa` or
`cambio_saputo_urss` reaction, only once per side: from it the replay derives the SEEN AS label (`app/parti_credute.hpp`). The trace
writes a unit's flag only once, so the replay reads the new side from record X. `Missione::parte_creduta(osservatore, unita)` gives that side to the spectator.
Limits: `quadro_parte` and the direct comparisons of the bits (radar, periscope, log) use the true side; the earlier detections
are not redone; a second change starts over from scratch; the captain's boat cannot be changed (the intervention fails).

**Interventions at t=0.** `situazione`, `allerta`, `meteo`, `ghiaccio_deriva`, `polynya`, `false_flag`, `incidente` and `cambia_parte` wait for their
system for at most 2 s (`ATTESA_MONDO_S`), then fail with the reason; with forces off they fail immediately.

**The communication marks** (`app/replay.cpp`, in the spectator's views, from the `reazione_ia` events with `noto`
false, only with interventions):
- `messaggio_perso` (`altra` −1 for the FLASH): MESSAGE LOST in gray under the unit, for one minute;
- `localizza`: for two minutes the dashed yellow “DF” line from the locator to the transmitter. With `unita` −1, the strategic
  network, no line, because its fix is off by 65-185 km (chapter C11 §2.9): NETWORK DF in yellow on the unit.

**The layer and the ice (D4; the model in C2 §2.8 and E11 §2.1).**
- `strato` (text `modifica`: `sposta`, `togli`, `rinforza`, `canale`; `quota_m` or `fattore`, `transizione_s`, duration; with a point and
  a radius, a zone, without them the whole theater). When the duration expires it reverts with the same transition. The profile
  depends on the theater and the month: in polar waters it fails with the reason (`strato_applicabile`);
- `ghiaccio_deriva` (`rotta`, `velocita_kn`, duration). At the end, the drift of the last one still active, otherwise that of the field;
- `polynya` (point and radius mandatory; text `azione`: `apri` or `chiudi`; `transizione_s`, duration). A boat on the surface or at
  periscope depth where it closes gets a warning, only once: for the spectator the `ghiaccio_nuovo` reaction in the
  log, for the captain's boat message 499. No damage: once the ice has formed, `sotto_banchisa` applies. An AI boat
  does not maneuver because of the warning.

The SLD for those who choose a depth (ASW, VDS) and the coverage for those who check whether there is ice (diesels, ASW, accounting) go through
`sld_in` and `copertura_ghiaccio`. The periscope view follows the true field (`app/vista_ghiaccio.hpp`); the player's chart
stays the climatology, and knows the polynya only from the canopy it measures; the spectator's chart draws it from the X records (`polynye_a`,
chapter 12), also in the replay from file, with the pack around it (`griglia_ghiaccio` in the metadata: E11 §2.1).

**The sound speed profile for the spectator.** Only in the slide: `metadati_conti` writes `mese_acustica` into the trace metadata, and
live main passes it to the first image. From the theater climatology and the X records, `profilo_spettatore` (`app/segni_ambiente.hpp`)
rebuilds the profile at the unit's point, with the same steps as `Missione::profilo_in`: the month's profile, then the layers whose zone
contains the point, in 4 steps, going and coming back. **Limit:** the profile is without the afternoon effect, which depends on the time,
the wind and the clouds at each instant and is not in the trace.

### 2.8 The originals

The 22 original missions do not have the editor's objectives, and their areas are not enough for the captain. For these there is a
plan per mission in `data/motore/sandbox_originali.toml`, generated by `tools/pipeline/sandbox_originali.py` (not to be
edited by hand). Each entry quotes the briefing sentence and the script handler, or the friendly unit, from which the
coordinates come. The plan never uses enemy positions, which change between variants. It uses only the briefing, the
script rectangles and the routes of friendly units, which are the same in all variants.

- **Fields:** the conduct; the weapons (`libere`, `roe`, `solo_difesa`, `classi`); depth and speed; the points, the area,
  the exit and the rectangle not to be left (`limite`); the planned route of the escorted convoy (PIM); trailing
  range and pulse; the wait; the tube load.
- **Conducts:** hunt (8 missions), escort (6), trailing (3), evasion (2), transit (2), land attack (`attacco_terra`) (1, the
  0A).
- **The loader** (`missioni/sandbox_originali.{hpp,cpp}`):
  - `piano_originale(cartella_dati, id)` reads the mission's plan, which `main.cpp` passes to the captain as
    `OpzioniComandante::piano`;
  - `applica_tubi_piano(sala, piano)` loads the tubes before the first step, over the by-class or the initial
    load.
- **The captain with the plan** (`comandante_ia.cpp`):
  - transit along the points, shaking off whoever is trailing: a sprint along the route, to the other side of the layer and not toward the
    coast, then drift;
  - escort on station ahead of the PIM;
  - trailing with TMA, without pulses, on the designated contact;
  - evasion by sprints and drifts;
  - the wait;
  - the rectangle respected even when fleeing a torpedo.
- **The 0A.** The four TASMs are in the torpedo tubes, the doctrine of the 688 boats without VLS (on the Flight II they are in the VLS tubes). As long as
  any remain, the captain does not flee: he launches the decoy and the missiles, from periscope depth with the periscope raised, and
  does not arm the same tube twice. Then he flees through navigable water toward the Copenhagen rectangle. He uses the TASM
  because the TLAM-C does not use the anti-ship Tomahawk handler (§7).
- **The fixes found here** also apply without a plan and in the S scenes:
  - depth and revolutions with the Enhanced dynamics;
  - periscope depth at 6.096 m, the mission's scale;
  - the antenna raised again if the Enhanced has lowered it;
  - the broadcast at most every 30 minutes;
  - the side of contacts not yet classified, taken from the color on the chart;
  - the true keel kept 5 m off the bottom and shoals avoided within 2 km;
  - long legs through navigable water (`nucleo/rotte`);
  - fleeing only from a weapon within 5 km whose position is known.

**Results** (`tools/taratura/risultati/originali_v3/`, 22 missions × 3 seeds, 2 hours). With the plan: 13 successes, 3
partial, 17 failures, 6 boats lost, 27 games without an outcome. Without the plan: 14 successes, 2 partial, 19 failures,
5 boats lost, 2 recalls, 24 without an outcome. The plan does not raise the victories, it changes the conduct.
- **Always won:** 8A, 8C, 9A.
- **Always lost:** 1A (three destroyers in 15 minutes), 2A (shaking off the Alfa in 20 minutes) and 9B.
- **No outcome in 2 hours:** 1B, 1C, 3B, 5B, 7A and 7C; 5C wins one time in three.
- **The 0A** launches the four TASMs in all variants, in the app on seed 1 between 221 and 251 s. The 220 km flight toward
  Copenhagen takes more than 2 hours.

## 3. Sources and confidence

It is a game model, not a model of reality: it has no external sources. The thresholds that decide the statistics are **GAME
ESTIMATES**, chosen to read the sampled trace well: 60 s to merge lines and for counter-detection after a
ping, 30 s for exposure gaps. The AI captain has its sources in chapter E6 §2.17.

## 4. Classic and Enhanced

Enhanced only: the sandbox enforces the Enhanced simulation rule and the Classic does not change.

## 5. How it shows in the game

Volume 1, chapter 12; the keys in Appendix A (settings, at sea in the sandbox, statistics, replay).

## 6. Calibration and tests

- **Tests** (in `engine/test/`):
  - `prove_sandbox_v2.cpp`: the side's level and alert, (`sandbox V2:`) “R1-R6 in TORPEX with the captain; without
    registra_statistiche nothing”, the picture of a side, TMA and tubes, the side's ROE also for gunfire, the
    captain wire-guiding his torpedoes and laying mines;
  - `prove_statistiche_sandbox.cpp`: a synthetic trace with known counts, a real game (S4), depth charges
    in the Pk, (`statistiche sandbox:`) “a real series of three seeds (S4 in sandbox, 600 s)”;
  - `prove_codice_partita.cpp`: (`codice sandbox:`) “round trip with the settings, distinct from the game code”;
  - `prove_replay_schermo.cpp`: the God's-eye view (trace from the frames, back and to live, log with the filters, V
    on the four views);
  - `prove_statistiche_schermo.cpp`: (`statistiche, schermo:`) “the sandbox in five pages, Tab, arrows and the replay from a
    row”;
  - `prove_serie_sandbox.cpp` (`serie.toml` read back identical, the screen in three pages, the ready-made slides),
    `prove_grafici_serie.cpp` (summary, numbers in Italian format, drawings inside the rectangles), `prove_comandante_ia.cpp`.
- **The originals:** `test/diag_originali.cpp`, the plan of each original in the mission's geometry; with
  `DIAG_ORIGINALE` a game with the plan and one without. Results and stories in `tools/taratura/risultati/originali_v3/`
  (LEGGIMI).
- **Regression:** `tools/regressione/sandbox_scene.sh`, the nine test scenes on three seeds without a window: 27
  games without errors as of 28/10/2026.
- **Classic:** 0/110 after every phase (`docs/19`, Status).

## 7. Known limits and planned work

- **The truth** in the God's-eye view does not draw zones and operating areas.
- **A side's picture** gives the sensor, not the sources.
- **The unit card** gives the state, not the damage per system.
- **The after-action replay** has only the truth and picture views, and speaks in the second person.
- **The TLAM-C.** The TLAM-C does not use the anti-ship Tomahawk handler: a mission that wants to count land attacks declares its own handler `armi.attacco_terra`; without it, the launch stays only in the log. No mission in the game declares it today: in 0A only the TASM counts.
- **Series** from the game have 10 fixed seeds (1-10) and cannot be interrupted; for other seeds there is the tool.
- **The local party** (M7, chapter E6): page 2 of the series shows only the first two sides, NATO and Pact.
  The “LOCAL” column is there on page 1 and in the summary.

## 8. References

- **Plan:** `docs/19_sandbox.md`; shared notes sandbox-v1-runtime-contratto.md, sandbox-v2-viste-contratto.md,
  sandbox-vista-vivo-contratto.md, sandbox-v3-serie-contratto.md, sandbox-v3-originali-contratto.md.
- **Code:**
  - app: `main.cpp`, `regolazioni_sandbox`, `codice_partita`, `replay`, `statistiche`, `debriefing`;
  - missions: `comandante_ia`, `sandbox_originali`, `missione_quadro.cpp`, `missione.hpp` (`RegolazioniParte`, `InterruttoriIa`);
  - core: `statistiche_sandbox`;
  - graphics: `simboli_carta`, `grafici_serie`;
  - tools: `serie_sandbox`, `scene_interazioni`; app: `schermata_serie`, `serie_dati`, `scelta_missione`;
  - data: `data/motore/sandbox_originali.toml`, from `tools/pipeline/sandbox_originali.py`.
- **Chapters:** E6 (the AI and the captain), F1 (log and lists R1-R6), F4 (statistics), F5 (replay), E9 (symbols).
