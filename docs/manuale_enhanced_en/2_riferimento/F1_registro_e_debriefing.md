# F1. Log and Debriefing

*Authors: runtime (event log), main session (messages, debriefing, outcome). Review of 29/10/2026. Status:
reviewed (editor: kit) for the main session's part; the log part (§2.1): reviewed (runtime, 27/10/2026),
editor: kit.*

## 1. What it is for

During the mission the crew talks: shipboard messages go into a queue, so none is lost, and they stay in a log that
can be reread from every station. Meanwhile the engine records the facts of the mission, one by one. At the end the
debriefing walks back through them as the flight simulators of the late '80s did (F-19, F-117A): the chart with the
track, one event at a time with its mini postcard, the truth that was not known aboard, the outcome. Then the patrol
report and the ceremonies close the mission into the career.

## 2. The model

### 2.1 The event log

*§2.1 reviewed by the runtime against the code (`registro_missione.hpp` and `.cpp`), 27/10/2026.*

The code is in `missioni/include/missioni/registro_missione.hpp` and `missioni/src/registro_missione.cpp`
(`RegistroMissione`, piece M1 of `docs/12`). The log is the basis of the event-by-event debriefing, of the career
(chapter F2) and of the statistics (chapter F4). It runs in the Classic and in the Enhanced.

**The log only observes.** It does not use the random generator and does not change the state of the mission: the
Classic stays identical, and the same seed with the same orders and the same step gives the same events with the same
ids. The replay up to an event (mini postcards, “Resume from here”) stops within `passi_per_evento(e, passo)` =
`tempo / passo` rounded, plus one.

**Who writes, and when.**
- `osserva(m, dt)`: at the end of every substep of the mission (1/9 s, `PASSO_S` in `missione.cpp`), after all the
  modules except the forces, which read the events just written straight away, and before departed units are removed.
  The AI's defense and reactions come first and read the events of the previous step. It reads the mission's public
  lists from the last position seen (hits, launches, sonar, ESM and ASW messages, gunnery events, collisions, photos,
  mines, AI facts) and the state of the units (contacts, sinkings, weapons expended). The comment at the top of the
  header speaks of a “2 s step”; the code observes at every substep.
- **source hooks**, called by the mission when the fact happens: `radio` (message received, orders changed, lost, task
  expired, missed session), `giudizio` (rules of engagement), `trasmissione` (with the direction-finding fix),
  `classifica` (the class given by the player), `ingresso` (protected area), `lancio_senza_arma` (TLAM-C),
  `mina_posata` and `mina_esplosa`;
- `danni`, from `Missione::raccogli_danni`, which the app calls after the damage models: the reports of the player's
  boat, the AI's emergency surfacings, the torpedo room lost;
- `carica`, at startup: the objectives from the mission's `obiettivi` key, otherwise from
  `data/missioni/obiettivi/<ID>.lua` (the 22 originals), and `categorie_esiti`, the category of every outcome code of
  the original (format in `docs/09` §5.2).

Alongside the log, for the technical statistics of the sandbox, the mission keeps six lists (R1-R6,
`missione_quadro.cpp`). They are switched on with `Missione::registra_statistiche(true)` before the first step; a
normal game does not record them:
- R1, `scoperte_contatti()`: new, solid and lost contact for every pair, at the exact step;
- R2, `scoperte_possibili()`: the first instant at which detection was physically possible, per observer, target and
  sensor;
- R3, `lanci()`: everyone's torpedoes and missiles, with the launcher's estimate (TMA, contact or the player's
  solution);
- R4, `evasioni()`: the start of every evasive maneuver by the AI's submarines, with the threat;
- R5, `emissioni()`: pings, radar (from switch-on to switch-off) and radio;
- R6, `punti_nave_ia()`.

Every event is born in `aggiungi`: progressive id, instant (never beyond the mission time: an impact or a damage
report may carry its own), the poses of the units involved, and from the main unit its position, depth, class,
category, side relative to the player, ROE category and range from the player. Events are kept in time order, then in
insertion order. Then `componi` computes interest, the Italian and English texts and the framing. In the sandbox
(`Missione::sandbox()` true) the texts spoken by the boat switch to the third person with the name of its class
(`RegistroMissione::in_terza_persona`): for example “Spruance has detected Los Angeles”. The log keeps a snapshot of
every unit (`PosaEvento`), so the debriefing can draw even the units that have already left the game.

**The fields** (`EventoMissione`):

| Field | What |
|---|---|
| `id`, `tipo`, `tempo` | the fact, stable in the replay; the type (`nome_evento` gives the key for files and tests); the mission seconds |
| `pos`, `quota` | where it happens: the main unit, the point of the explosion, the player |
| `giocatore`, `unita`, `altra`, `arma` | the ids involved: the main unit (the contact, the victim, the launcher, whoever sights us), the other one (the target, the launcher), the weapon |
| `classe`, `categoria`, `classe_arma`, `lato` | of the main unit and of the weapon; the side relative to the player (hostile, neutral, friendly) |
| `categoria_roe`, `giudizio` | for the player's launches with the radio room |
| `distanza_m` | from the player to the main unit |
| `classe_creduta`, `livello`, `giusta`, `tempo_scoperta` | the classifications: the class given, 1 category or 2 class, right or not, the first detection |
| `codice`, `valore` | depending on the type: the linked message, the radio broadcast, the outcome code; the severity, the range, the caliber, the energy |
| `testo_it`, `testo_en` | the short description, already composed |
| `interesse` | from 0 to 100, for the highlights |
| `noto` | the player knew it at the time (the debriefing's “truth”) |
| `pose`, `inquadratura` | the units involved at that instant; the suggestion for the mini postcard |

**The types.** There are 85 (`TipoEvento`, from `inizio` to `posti_di_combattimento`; `numero` closes the list). New types
always go at the end, because the ids are keys of the replay and of the files. The log writes them as follows (base
interest, and the additions):

| Family | Types, and where from | Interest |
|---|---|---|
| Mission | `inizio`; `fine` with the outcome code (≥ 100 in the original) | 10; 100 |
| Player's contacts | `scoperta` (first contact with a unit); `classificazione` (contact duration over 800: category, over 1,400: class; or the class given by the player; or the sonar operator, code 411); `scambio_tracce` | detection 55 submarine, 30 other, +15 the first, +10 within 5 nm; classification 45 or 25, +5 the class, +20 if wrong; 30 |
| Weapons | `lancio_giocatore`, `lancio_nemico`, `colpo`, `affondamento`, `siluro_evitato` (hostile weapon aimed at us that ended without hitting us), `esca_sedotta`, `fuoco_amico`, `colpo_esercitazione`, `fine_missile` (a missile that ends without impact: `codice` 0 exhausted, 1 in-flight failure; `valore` = seconds of flight; never known) | launch 60 the first, 50; enemy 70 at us, 40; hit 85 on us, 75 ours, 45, 20 if missed; sinking 90 submarine or major ship, 70, +10 ours; evaded 80, +10 if it had acquired us; decoy 70; friendly fire 90; exercise 70 or 40; end of missile 40 |
| Damage | `danno_subito` (reports from the boat, with the severity), `danno_domato`, `scram`, `camera_di_lancio_persa`, `incaglio`, `emersione_emergenza` (of the AI) | damage 20 below severity 0.35, then 40 + 50 · severity; 45; 70; 75; 50; 85 |
| Radio and orders | `messaggio_ricevuto`, `messaggio_perso`, `compito_scaduto`, `sessione_mancata`, `ordine_ricevuto`, `trasmissione`, `fix_radiogoniometria`, `infrazione_roe`, `ingresso_zona` | received 50 with orders changed, 35 FLASH, 15; lost 45 if it carried orders, ROE or areas, 10; 40; 30; 55; 20; fix 55, +10 located; violation 75, +15 deliberate; 50 |
| Exposure | `avvistato` (a hostile unit has our position: the first time, or after 10 minutes), `esm_rischio_alto` (336, 337), `ping_attivo`, `ping_subito` (312, or the active buoy), `transitorio_proprio` (313), `boa_vicina` (within 2 nm), `foto_periscopio`, `esposizione_lunga` (head up for over 30 s) | 60, +15 the first; 45, +10 from an aircraft; 20; 35, +10 the first; 25; 50; photo 40, +20 a submarine, +10 a unit; 35, +15 over 60 s |
| Airborne ASW | `aereo_in_sorvolo`, `ping_sonar_immersione`, `marcatore_avvistato`, `attacco_simulato`, from warnings 382-385 | 45, +10 the first; 50, +10 the first; 60; 70 |
| Gunnery | `artiglieria_salva` (each ship's first salvo at us; code 1 warning shot), `artiglieria_colpo` (direct or splinters), `artiglieria_vicino` (the first round within 50 m), `acque_territoriali` (entry and exit) | 65, 50 warning, +10 the first; 80, +10 from 100 mm; 70; 70 entry, 40 exit |
| Collisions | `collisione`, `quasi_collisione`, `cavo_impigliato`, `cavo_toccato` | 85, +10 over 10 MJ; 55, +20 under 100 m, +10 if we did not know about it; 90; 60 |
| Mines | `mina_posata`, `mina_esplosa`, `mina_scoperta` (BQS-15) | 50 the first, 40, 35 inert; 75, +10 under a submarine; 65 the first, 45 |
| AI units | `emersione_forzata`, `avaria_ia`, `rimorchio` | 70; 60 if known, 40; 55, 40 at the end, +10 known |
| The spectator (phase 5 of `docs/18`) | `lancio_ia`, `scoperta_ia`, `ingaggio_ia`, `evasione_ia`, `artiglieria_ia`, `collisione_ia`, `classificazione_ia` | 45, +15 known; 20; 35; 30; 40, +15 known; 50, +15 known; 20 right, 30 wrong |
| The forces (phase 3) | `allerta_forza`, `messaggio_ia`, `provocazione`, `fuoco_amico_ia` | whole force 25 + 10 · level, formation 15 + 5 · level; 15; 75; 80 |
| AI defense and weapons (phase 4) | `esca_ia`, `ritirata_ia`, `tma_ia`, `reazione_ia`, `incsea` | 35, +15 known; 40 if hit, 25, +10 known; 35 the solution, 15; 20 + 10 · code, +10 known; 45, +10 known |
| Uncertain navigation | `punto_nave` (the player's) | 45 if the estimate moves more than 1 nm, 25; 15 failed |
| Sandbox (`docs/19`) | `comandante_ia` | 40 in attack or defense, 15 |
| Missiles and land attack | `esito_tlam` (a TLAM at its time of arrival: the truth, which the player learns only from the BDA on the radio) | 70 arrived, 55 not |
| Periscope and bottom (docs/26) | `misura_telemetro` (a rangefinder reading, with the true range); `osservazione_aob` (an AOB, with the error); `ping_ecoscandaglio` | 25; 15; 5 |
| Intercept receiver, mines and radio | `allarme_siluro` (`codice` 1 torpedo in the water, 2 in acquisition); `attraversamento_mine` (a hostile field crossed with the mine-hunting sonar on, unharmed); `verifica_radio` (`giusta` = authentic) | 70 + 10 · code; 60; 10 authentic, 55 not authentic |
| Lights and outboard | `luci` (a unit's lights change: `valore` = the state); `punto_nave_ia` (of an AI submarine, never known); `sonar_traino` (a ship streams or recovers its VDS or array, never known) | 20; 10; 10 |
| The player's boat | `posti_di_combattimento` (level 1 at battle stations, 0 at the normal condition; `classe_arma` = the cause) | 65 at battle stations, 20 on stand-down |
| God's-eye slide (docs/28) | `intervento` (`codice` = id of the intervention, `classe_arma` = the type, level 1 applied, 2 finished, 3 failed; known false: the spectator sees it, the sides do not) | 70 applied, 40 |

The “major ships” of the sinking are Kirov, Kiev, Slava, Kara, Nimitz and Ticonderoga. The meaning of `codice`,
`valore` and `livello` for each type is written next to the type in the header.

**The AI types and their fields** (phases 3-5 of `docs/18`, uncertain navigation, sandbox; comments of `TipoEvento`).
They come from the mission's public lists (chapter E6 §2.16); `pos` is that of the main unit, except where stated.

**All the types,** generated from the code (the complete list; the table above groups them by family with their
interest):

<!-- generato: eventi_registro -->
*85 types, from the `TipoEvento` enum in `missioni/registro_missione.hpp`, with the code comment.*

| Type | What |
|---|---|
| `inizio` | — |
| `fine` | end: the mission outcome (`codice` >= 100 in the original) |
| `scoperta` | the player has a new contact (the first time for each unit) |
| `classificazione` | contact duration over 800 (category) and over 1,400 (class), or the player |
| `lancio_giocatore` | torpedo, missile, decoy, buoy; model missile: `livello` = box size + 1 (1 small, 2 medium, 3 large), `codice` = mode (0 RBL, 1 BOL) |
| `lancio_nemico` | weapon of a unit hostile to the player (at anyone) |
| `colpo` | a hit (Missione::colpi), including on the player |
| `affondamento` | unit destroyed (classic rules, damage physics, bottom impact) |
| `emersione_emergenza` | E1 of an AI submarine |
| `siluro_evitato` | hostile weapon aimed at the player that ended without hitting it |
| `esca_sedotta` | a model torpedo has taken a decoy |
| `danno_subito` | DanniSottomarini reports on the player |
| `danno_domato` | fire out or leak plugged |
| `scram` | the player's reactor shut down |
| `camera_di_lancio_persa` | the tube compartment flooded or blown up: the weapons aboard are lost |
| `messaggio_ricevuto` | — |
| `messaggio_perso` | — |
| `compito_scaduto` | — |
| `sessione_mancata` | — |
| `ordine_ricevuto` | radio message that carries an objective (`da_radio` in the objectives file) |
| `trasmissione` | the player (or one of its buoys) has transmitted |
| `infrazione_roe` | launch against the rules of engagement or in a protected area |
| `ingresso_zona` | known protected area |
| `fix_radiogoniometria` | the enemy has located (or detected) us after a transmission |
| `avvistato` | a hostile unit has the player's position (the first time or after 10 minutes) |
| `esm_rischio_alto` | 336 and 337 |
| `ping_attivo` | the player's ping |
| `ping_subito` | enemy ping reaching the player (312) |
| `transitorio_proprio` | the player's cavitation (313) |
| `boa_vicina` | hostile buoy within 2 nm of the player |
| `incaglio` | the player's bottom impact |
| `fuoco_amico` | the player has hit a friendly or a neutral |
| `mina_posata` | M2b: a mine that has reached the bottom (`livello` 1: inert, unsuitable bottom) |
| `mina_esplosa` | M2b: a mine has exploded under a target or has launched its torpedo |
| `aereo_in_sorvolo` | an aircraft has passed through the Snell's window above the player |
| `ping_sonar_immersione` | the player hears the ping of a dipping sonar |
| `marcatore_avvistato` | a smoke float or an air-dropped marker in periscope view |
| `attacco_simulato` | SUS in peacetime: simulated attack on the player |
| `foto_periscopio` | Type 18 photo: `valore` = true bearing, `livello` = magnification index |
| `esposizione_lunga` | head up for over 30 s in one look: `valore` = seconds |
| `scambio_tracce` | two tracks swapped at a crossing (truth): `unita` = now, `altra` = before |
| `artiglieria_salva` | a ship opens fire on the player (`codice` 1: warning shot) |
| `artiglieria_colpo` | direct hit or splinters on the player, one per shell: `classe_arma` = gun, `valore` = caliber in mm, `codice` = round |
| `artiglieria_vicino` | the first round falling within 50 m of the player: `valore` = range |
| `collisione` | the player's collision: `valore` = normal energy (MJ), `livello` 1 if glancing |
| `quasi_collisione` | close pass: `valore` = distance between the hulls, `codice` 1 if we knew about it |
| `emersione_forzata` | M6: an AI diesel boat surfaces with a flat battery (`unita`) |
| `cavo_impigliato` | S10: a ship's towed array cable in the player's propeller (`unita` = the ship) |
| `cavo_toccato` | S10: the player's hull touches the cable (`unita` = the ship) |
| `mina_scoperta` | S06: the BQS-15 sees a mine (`pos` estimated, `valore` = range, `livello` 1 moored) |
| `avaria_ia` | M6: an AI unit loses propulsion (`unita`) |
| `rimorchio` | M6: `unita` = the towed unit, `altra` = the tug; `livello` 1 at the end |
| `acque_territoriali` | the player in another country's waters (`codice` = index), `livello` 1 on leaving |
| `colpo_esercitazione` | an exercise weapon hits: `unita` = the victim, `altra` = the launcher |
| `lancio_ia` | a launch by an AI unit: `unita` = launcher, `altra` = target, `arma` |
| `scoperta_ia` | an AI's first visible contact on a hostile unit: `unita` = the one who detects |
| `ingaggio_ia` | an AI engages a hostile unit (ENGAGE): `unita` = the attacker, `altra` = target |
| `evasione_ia` | a new evasive maneuver by an AI submarine (`valore` = how many so far) |
| `artiglieria_ia` | a ship opens fire on a unit that is not the player: `altra` = target |
| `collisione_ia` | collision between two AI units: `valore` = normal energy (MJ) |
| `classificazione_ia` | an AI's sonar operator classifies: `unita` = the listener, `altra` = the true source, `classe_creduta`, `giusta`; `livello` = confidence (1 POSSUB, 2 PROBSUB, 3 CERTSUB) |
| `allerta_forza` | the alert changes: `codice` = side (8 usa, 16 urss, 0 neutrals), `valore` = before, `livello` = new, `classe_arma` = cause; `unita` = the one that went through it (its formation), -1 the whole force |
| `messaggio_ia` | a contact report between AI units (phase 3 B): `unita` = the reporter, `altra` = on whom; `codice` = channel (0 formation, 1 air-ship, 2 theater, 3 submarine broadcast, 4 to the player), `valore` = delay in s, `giusta` = arrived |
| `provocazione` | in a crisis, a hostile act takes two sides to war: `unita` = the one who did it, `altra` = on whom; `codice` = provoked side, `livello` = provoking side; `classe_arma` = `lancio`, `colpo`, `salva` |
| `fuoco_amico_ia` | an AI attacks a unit of its own side (phase 3 C): `unita` = who, `altra` = on whom, `classe_arma` = `lancio`, `colpo`, `salva` |
| `esca_ia` | an AI submarine launches a decoy: `unita` = the boat, `arma` = the decoy, `classe_arma` = `adc_mk2` or `mg74`; `noto` if the crew has a contact on the boat |
| `ritirata_ia` | an AI turns away: `unita` = who, `altra` = from whom (the launcher, the torpedo, the other unit, whoever pinged); `classe_arma` = `colpito`, `siluro`, `collisione`, `ping` |
| `tma_ia` | an AI submarine's TMA legs: `unita` = who, `altra` = the target, `livello` = legs run; `codice` 0 new leg, 1 solution, 2 gave up |
| `reazione_ia` | a reaction by situation (phase 4 C): `unita` = the one reacting, `altra` = the cause (the attacked, the sunk, the contact); `classe_arma` = reaction (`datum`, `tiene_sotto`, `allontana`, `ascolta`, `copre`, `cue`, `pedina`); `classe_creduta` = role (`asw`, `nave`, `sottomarino`, `aereo`); `codice` 0 detected, 1 attacked, 2 sunk, 3 the trailing of the player done by the script |
| `incsea` | peace (phase 4 D): two ships of different sides inside 1,000 yd: `unita`, `altra`; `valore` = m |
| `punto_nave` | uncertain navigation: `classe_arma` = type of fix; `giusta` = done; `valore` = shift of the estimate (m); `distanza_m` = sigma after (m); `codice` = MotivoPuntoNave if not done |
| `comandante_ia` | sandbox: the boat's AI captain changes phase: `classe_arma` = phase (`transito`, `pattuglia`, `tma`, `attacco`, `difesa`, `punto_nave`, `ritirata`), `classe_creduta` = reason, `altra` = the contact it is working on |
| `esito_tlam` | a TLAM at its time of arrival, the truth (docs/21 §11.8): `classe_arma` = mission, `classe_creduta` = target, `giusta` = arrived, `valore` = s of flight, `pos` = landfall or impact; `codice` 1 if the arrival is within the window (tot +- finestra_s); the player learns it only from the BDA on the radio, later |
| `fine_missile` | an antiship missile that ends without impact (docs/21 §11.9): `unita` = the launcher, `arma` = the missile, `classe_arma` = the class; `codice` 0 exhausted (fuel or search over), 1 in-flight failure; `valore` = s of flight, `pos` = where; `noto` false (no link with the missile in 1989: it simply does not arrive). `codice` 2: stopped by the ship's defenses (T13 of the kit): `altra` = the ship, `pos` and `quota` (m above the sea) of the air burst, `valore` = kg of explosive (0 inert) |
| `misura_telemetro` | a reading of the player's rangefinder (docs/25 §3.3): `unita` = the contact, `valore` = the range read, `distanza_m` = the true one, `misura_m` = the masthead height used |
| `osservazione_aob` | a periscope AOB: `unita` = the contact, `valore` = error in degrees from the true course |
| `ping_ecoscandaglio` | a fathometer ping (bottom display) |
| `allarme_siluro` | the intercept receiver's alarm going up: `codice` 1 torpedo in the water, 2 in acquisition |
| `attraversamento_mine` | a hostile minefield crossed with the BQS-15 on, unharmed |
| `verifica_radio` | the authentication group checked: `giusta` = authentic (false: recognized as not authentic) |
| `luci` | a unit's navigation lights change (docs/27): `valore` = the state (luci::Stato) |
| `punto_nave_ia` | a fix by an AI submarine (uncertain navigation): `unita` = who, `valore` = the shift of the estimate (m), `distanza_m` = the sigma after, `classe_arma` = the type; `noto` false |
| `sonar_traino` | an AI ship streams or retrieves its VDS or towed array (docs/ricerca/33): `unita` = the ship, `livello` 1 streamed (at depth) or 0 retrieved, `valore` = the depth (m; < 0 not yet), `classe_arma` = the system; `noto` false (the player does not see it) |
| `intervento` | the God's-eye slide (docs/28): `unita` = the one touched, `codice` = id of the intervention, `classe_arma` = the type, `livello` 1 applied, 2 finished, 3 failed; `noto` false (the spectator sees it, the sides do not) |
| `posti_di_combattimento` | the player's boat goes to battle stations (`livello` 1) or returns to the normal condition (0); `classe_arma` = the cause (`siluro`, `lancio`, `contatto`, `normale`) |
<!-- fine: eventi_registro -->

| Type | `unita` | `altra` | The other fields |
|---|---|---|---|
| `lancio_ia` | the launcher | the target | `arma`; `classe_arma` = class of the weapon |
| `scoperta_ia` | the detector | the detected | the first usable contact (solid track or position) on a hostile unit, checked once a second |
| `ingaggio_ia` | the attacker | the target | the engagement (ENGAGE) |
| `evasione_ia` | the submarine | — | `valore` = evasive maneuvers so far |
| `artiglieria_ia` | the ship firing | the target | the first salvo at a unit that is not the player, per pair; `valore` = caliber (mm) |
| `collisione_ia` | one of the two | the other | `valore` = normal energy (MJ); `pos` = the point of impact |
| `classificazione_ia` | the listener | the true source | `classe_creduta`; `giusta`; `livello` = confidence: 1 POSSUB, 2 PROBSUB, 3 CERTSUB |
| `allerta_forza` | whoever went through it (its formation); −1 the whole force | — | `codice` = side (8 US, 16 USSR, 0 neutrals); `valore` = previous level; `livello` = new one; `classe_arma` = cause (the event, “situazione” (situation), “discesa” (descent)) |
| `messaggio_ia` | the reporter | the unit reported on | `codice` = channel: 0 formation, 1 air-ship, 2 theater, 3 submarine broadcast, 4 to the player; `valore` = delay (s); `giusta` = arrived; the time is the departure |
| `provocazione` | whoever did it | the unit it was done to | `codice` = side provoked; `livello` = side provoking; `classe_arma` = launch (`lancio`), hit (`colpo`), salvo (`salva`) |
| `fuoco_amico_ia` | who | at whom | `classe_arma` = launch (`lancio`), hit (`colpo`), salvo (`salva`) |
| `esca_ia` | the submarine | — | `arma` = the decoy; `classe_arma` = adc_mk2 or mg74 |
| `ritirata_ia` | the unit moving away | from whom: the launcher, the torpedo, the other unit, whoever pinged | `classe_arma` = hit (`colpito`), torpedo (`siluro`), collision (`collisione`), ping |
| `tma_ia` | the submarine | the target | `livello` = legs done; `codice` 0 new leg, 1 solution, 2 gives up |
| `reazione_ia` | the unit reacting | the cause: the unit attacked, the unit sunk, the contact | `classe_arma` = reaction (datum, hold down `tiene_sotto`, open `allontana`, listen `ascolta`, cover `copre`, cue, trail `pedina`); `classe_creduta` = role (asw, ship `nave`, submarine `sottomarino`, aircraft `aereo`); `codice` 0 detected, 1 attacked, 2 sunk, 3 trailing of the player done by the script |
| `incsea` | a ship, or the aircraft | the other ship | two ships of different sides, not at war, inside 1,000 yd; or an aircraft of the airborne ASW below 500 feet within 1 nm of a ship of the other side (“overflies … against the INCSEA agreement”); `valore` = range (m) |
| `punto_nave` | the player | — | `classe_arma` = type of fix; `giusta` = done; `valore` = shift of the estimate (m); `distanza_m` = sigma after (m); `codice` = `MotivoPuntoNave` if not done |
| `comandante_ia` | the player (the commander's boat) | the contact being worked | `classe_arma` = phase (transit `transito`, patrol `pattuglia`, tma, attack `attacco`, defense `difesa`, fix `punto_nave`, withdrawal `ritirata`); `classe_creduta` = reason |

A rise in the formation's alert level is written; its fall is not. The fixes of the AI's submarines are not
written.

**Interest** is a pure function (`interesse(e, primo)`), so the career and the statistics can recompute it. `primo`
means the first event of its type in the mission. The result lies between 0 and 100. The values are an ESTIMATE to be
calibrated (design notes of the M1 log, §3).

**Known.** An event is known if the player knew it at the time. The rules:
- known by construction: the player's own (launches, photos, pings, damage, transmissions, radio, mines laid by the
  player, territorial waters, mines seen by the BQS-15, fixes, phases of the AI commander);
- known if the player has a visible contact on the actor: enemy and AI launches, salvos between AI units, breakdowns,
  tows, forced surfacings, decoys, AI withdrawals and reactions, collisions between AI units (on one of the two). A
  launch also becomes known later, when the player hears the weapon;
- `colpo` is known if the player is the victim or the launcher; `affondamento` also if the player had a contact on the
  ship. Gunfire hits between AI units are `colpo` too (since 27/10), so they count in the Pk of the statistics: the
  misses with value 0, which the text calls “missed” (interest 20);
- never known: `fine_missile` (for whoever launches the missile, it simply does not arrive), `avvistato`,
  `fix_radiogoniometria`, `scambio_tracce`, `scoperta_ia`, `ingaggio_ia`, `evasione_ia`, `classificazione_ia`,
  `allerta_forza`, `tma_ia`. They are the enemy's decisions or the engine's truth;
- `messaggio_ia` is known only on the channel addressed to the player, `quasi_collisione` only if we knew about it,
  `incsea` and `provocazione` if the player is involved, `fuoco_amico_ia` if the victim is the player.

**The framing** (`Inquadratura`) suggests the mini postcard: the subject (the main unit, or the player), a second unit
to keep in frame, the camera distance, the elevation (negative under water) and the azimuth relative to the subject's
bow. The starting point is from the starboard beam, 5° above the horizon, at three times the typical length of the
category (ship 130 m, submarine 100 m, aircraft 35 m, other 6 m); each type corrects it (the launch from abaft the
launcher, the photo from the periscope eyepiece with the bearing of the shot). What cannot be seen has an icon:
`radio`, `esm`, `radiogoniometro`, `danni`, `zona`, `sonar`, `mina`, `marcatore`, `sus`, `periscopio`.

**The highlights** (`momenti_salienti(n = 12, spazio_s = 60)`):
1. `inizio` events are excluded;
2. the mandatory ones go first: end, hits, sinkings, damage with severity at least 0.6, submarine detections,
   periscope photos; then interest, then id;
3. at most `n` events are taken, discarding a non-mandatory one within 60 s of one already chosen;
4. they are rendered in time order.

**The objectives** (`Obiettivo`). Types: `affondare`, `proteggere`, `raggiungere`, `scoprire`, `non_essere_scoperto`,
`sopravvivere`, `variabile`, `esito`, `roe`, `minare`, `contatto`, `foto`, `zona_inviolata`, `colpire`. A definition
can give the units (by id or by class, with a `minimo`), a circle, a deadline `entro_s`, the script variable and value,
the outcome codes, the minutes of contact or of tolerance, the range, the side, the mission variants, `primario` and
`peso`, and `da_radio` (the objective counts only after its order has arrived by radio). The state is in progress,
achieved, partial or failed. Some rules:
- `scoprire` (detect) counts the units classified (contact duration over 800);
- `non_essere_scoperto` (remain undetected) fails at the first `avvistato` or `fix_radiogoniometria`;
- `proteggere` (protect) fails with the unit sunk, or hit by the player if `colpire = false`;
- `zona_inviolata` (inviolate area) fails when a unit of the side stays in the circle beyond the minutes of tolerance;
- `colpire` (hit) also counts the hits of exercise weapons;
- `minare` (mine) counts the player's mines that reached the bottom and are not inert, inside the circle if there is
  one.
Without declared objectives the generic form applies, “Bring the boat home” (`sopravvivere`). With the radio room the
secondary objective “Follow the rules of engagement and the protected areas” is added.

**The detailed outcome** (`esito(m)`, `EsitoDettagliato`):
- **completeness** (`completezza`): the active objectives (all except survive, protect, remain undetected and ROE)
  with their weight, doubled for the primaries; each is worth 1 if achieved, done/required if partial, 0 otherwise.
  The constraints (`vincoli`: protect, remain undetected, ROE) add nothing if respected, but take away up to half if
  violated (`violati`):

  ```
  completezza = Σ(w · q) / Σw · (1 − 0.5 · (1 − vincoli))      vincoli = 1 − violati / peso dei vincoli
  ```

  With no active objectives, completeness is the share of constraints respected, once the mission is over;
- **success** (`riuscita`): the weighted mean of the active primaries only;
- **category**: the one in `categorie_esiti` for the original's outcome code; otherwise boat lost, in progress,
  success (all primaries achieved), partial success (at least one primary with something done) or failure. A neutral
  or a friendly sunk by the player changes it to friendly fire, except with the boat lost;
- **the tallies**: launches and hits per weapon, targets hit and sunk per side, torpedoes evaded, hits taken (weapons
  on target and shots on target, direct or splinters: a burst counts as one, chapter E4; warning shots do not count),
  right and wrong classifications with the mean lead time (the sonar operator's counted separately), exposure (pings
  received, fixes, sightings, ESM risks, transients, nearby buoys, overflights, photos, long exposures, seconds with
  the periscope and with a mast up or on the surface), radio and orders, mines, violations and areas, maximum damage,
  grounding, nuclear damage, boat lost and crew saved, the minimum range from a hostile weapon, the seconds with an
  antisubmarine unit in contact, the crush margin (1 − depth / crush depth; without the damage model, crush = 1.5
  times the maximum depth, ESTIMATE). Wounded and dead are 0 and are marked as an estimate until the crew has a model.

### 2.2 Shipboard messages

`app/partita.cpp`, `Partita::storico_messaggi`. The message log collects, in time order, the messages addressed to
the player's boat:
- from the mission and the scripts, the sonar, the radio, the ESM, the stations, the crew;
- the damage messages of the ships and of the boat;
- the composed warnings, with the bearing in place of `{RIL}`: airborne ASW (380-389), sonar operator (410-413),
  gunnery (420-429), collisions (431-437), AI units (460-463, §2.4).

The texts are in `data/motore/testi/messaggi_bordo.tsv`; from 1000 up they are the mission's own.

### 2.3 The queue and the log (Enhanced)

`app/coda_messaggi.cpp`, `CodaMessaggi`. The bar at the bottom loses no messages:

```
durata = clamp(2 + 0.05 · n, 2.5, 7)        [real s]     n = length of the text
critico = the text contains “!”
```

- Every new message enters the queue; a message identical to the previous one is discarded.
- **Critical** messages (`critico`) go to the front, behind the other critical ones already queued. They interrupt a
  normal message that has been in the bar for at least 1 s.
- The queue holds at most **6** messages: beyond that, the oldest normal ones are dropped (they stay in the log).
- When the queue is empty, the last message stays in the bar, as in the original. The text runs over two lines.
- The times (`durata`, duration) are real, not mission time: at high compression many messages pass only through the
  log.

**Compression stops by itself** (back to 1×) at every log event of type detection, enemy launch, hit, sighting, damage
received, ping received, aircraft overflight, gunnery salvo, and at every critical message that enters the bar
(`app/main.cpp`).

**The message log** (Ctrl+L, from every station; `app/interfaccia.cpp`, `disegna_registro`): a window over the view
with the mission time (`HH:MM:SS`) and the text; critical messages in yellow, the others in green. It shows the last
29 lines. Ctrl+L or Esc closes it.

### 2.4 The spectator's warnings

`app/partita.cpp`, `Partita::interazioni_ia` (phase 5 of `docs/18_interazioni_ia.md`). Of the facts between AI units
the crew reports only those it can know: the log event must be **known**, that is, the player has a visible contact on
the actor.

| Log event | Condition | Message |
|---|---|---|
| `lancio_ia` | the weapon is not aimed at us (those aimed at us have their own warnings) | 460 “Sonar: a weapon in the water bearing {RIL}, not aimed at us.” |
| `artiglieria_ia` | boat submerged, masts down | 461 “Sonar: gunfire, bearing {RIL}.” |
| `artiglieria_ia` | periscope or mast up, or on the surface (depth ≤ 2 m) | 462 “Lookout: gun flashes, bearing {RIL}.” |
| `collisione_ia` | — | 463 “Sonar: collision noise between two hulls, bearing {RIL}.” |

- The same code at most once every 30 s of mission time.
- The bearing is from the boat to the point of the event.
- The rest (AI detections, engagements, evasions) is seen only in the debriefing and in the replay, with the truth.

### 2.5 The debriefing

`app/debriefing.cpp`, `SchermataDebriefing`. It opens at the end of the mission, in the Enhanced when started from the
menu or with the briefing.

**The page** (640 × 480) uses the document graphics of group 3 (chapter E9 §2.9.4): the console with the classified
header, the sheet on the right, the common footer.
- **header**: the “SECRET” stamp (“SEKRETNO” for the Alfa) on the left; in the center the “DEBRIEFING - ” nameplate
  (“PATROL REPORT - ”) with the mission title; on the right the time of the event: the DTG if there is a radio room,
  otherwise `T+HH:MM:SS`;
- **chart** on the left, set into the glass of the panel, in the chosen chart style: the boat's track (one point every
  20 s of mission time) up to the current event, the events already seen as numbered markers, the current one in
  yellow, with its frame, outside the groups and above everything. Labels that would touch at the current scale merge
  into one (`app/etichette_carta.hpp`): “12-18” if the numbers are consecutive, “12+6” if not, that is number 12 and 6
  others, with the frame of the side of the group's most interesting event; zooming in, they separate again. Those
  outside the frame are not grouped. The initial scale is the largest that contains the track and the events. The
  chart moves to the event only when one outside the frame is chosen, with a margin of 24 pixels; on the same event it
  stays where the viewer put it. At the bottom left the note “I O OR WHEEL ZOOM, DRAG PANS”;
- **sheet** on the right, the event typewritten (13-pixel lines): “EVENT i OF n” with the `T+` time in pen; the type in
  the side's color; the mini postcard pasted in, as wide as the sheet and 80 pixels high (below); the text, at most
  four lines; the range in miles as a dotted-leader entry; the interest as a bar of pen tick marks;
- **list** below, on the same sheet: “HIGHLIGHTS” or “ALL EVENTS”, with the current event in the middle and in reverse
  video (black background, number and time in yellow, type in white);
- **help line** above the footer: “ARROWS EVENT  TAB ALL/HIGHLIGHTS  V TRUTH/PICTURE  I O ZOOM  S STATISTICS
  ENTER NEXT”; Tab and V write the name of the view they switch to;
- **footer**: four keys, always in the same places, which also work with a click.

**The footer and the keys:**

| Button | Key | Effect |
|---|---|---|
| ESC CLOSE | Esc | closes the debriefing |
| R RESUME FROM HERE | R | “Resume from here” from the current event (chapter F5); disabled in the outcome and in the ACINT report |
| P REPLAY | P | the full replay (chapter F5) |
| E OUTCOME | E | the outcome page |
| (help line) | arrows, Enter | previous or next event; from the outcome, Enter goes to the ACINT report or closes |
| (help line) | Tab | all events or the highlights only |
| (help line) | V | the truth or the player's picture (below) |
| (help line) | S | the mission statistics (chapter F4) |
| (help line) | I, O | the chart zoom |
| (on the chart) | wheel | zoom around the point under the pointer (`app/trascina_carta.hpp`); outside the chart it does nothing |
| (on the chart) | drag | pans the chart |

A click on a line of the list goes to that event.

**Truth and player's picture (V).**
- Without V: only the events known at the time; on the chart only the boat's track.
- With V: also the events not known, with the text preceded by “(NOT KNOWN AT THE TIME)”; the true tracks of all
  the units (hostile in red, friendly in cyan, neutral in green, weapons in dashed white) and their position at that
  instant; the sonobuoys laid (white cross if still active, gray if expired).
- When the view changes, the list is rebuilt keeping the event nearest in time.

**The mini postcards** (`app/partita.cpp`, `Partita::avanza`; `app/figurina_evento.hpp`; `grafica/cartolina`). Every
event has its vignette, never an empty frame (the user's decision of 07/11/2026). It is chosen by `figurina_evento`:
the icon for what cannot be seen; the scene if there is a subject to frame; otherwise the fallback icon, chosen by
type.
- during the mission the game photographs the world and the effects at the instant of every visible event; for hits,
  sinkings and launches 4 s later, when the water column or the missile is up;
- the AI's routine events have no photograph (`classificazione_ia`, `comandante_ia`, `reazione_ia`, `tma_ia`,
  `scoperta_ia`, `ingaggio_ia`, `ritirata_ia`, `evasione_ia`): in S5 they took 68 photographs out of 127, at the
  expense of the real ones. Their postcard is made from the poses;
- at most 120 photographs; beyond that, only the events with interest ≥ 60; beyond 300, only the end and the sinkings.
  The gunfire hits of one shooter share its first photograph: the postcard of a later hit shows that one
  (`app/scelta_fotografie.hpp`);
- the scene comes from the photograph, if there is one, with the subject and the second unit put back from the poses
  (`EventoMissione::pose`) if they have left the world in the meantime. Without a photograph it comes from the poses
  alone: it is a vignette, not the true view, and it has no smoke or water columns (the sinking has its own, below);
- the **sinking** is not a photograph of the instant, and the postcard is composed (`scena_affondamento`,
  `posa_affondamento`, `effetti_affondamento`). Even 4 s later the physics has done almost nothing (the tanker in S5:
  heel 1.4°, settling 0.6 m), or the boat is at 200 m. The rest of the world comes as above. The subject:
  - a ship, or a boat down to 3 m depth: the hull from its class model, with a pose written over the physics one. The
    mode depends on the unit (`unita % 3`), always the same for the same unit: by the bow or by the stern (trim 16°),
    on its side (heel 30°, direction from the way it was heeling). The boat only by the stern, with the bow high: on
    its side nothing would show above water. Holes, soot and break stay those of the physics; a broken ship lies in two
    sections in a V, resting on the break. The whole ship in frame: camera at `max(3.4 · length, 350)` m, 3° of
    elevation;
  - a boat deeper than 3 m, or an aircraft: no hull, and the camera at 500 m, 5° of elevation;
  - around it, foam, an oil slick and debris; above a ship or a surfaced boat smoke and fire, above a submerged boat or
    an aircraft a water column. They are effects of this scene only, from the same engine, seeded by the event: always
    the same vignette, and **neither the column nor the smoke comes from the simulation**. Angles, distances and
    effects are an **ESTIMATE**, choices of appearance;
  - measurement of 07/11/2026, ghiaccio-d4, games without a player, seed 1: S5 1 sinking, S5 with the simulation rule
    1, S07 1, S1G 2, T2 1, M3 none. A surfaced boat sinking and a broken ship do not happen in these games: they have
    been seen only in forced cases;
- the point of view is the one suggested by the log (subject, second unit, distance, elevation, azimuth), with these
  corrections, in the scene only (**ESTIMATE**, choices of appearance): a torpedo in the water has no silhouette, and
  the camera frames the unit it concerns, as long as that is visible (the decoy that seduced it is not visible either,
  and the shot passes to the boat), from 800 m at the waterline; the camera stays at most 1,500 m away, and beyond
  1,000 m with no elevation; the elevation stays at most 5°, because the subject falls on line
  `180 + tan(alzo) · 1146` and the view ends at 360: at 10°, the value of `comandante_ia`, only sea was left; an
  aircraft in the narrow field (elevation below 1.2°) is viewed from 1,500 m; the second unit stays in frame only
  within 500 m of the subject, and in the narrow field only within 70 m, because just 400 m would take the camera to
  9 km; a submerged boat floats on the surface, an aircraft flies at 20 m, except in the sinking;
- the periscope photo is redone from the boat's eyepiece, with the bearing and the magnification of the shot: it is the
  only one in the eyepiece, with its reticle. The vignettes seen from outside have no periscope cross or tick marks
  (`disegna_cartolina`, `reticolo` off): they are not seen from the boat's eyepiece;
- what cannot be seen has an animated period icon: teletype, ESM, direction finder, damage, area, waterfall, mine,
  aircraft, buoy, helicopter, marker, sonar and periscope, for the exposed periscope. The SUS of the simulated attack
  uses the marker;
- the fallback icon (`icona_di_riserva`; **ESTIMATE**, a choice of appearance), also when the subject has no
  silhouette, such as a biological contact: damage for hits, sinkings, groundings, collisions and emergency surfacings;
  waterfall for detections, AI classifications and AI TMA; teletype for the AI commander, reactions and engagements;
  periscope for the periscope photo; sonar for the rest;
- measurement of 07/11/2026, ghiaccio-d4, games without a player, seed 1: no blue frame in S5, S5 with the simulation
  rule, M3, S07 and SCENE1A, and a single fallback, the detection of a biological contact in SCENE1A. In S5, 336
  events: 39 with a photograph, 233 from the poses alone, 64 with an icon. In S07, stopped at 3,764 s, 334 events: 77,
  134 and 123. Among the scenes, 65 were empty sea and now show the subject or the icon: `comandante_ia` 60 (S5 32,
  S07 26, M3 2), `aereo_in_sorvolo` 2, `esca_sedotta` 2, that biological contact 1. Some remain small, from 500-800 m,
  helicopters and small units in about ten scenes; of a boat in `comandante_ia` one can make out the sail and a line of
  hull. The branches of `reazione_ia` at 12° do not occur in these games: covered by a test, not seen;
- the postcard's colors, at most 32 (the most frequent; the others mapped to the nearest), go into palette indices
  160-191, which neither the chart nor the console sheet metal (16-47) use. In the sinking the hull grays (144-158) go
  first: smoke, sea and sky would use up the slots, and the hull would fall onto the light blue.

### 2.6 The outcome page (E)

The “MISSION REPORT” (“PATROL REPORT” for the Alfa), typewritten on the right-hand sheet:
- **RESULT** with the category stamp: green for success, brown for partial success or recall, red for the rest;
- completeness in percent, duration and weather at the end of the mission (sea, visibility, thunderstorm, rain or fog,
  if the Enhanced weather is on), as dotted-leader entries with the values in pen;
- “OBJECTIVES” with check boxes: an X if achieved; the failed one in red, the secondaries in gray, the primary in
  black; “done OF required” where needed;
- “WEAPONS AND TARGETS”: launches and hits, hostiles, neutrals and friendlies sunk (in red if there are any), torpedoes
  evaded, hits taken (the same tally as the outcome), right and wrong classifications, maximum damage,
  “ORDERS NOT FOLLOWED”;
- the message from command, in the space that is left (whatever does not fit ends with an ellipsis);
- at the bottom the **game code** (or the quick mission's code), to be copied down to replay the same game (chapter
  A1), and “ENTER: ACINT REPORT” or “ENTER CLOSES”.

### 2.7 The ACINT report

A page after the outcome, if the sonar has a recorder (`nucleo/acint.hpp`): for every contact recorded at length, the
duration, the classification from the stable lines on the NATO scale (NONSUB, POSSUB, PROBSUB, CERTSUB), the blades,
and the lines the library did not know, to be passed to intelligence. Title “ACINT REPORT”, or “ACINT REPORT (GRU)”
for the Alfa. With no contacts: “NO CONTACT RECORDED FOR LONG”. Enter closes.

### 2.8 Outcome and ceremonies

`app/esito.cpp`. On the first exit from the debriefing the career is closed, once only (`chiudi_partita`): mission
summary, context, score, decorations, promotion, disciplinary actions, achievements and Honor Roll; the service record
is saved at once. The replay trace goes into the commander's folder if the mission counts, otherwise among the last 20
free ones. Then the pages, one after the other:

1. **patrol report** (“PATROL REPORT”, for the VMF “DONESENIE O POKHODE”): mission, commander, boat, date, situation,
   outcome and reason for failure, the seven score items (R, C, S, O, E, D, V), the multiplier broken down, the
   stamped total, the weight of a repeated mission, the crew, the automatic decorations;
2. period **newspaper** or TASS communiqué, if the outcome makes news (boat lost, neutral or friendly hit), never for
   special operations;
3. **new achievements**, six per page;
4. **ceremony** for the personal decoration, then for the unit one;
5. **promotion**; 6. **disciplinary action**; 7. **In memoriam**, if the commander was killed.

Pages with no content do not appear. Enter goes forward (on the last one it ends); Esc goes back, and from the first
one to the debriefing; the buttons at the bottom do the same. The score and the rules are in chapter F2.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Event-by-event debriefing, mini postcards, F-19-style outcome | dossier 15 §7.7-7.9 (`docs/ricerca/15_schermate_simulatori.md`) | medium (period game model) |
| Message queue: 2.5-7 s, 6 queued, critical ones first | `docs/11_comandi_e_stazioni.md` §4, roadmap item 21 | game **ESTIMATE** |
| Spectator's warnings: known facts only, 30 s between two identical ones | `docs/18_interazioni_ia.md` phase 5 | game **ESTIMATE** |
| Highlights: 12, 60 s apart | the runtime's log | game **ESTIMATE** |
| Photographs: 120, interest ≥ 60, 4 s later | game choice | **ESTIMATE** |

## 4. Classic and Enhanced

- **Classic**: the last message stays in the bar, as in the original; no queue, no Ctrl+L log, no spectator's
  warnings. No debriefing and no ceremonies: at the end of the mission the bar shows “Mission over” with the first
  line of the original's outcome report.
- **Enhanced**: the whole chapter. Debriefing, outcome and ceremonies only for games started from the menu or with the
  briefing (`--menu`, `--briefing`).
- The event log runs in both modes and does not change the Classic.

## 5. How it shows in the game

- Volume 1, §2.8 (shipboard messages and Ctrl+L), §10.2 (debriefing), §10.3 (patrol report and ceremonies), §11.4
  (game code).
- Without a window: `--secondi N --schermata debriefing [--evento K] [--tutti] [--verita] --istantanea FILE` (K = 0
  the outcome); `--schermata esito [--pagina K]` on a new service record, which is not saved.

## 6. Calibration and tests

- `test/prove_coda_messaggi.cpp` (`coda dei messaggi:`): “none is lost, critical ones go first, time by length”.
- `test/prove_registro.cpp`: detections, counter-detection, exposure and objectives; the original's outcome with its
  category; the player's launch with weapon and target; (`registro:`) “deterministic, and the Classic does not
  change”; damage received with its severity.
- `test/prove_cerimonia.cpp`: postcard from the log's suggestion, icons, the sinking scene; decorations, portrait,
  newspaper and TASS communiqué.
- `test/prove_interazioni_scene.cpp`: the spectator scenes (S1-S7) are played on two seeds.
- `test/prove_artiglieria.cpp` (`artiglieria:`): “gunfire hits count in the outcome's hits taken, once only, and reach
  achievements and career”, “warning shots do not count in hits taken” and “a burst counts as one hit taken, each
  barrel of a twin mount by itself, every round stays in the log, and the achievements do not change”.

## 7. Known limits and planned work

- **The Ctrl+L log does not scroll**: it shows the last 29 lines. A line that is too long is cut at the margin.
- **The time in the bar** counts the bytes of the text: accented letters count as two.
- **The spectator's warnings** give the true bearing of the event's point, not the one measured by the sonar.
- **The highlights** are at most 12, mandatory ones included: in a mission with more than 12 mandatory events the
  last ones by interest are left out (Tab shows them all).
- **The truth tracks** have one point every 20 s: fast weapons show as segments.
- **Resume**: the debriefing of a resumed game shows the code of the original game, which recreates it from the start
  (chapter F5).

## 8. References

- Code: `app/debriefing.{hpp,cpp}`, `app/esito.{hpp,cpp}`, `app/coda_messaggi.{hpp,cpp}`, `app/partita.cpp`
  (`storico_messaggi`, `interazioni_ia`, photographs and tracks), `app/interfaccia.cpp` (`disegna_registro`),
  `app/main.cpp` (compression, debriefing-outcome flow), `missioni/include/missioni/registro_missione.hpp`,
  `nucleo/acint.hpp`, `grafica/cartolina`.
- Data: `data/motore/testi/messaggi_bordo.tsv`.
- Design: `docs/12_schermate_di_missione.md` (M1, M4, M5), `docs/11_comandi_e_stazioni.md` §4,
  `docs/18_interazioni_ia.md` phase 5, `docs/00_ROADMAP.md` items 16 and 21.
- Research: dossier 15 §7.7-7.9.
- Chapters: A1 (game code), F2 (career and score), F5 (replay and resume).
