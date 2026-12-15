# E6. The AI

*Authors: kit (draft), runtime (review against the code), disassembler (update of 03/11/2026 from the entries of
`docs/18` since 29/10). Review of 03/11/2026: uncertain navigation and the believed bottom, the AI under the pack, the
booklet, the AOB, the AI's lights and Moon, close trailing, the ships' ASW weapons and the embarked helicopter, the
AI's missiles, the sonar operator without the true side, the array's mirror image, sensor damage, the gap through the
mines, the torpedo lead (before that, 30/10: the sonar operator's reassessment, the array's LOFAR, the mines seen,
the ships' VDS). Status: draft, reread by the runtime on 03/11/2026 on the new points, checked against the code (the
last full review is the runtime's, 27/10/2026). Update of 19/11/2026: the sensor's ray loss for the AI sonar
operator (§2.4). Editor: kit.*

## 1. What it is for

It decides how every unit the player does not command thinks and moves: ships, submarines, aircraft, merchantmen.
The rule of the Enhanced is **symmetry**: an AI unit can do and see what the player does and sees, with its own means
and in its own context, against him and against the other AI units. It does not know the truth. It hears with the same
sonar the player uses. It derives position from bearings with a TMA of its own. It gets classifications wrong the way
the boat's sonar operator does. It receives friendly reports late and with an error ellipse. It has an alert level
that rises with events and decays with time, and rules of engagement that depend on peace, crisis and war. It reacts
when an ally is detected, attacked or sunk. In peacetime it trails and reports; in war it hunts, fires, evades and
launches decoys. It navigates over the real bottom without running aground, and its submarines know where they are
only by dead reckoning.

For the player this means two things. The enemy must be deceived on the sensors, not on the rules. And there is
fighting around the boat even when the boat has nothing to do with it. In the sandbox the same model also commands the
player's boat (§2.17).

## 2. The model

The code is split between the core (pure, deterministic modules) and the mission (the wiring):
- core: `nucleo/tma_ia.hpp` (the TMA that solves on its own), `nucleo/manovre_tma.hpp` (the legs), `nucleo/armi_ia.hpp`
  (loadout, weapon choice, wire guidance), `nucleo/evasione.hpp`, `nucleo/sonarista.hpp`, `nucleo/navigazione.hpp`,
  `nucleo/rotte.hpp`;
- mission: `missioni/src/missione.cpp` (perception, helm, bottom-following pilot), `missione_sonarista.cpp`,
  `missione_forze.cpp` (alert, situation, ROE, messages, zones), `missione_difesa.cpp`, `missione_armi_ia.cpp`,
  `missione_reazioni.cpp` (reactions, peace, INCSEA), `missione_navigazione.cpp`, `missione_asw.cpp` (evasion and
  decoys), `missione_diesel.cpp`, `comandante_ia.cpp`;
- data: `data/motore/interazioni.toml`. It is written by `tools/pipeline/interazioni.py`: the sections `[tma.*]`,
  `[armi_ia.*]` and `[filo_ia.*]` come from there, `[allerta.*]`, `[messaggi.*]`, `[zone]` and `[roe_ia]` from
  `tools/pipeline/interazioni_forze.py`. Every section has a source and a confidence.

The numbers for defense, reactions, peace and the AI commander are not in the data: they are constants in the code,
marked as **GAME ESTIMATE** (`STIMA DI GIOCO`) in the comments. The phase 4 contract called for the sections
`[difesa.*]`, `[reazioni.*]` and `[pace.*]`; they are not there.

All the Enhanced modules switch on together with the simulation rule (`DanniMissione::avanza`,
`missioni/src/danni_missione.cpp`). The forces in turn switch on the AI's weapons and uncertain navigation
(`Missione::forze_enhanced`). With the forces off (`usa_forze(false)`) these two start anyway, each with its own
switch. Every random generator starts from the mission seed: the same game replays identically. Even with the forces
off, the defense and reaction generators are seeded from the seed; only the edge case of the AI's weapons switched off
together with the forces is left out. Every piece has a switch for comparisons (§2.18).

### 2.1 The levels: doctrine, mission, tactics, maneuver

![The levels of the AI and the layers that decide the desired course](../figure/schemi/e6_livelli.svg)

The roadmap (`docs/00_ROADMAP.md`, phase 4) asks for a four-level AI. In the code there is no module per level: the
levels are the way the pieces share the work.

- **Doctrine**: the numbers per navy, class and experience (TMA legs, wire guidance, loadouts, message channels and
  delays, alert tables, zones). They live in the data: `data/motore/interazioni.toml` and `carico.toml`.
- **Mission**: where the unit goes, what it looks for, when it engages and fires. These are the scripts: the VM of the
  originals (chapter A3) and the rules of the editor's library.
- **Tactics**: alert, rules of engagement, reports, reactions, TMA, weapon choice, defense. This is the Enhanced
  engine, phases 2-4 of `docs/18_interazioni_ia.md`.
- **Maneuver**: course, speed and depth for the step. These are the AI maneuver (`manovra_ia`), the bottom-following
  pilot, evasion, the battery, the Crazy Ivan and the dynamics.

**Who has the helm.** In `Missione::navigazione` the desired course passes through these layers, in this order. Each
one can correct the one before it:
1. the script (destination, pursuit, telegraph);
2. the engine's orders after damage (withdrawal, assistance: chapter E2);
3. `manovra_ia`: first defense, then the reaction, then the TMA leg. If at the same instant the script has given a
   course or speed (`ordini_script_`), the script wins over the reaction and the leg, not over defense;
4. the bottom-following pilot (§2.14);
5. a submarine's evasion; shoals and clearance remain the pilot's;
6. a diesel boat's battery (snorkel, forced surfacing);
7. the Crazy Ivan, if nothing else is in progress;
8. the wire constraints, if the unit is guiding a torpedo: at most 12 knots (`Siluro::FILO_VELOCITA_MAX_KN`), the
   ordered heading at most 10° ahead of the bow (`ANTICIPO_FILO_DEG`), the turn at most 2°/s
   (`Siluro::FILO_VIRATA_MAX_GRADI_S`);
9. the submarine dynamics (chapter B1) or the classic motion.

When an engine maneuver ends, the speed the script had given comes back (`fine_manovra_ia`).

**The order of the step.** The engine advances in steps of 1/9 s (`PASSO_S`). In every step, after motion and scripts,
`Missione::avanza` calls: sensors, the boat's sonar operator, the AI's sonar operators, soundscape, radio, periscopes,
electronics, collisions, batteries, BQS-15, gunnery, airborne ASW and evasion, dead reckoning, the AI's weapons,
defense, reactions and peace, log, forces. The forces come after the log because they read the events of that step.
Defense and reactions instead read the events written in the previous step.

### 2.2 Symmetry

The principle is the user's (roadmap 31) and is in dossier 24 §8.0: a unit knows only what it has heard or received.
The rules belong to the force (one side in one theater); the units apply them. The Classic does not change.

| The player | The AI | Where |
|---|---|---|
| sonar equation, fluctuation, LOFAR lines | the same, for every pair | §2.3, chapter C1 |
| the sonar operator reports and classifies, makes mistakes | one sonar operator per unit, same module | §2.4 |
| TMA at the station | a TMA that solves on its own, with legs | §2.5 |
| ESM, radar, periscope, lookouts | the same models, also between AI units | §2.3, chapters C9-C10 |
| weather at the boat's position | weather at the listener's position | §2.3 |
| radio room, reports with delay | contact reports with delay and ellipse | §2.8 |
| the broadcast at periscope depth with the mast, on the cycle, copied in full | the same rule for submarines, which come up on purpose for the windows; no wire, no ELF | §2.8, §7 |
| every transmission can be located | so can the report of the submarine that reports | §2.8 |
| rules of engagement from the radio | the force's ROE on the believed side | §2.7 |
| loadout, variants, wire guidance | loadout of the year, weapon choice, wire | §2.13 |
| decoys, evasion | decoys, evasion, withdrawal, collision avoidance, return fire | §2.12 |
| dead reckoning, fixes | the same, for submarines | §2.14 |
| his radar can be intercepted | so can the AI's, by everyone | §2.3 |

The player is one of the targets, not the center. The functions that used to look only at him now look at every pair
of hostile units. The launch of an AI torpedo also raises the launcher's noise for 2 s, like the player's (since
31/10/2026). The asymmetries that remain are in §7.

### 2.3 Perception: sensors and contacts

**The visit.** In every step a single observer evaluates the targets, in turn, at the cadence of the original
(`Missione::passo_sensori`). In the Enhanced the evaluation goes to the sonar equation
(`Missione::ascolta_con_acustica`). Aircraft controlled by airborne ASW know what their controller knows
(chapter E5).

**The contact** (`Contatto`) is what one unit knows about another:
- `qualita` from 0 to 1,500. It grows by `QUALITA_PER_DB_S` = 0.55 per second per dB of signal excess, taken between −10
  and +20 dB. At 800 it is a **solid track**: the scripts turn toward, engage and fire only from there. With a steady
  +10 dB it takes about two and a half minutes;
- `durata`: from 800 the category, from 1,400 the class. It rises with the strongest tonal line above +3 dB, by
  `dt · (1 + tonale / 5)`. With several sonars the tonal is that of the sensor that sees it best, for every unit and
  for the player too (since 30/10/2026);
- `rilevamento`, with the sensor's error; for the towed array (the “array”) also the mirror image (below);
- `posizione_nota`, `pos_stimata` and `quota_stimata`: the position, only if a sensor gives it;
- `eccesso_db`, `sensore`, `ultima_scoperta`.

The signal excess of every pair fluctuates with a slow process: τ = 300 s, σ = 4 dB (`TAU_PASSIVO_S`, `SIGMA_DB`;
dossier 02 §1.6, confidence medium). The contact is lost when the quality drops to zero without signal.

**The array's mirror image** (since 31/10/2026). At the first array detection the AI believes a random side, with P 0.5
from the pair's seed: like the player, it does not know on which side of the axis the contact lies. It is resolved by a
turn of at least 30° from the course of the first detection (**ESTIMATE**; the true bearing shifts consistently with
the maneuver, the mirror one does not), or by a listen in which the best sensor has no mirror ambiguity, such as the
sphere. The echo of the ping gives the position, but does not resolve the side. If the believed side was the false
one, the TMA starts over and the position decays (§2.5).

**Failed sensors** (since 31/10/2026, `Missione::sonar_ia`). A damaged dome and array go silent for the AI too, as
they do for the player (chapter E2): the VDS and the intercept hydrophones remain.

**The solid track comes with the report.** On the AI's passive sonar the quality stays below 800 until its sonar
operator has a track on the contact, that is, until he has reported it; if the track is lost, it goes back below. The
duration stays below 800 until the sonar operator has reported it and below 1,400 until he has classified it. This does
not apply to automatic sighting or to a unit with its periscope raised. So the AI does not engage before its sonar
operator does (scene fix, 27/10).

**Where the position comes from.** This is the point of symmetry: passive sonar does not give it away.

| Sensor | What it gives | Notes |
|---|---|---|
| Automatic sighting | true position | own weapons; ships and aircraft on anyone on the surface within 9 nm per axis; periscope raised on ships and aircraft within 9 nm |
| Echo of its own ping | position and depth, solid track | bearing with 1° of error, range with 1% (`impulso_sonar_enhanced`) |
| Radar | position, solid track | masts, periscope heads and surfaced boats of the other sides, neutrals included (`radar_contro`); ships on the surface (`radar_contro_nave`) |
| Lookouts and periscope | position | AI heads seen by the AI of the other side, with the rule for the player's head |
| Passive | bearing only | the position from the TMA (§2.5) |
| Intercepted ping | bearing only | quality at least 400, to everyone (`intercetta_impulso`) |
| ESM | bearing only | quality at least 200, sensor “esm”, only on hostile emitters |
| Launch transient | bearing only | §2.12; σ 2°, quality at least 400 |
| Contact report | reported position | in the radio plot, with the ellipse; the submarine receives it only at antenna depth, and for it it is not a firing solution (§2.8) |

Before phase 2 the AI got a position from passive sonar with 10% error. It was removed: it also overwrote the precise
positions from the echo and the radar (`docs/18`, 26/10).

**ESM and radar for everyone:**
- **the AI's ESM**: every unit whose class has a receiver in the catalog. Ships and aircraft always have the antenna
  out; submarines are exposed when surfaced, with the mast or with the head out. It is the same module as the
  player's (`EsmBattello`, chapter C10). The warnings stay with the player's crew;
- **radar**: every radar switched on, the player's included (order `radar`, messages 458 and 459), sees masts, heads
  and surfaced boats of the other sides. There are three sides (NATO, Pact, neutrals; `flag & 0x18`): every radar also
  sees the neutrals, and the neutrals' radars see all the others, symmetrically. Against ships on the surface the same
  applies, but the player's radar sees them all. The probability per sweep is that of chapter C10, with 0.3 for a unit
  not alerted, 0.7 with a contact or engagement EMCON, 0.9 with the position (dossier 11 §6.4). The player's radar
  switches off by itself when the mast goes under water. A mast seen on radar is an alert event (§2.6);
- **the AI's periscope**: looks of 10 s every 180-720 s (`nucleo/periscopi.hpp`). Out of the water it sees the ships of
  the other side within visual range (`Missione::portata_vista`, `missione_luci.cpp`): the silhouette with the light of
  the moment, haze and horizon, with 7× binoculars; at night also the lights showing toward it. The fixed ranges of
  15 and 3 km are gone: a class without a lights configuration gets its silhouette from category and length.
  Automatic sighting at night applies only within the night range (`vista_automatica_di_notte`);
- **the Moon** (since 30/10/2026, `Missione::cielo_notte_in`): with the mission date and GEO1 the night sky has the
  real Moon, with phase, altitude, extinction and backlighting. With the Moon nearly full there are 0.15 lux and a
  silhouette is seen at 9.0 km; with the new Moon 0.0018 lux and 5.0 km. It applies to the AI as to the player
  (chapter C9);
- **navigation lights** (since 29/10/2026, `missione_luci.cpp`, `leggi_fanali`): from the lights the AI reads the
  status, the type (a fishing vessel; an American submarine from the amber light) and the aspect, with σ 5° from ahead,
  30° from abeam and 20° from astern (**ESTIMATE**). Beyond the silhouette range (`portata_sagoma`) and within the
  lights range it sees the lights, but does not get the class;
- **the AOB at the periscope** (since 29/10/2026): at most one estimate per minute per target (`AOB_IA_OGNI_S`), with
  σ from 10° up close to 20° at the limit of the range; at night ×1.5 with the lights and ×2 on the silhouette alone,
  ×1.5 on the sail alone, at most 60° (`nucleo/aob_ia.cpp`, **ESTIMATE**). It enters the TMA as an observed course
  (`aggiungi_rotta`, §2.5); `Missione::tma_dell_ia(id, contatto)` shows it;
- **radar against a surfaced boat** sees out to the horizon of the real sail, not of a fixed sail;
- **keel echoes** (since 31/10/2026, `echi_chiglie_di`, `missione_ghiaccio.cpp`): under the pack the AI's ping too has
  the stationary echoes of the ice keels (chapter E11). A keel stronger than the target in the same beam (±3°) and in the
  same range cell (±500 m, **ESTIMATE**) gives it its own position in place of the target's;
- **hull transients**: the AI hears the others' metallic bangs like the player's sonar operator
  (`ascolta_transitorio`, chapter C5 §2.7); on a hostile they raise the alert like a POSSUB, or like a PROBSUB if the
  contact was already there or if it is an emergency blow (§2.6). An AI unit alerted from A2 up makes a quarter of them
  (×0.25), like the player's boat rigged for silent running or at battle stations;
- **soundscape**: the AI ships and submarines inside the player's soundscape disk (100 km) hear the same sources
  (biologics, fishing vessels, nets) within 30 km, every 10 s (`PAESAGGIO_IA_M`, `ASCOLTO_PAESAGGIO_IA_S`,
  **ESTIMATE**). They do not become contacts: they go to the sonar operator, who can mistake a fishing vessel for a
  submarine.

**Weather at the listener's position.** `ambiente_acustico` takes the sea state and rain at the receiver's position,
in 5 km cells refreshed every 10 s (`METEO_CELLA_M`, `METEO_CELLA_S`). Within 2.5 km of the player his weather is
kept. With fixed weather nothing changes (chapter E7).

**Depth.** Passive sonar does not tell it: a classified ship is on the surface, the rest is believed to be at one's own
depth. Echo and radar give the true depth.

### 2.4 The AI's sonar operator

Every AI unit that listens has a `Sonarista`, the same module as the player's crew (chapter C5), created at the first
listen. The level comes from the **opponent** setting of the mission's career block, for the units hostile to the
player: untrained → recruit, regular → average, veteran and elite → expert (`esperienza_ia`). The other units get
average. The unit key `sonarista` overrides it. In the sandbox the side's level chosen in the settings wins over both
(§2.17). The seed is distinct per unit (`seme_sonarista_ia`).

| Profile (`profilo_sonarista`) | Recruit | Average | Expert |
|---|---|---|---|
| Threshold for noticing (dB) | 3 | 1 | 0 |
| Report delay (s) | 60 | 30 | 15 |
| Analysis down to class (s) | 90 | 45 | 30 |
| Wrong class (P) | 0.30 | 0.15 | 0.05 |
| Biologic taken for a submarine (P) | 0.25 | 0.10 | 0.03 |
| Extra noise on the bearing (°) | 2 | 1 | 0.5 |
| Track lost after (s) | 60 | 120 | 180 |
| Swap of crossing tracks (P) | 0.40 | 0.20 | 0.05 |
| Lines visible above (dB in the bin) | 6 | 3 | 1.5 |
| Own boat's lines masked | 0.6 | 1 | 1 |

Source: `nucleo/src/sonarista.cpp`, dossier 09 §3.9, **GAME ESTIMATE**. The own-boat lines the sonar operator does not
mask enter the classification as lines of the contact (chapter C5 §2.9). Among the own lines there is, since
03/11/2026, the strumming of the deployed array's cable (the TB-16 and the SQR-19, chapter C6 §2.9).
The biologic taken for a submarine grows with
the alert level (§2.6).

**What changes for the AI** (`ascolta_con_acustica`, `passo_sonaristi_ia`, once per second per unit):
- the solid track and the duration wait for the sonar operator (§2.3);
- the LOFAR lines and the beam's DEMON (`SonaristaIa::demon`) are computed every 5 s for every contact with a solid
  track, with the sensor's ray loss as for the player (since 19/11/2026, chapter C5 §2.3), of any side, but only for
  the 8 strongest of each unit (`RIGHE_CONTATTI_MAX`, **ESTIMATE**: the cost of the beams). Until 31/10/2026 they
  applied only to hostile pairs: the sonar operator knew the true side before classifying;
- whether the classification is right or wrong is decided on the true source (`errata_per_verita`), for warnings 411
  and for `classificazioni_ia()`; the believed side (below) uses the sonar operator's mistake;
- the classifications go into the log (`classificazione_ia`: believed class, whether right, confidence POSSUB or
  PROBSUB; CERTSUB only from visual identification (the booklet, below), because from acoustics the sonar operator
  does not call it (C5 §2.5));
- the **believed side** (`lato_creduto`) is the true one, except for a wrong classification: then it is the side of a
  unit of the mission of that class. A biologic belongs to nobody. On this side the AI decides weapons, reports,
  reactions and trailing. After a side change by the God's-eye slide, a unit that does not know it yet believes it to
  be of the previous side (`parte_nota`, chapter F8 §2.7b);

- **reassessment** (since 30/10/2026). Every 5 minutes (`RIVALUTA_S`, **ESTIMATE**) a classified track that has lines
  seen is looked at again with the classifier, without the deliberate mistake of the first glance. The new judgment is
  accepted only if it is better: a class where there was none, or a higher confidence. Never a class removed or a step
  back. Before, an Alfa called NONSUB at 76 s stayed NONSUB until the track was lost;
- **the finest LOFAR**: the sonar operator classifies on the lines of the listening sensor with the finest LOFAR, that
  is, the deployed array if there is one (chapter C6 §2.10), not on the bow sonar, which hears more broadband but does
  not see the low lines. Since 03/11/2026 this also applies to the player's sonar operator, who before classified on
  the sensor that had heard the contact best, almost always the sphere;
- **the single line** (since 03/11/2026): without a class, the nature is voted by the boats' hypotheses, only if they
  weigh at least 0.3; below that, the DEMON by ear, and without DEMON, POSSUB (chapter C5 §2.7). Before, a real Victor
  III at 8 knots and 3.7 km, heard by the AI's 688, by the Perry and by the player, became NONSUB without a class: the
  cable lines and the single line at 250 Hz voted “ship”;
- **the false contact** (D3, chapter C5 §2.7): the player and the AI unmask it in the same way. The decoy echo of a
  ping applies to every contact, even one believed NONSUB without a class; a poor false contact, below fidelity 0.7,
  is tested for unmasking even without classifying it.

Visual events and automatic sighting do not go through the sonar operator.

The AI's visual identification (the booklet, `passo_libretto_ia`) enters the classifications with the level of the
nature: NONSUB for a ship, CERTSUB for a submarine. Before, it was always CERTSUB. A civilian (flag 40h or civilian
class) has no booklet: it sees a ship or a submarine, without the class. Before, the freighter in S08 said “Los
Angeles” of a surfaced Foxtrot, because the error picked among the classes at sea.

**The AI's booklet** (since 29/10/2026, `missione_libretto.cpp`, **ESTIMATE**). On a contact seen, or on radar within
visual range (the sail of a surfaced submarine has its own silhouette, lower), the AI gives a class. It looks at it
again after 300 s (`RIVEDI_S`); earlier only if it had been wrong and has closed to under 0.6 of the range of the
mistake. It can be wrong:

| What | P of being wrong |
|---|---|
| base | 0.03 |
| range d over visual range p (p not below 1 km) | + 0.6 · (d / p)² |
| at night (light below 0.2) | + 0.15 |
| bow-on or stern-on, within 25° | + 0.15 |
| a submarine (only the sail out) | + 0.10 |
| maximum | 0.85 |

Haze shortens the range, and so raises the P. At night, beyond the silhouette and within the lights, the AI reads the
lights (§2.3) and does not give the class. The mistake is another class of the same kind among those at sea. The
judgment goes into `classificazioni_ia()` with the field `visiva`, and for 15 minutes (`VISIVA_VALE_S`) the believed
side (`lato_creduto`) prefers it to the sonar operator's.

**Sides in doubt** (since 30/10/2026). A friendly unit on the surface within 5 km does not change side because of the
sonar operator or the lookout, not even with a wrong classification.

The script reads the sonar operator's work with `m688.classificato(u [, b])`, true if he has classified the current
target (or unit `b`) or if the contact is long, and with `m688.tempo_contatto(u [, b])`, the seconds since the contact
was born (`Contatto::prima_scoperta`; 0 without a contact). In the Classic they return nil. The library uses them for
scene S1G (`data/missioni/API.md`).

### 2.5 The AI's TMA

**The solution** (`risolvi_tma`, `nucleo/tma_ia.cpp`, by the disassembler) uses the same `Tma` as the player (chapter
C13): bearings with own position, target in uniform straight-line motion. It looks for the minimum of the squared
residual of the bearings:
- a grid of 28 ranges on a logarithmic scale from 300 m to 60 km, 24 courses, 9 speeds from 0 to 13 m/s (0-25 knots);
- for each range the best fit on course and speed, then Levenberg-Marquardt on speed and on the error of the last
  bearing, and golden-section search on range. A single leg never gives range (chapter C13 §2.9);
- at least 6 bearings over at least 120 s are needed (`RILEVAMENTI_MIN_TMA`, `ARCO_MIN_TMA_S`).

Range is **observable** if the interval of compatible ranges is narrow:

```
χ²(d) = N · (s(d)² − s_min²) / σ²        compatible if χ²(d) ≤ 1
observable if  d_max / d_min ≤ 1.6,  no second minimum,  minimum not on the edge of the grid
```

- `N`: number of bearings; `s(d)`: mean residual (degrees) with the best motion at range d; `s_min`: the minimum;
- `σ`: the largest of the sensor error, the minimum residual and 0.1°.

Without own-ship maneuver the residual stays flat over many ranges and no position is given: this is the Ekelund
problem (dossier 02 §5.1, confidence high for the principle).

**In the mission** (`ascolta_con_acustica`): for every hostile pair with a solid track and passive listening, one
bearing every 20 s and one solution per minute (`TMA_IA_PASSO_S`, `TMA_IA_SOLUZIONE_S`, **ESTIMATE**), with an error
of at least 0.3° (`TMA_IA_ERRORE_MIN_DEG`). If the solution is observable the contact gets the position.

**The legs** (`ManovreTma`, `nucleo/manovre_tma.cpp`). To make range observable the submarine maneuvers:
- the leg lasts `base = min + k·(max − min)`, with `k` = range / `distanza_gamba_lunga_m` (at most 1), plus a random
  variation of ±½ · `variazione_gamba` · (max − min);
- the first leg puts the target on the bow (port or starboard) that costs the shortest turn (45° NATO, 60° Soviet);
  then at every leg on the other bow, with a turn between 30° and 90°;
- under 4 km the target goes abaft the beam (100°), so the leg opens the range; the turn can exceed 90°;
- with the array deployed, after every turn the boat waits for it to straighten before counting the leg;
- a leg toward a bottom less than 30 m below the depth is discarded (checked at a quarter, half and the end of the
  leg); if both sides are shallow the course is held;
- it stops when the solution is observable and its range sigma is below the doctrine's relative sigma;
- it gives up: contact without bearings for 600 s, array mirror ambiguity unresolved after 3 legs, no solution after
  8 legs.

| `[tma.*]` | NATO (usa, uk) | VMF (urss) | Classes |
|---|---|---|---|
| Leg (s) | 180-360 | 240-480 | |
| Bow offset (°) | 45 | 60 | |
| TMA speed (kn), maximum | 6, 10 | 8, 12 | Alfa 12, 20; Kilo and Foxtrot 4, 6 |
| Relative sigma | 0.15 | 0.2 | |
| Array straightening (s) | 120 | 180 | |
| Source, confidence | 02 §5.1 [WMS] [Hervey]; medium | 02 §5.1, 24 §3.3; low | ESTIMATE; low |

Without an observable solution the range used for the duration is half of `distanza_gamba_lunga_m` (20 km), that is
10 km. **Example:** a Victor III with no solution on a solid contact runs legs of 240 + 0.5 · 240 = 360 s, ±36 s, at
8 knots, with the target 60° off the bow; at every leg it shifts it to the other bow.

**When it runs them** (`passo_armi_ia`, once per second):
- only submerged AI submarines (depth over 3 m), never in the original missions (without an `editor` block);
- on the script's target (the engagement, then the current target) or, without one, on the strongest hostile contact
  with a solid track and no position on which weapons are free;
- on the script's target, weapons must be free, unless the script has locked onto it (ENGAGE);
- they end as soon as the contact has a position (`soluzione`) or on giving up, and the boat goes back to the script;
  log `tma_ia` (new leg, solution, give-up).

In the mission the leg already ends when the contact has `posizione_nota`, that is, with the observability criterion
alone (ratio 1.6). The doctrine's relative sigma is stricter, and here it almost never gets to decide.

**When the position decays** (since 29/10/2026). After 3 non-observable solutions in a row, that is, 3 minutes
(`TMA_IA_NON_OSSERVABILI`, `TmaIa::non_osservabili`), the position the TMA had given is removed from the contact, and
the boat starts the legs again. The bearing sigma is the root mean square of the errors (`TmaIa::sigma_deg`). An array
mirror ambiguity resolved on the wrong side also makes it start over (§2.3). The last observable solution
(`TmaIa::ultima_osservabile`) is the instant of the position given by the TMA (`Contatto::t_posizione`, §2.13).

### 2.6 Force and formation alert

**Paranoia** is a number from 0 to 3 set in the editor, per mission and per unit (`paranoia` in the scenario and in
the unit's `parametri`): 0 distracted, 1 normal, 2 on alert, 3 paranoid (`missioni/missione_rapida.hpp`). The editor's
rule library (`COMPORTAMENTI_2`, `missioni/src/scenario_missione.cpp`) uses it like this:

| Alert | Ping per pass (P) | Updates to lock on | Vigilance (s) | Closing in | Medium tracks |
|---|---|---|---|---|---|
| 0 | 0.05 | 8 | 60 | no | no |
| 1 | 0.2 | 5 | 180 | yes | no |
| 2 | 0.4 | 3 | 90 | yes | no |
| 3 | 0.7 | 2 | 60 | yes | yes |

Dossier 24 §0 gives 180, 90 and 45 s of vigilance for levels 1-3; the code uses 60 s at level 3.

**The force alert** (`missione_forze.cpp`, phase 3) is the value that replaces paranoia in the Enhanced. It goes from
A0 (routine) to A3 (combat), dossier 24 §8.1:
- there is one alert per **side** (the force: NATO, Pact, neutrals) and one per **unit**, that of its formation;
- the **formation** is the units of the same side within 20 km of the unit that experiences the event
  (`raggio_formazione_m`, **ESTIMATE**). The player is not part of it: his crew is not the AI's;
- the starting value is the scenario's paranoia, raised to the situation's minimum;
- a unit's value is the higher of the force and its formation, or its paranoia if it has not yet experienced any
  events (`allerta_unita`);
- the library uses `allerta(u)`, the higher of `m688.allerta(u)` and the unit's paranoia: never below the editor.

**Events** (`[allerta.eventi.*]`). The formation that experiences the event goes up at once. The rest of the force goes
up when the FLASH from the formation to the theater arrives: 300-600 s US, 450-900 s USSR, lost with P 0.05.

| Event | Generated by | Formation | Rest of the force |
|---|---|---|---|
| `possub` | POSSUB classification by the AI's sonar operator | +1, up to A2 | — |
| `probsub` | PROBSUB or CERTSUB classification, once per pair | +1, up to A3 | +1, up to A2 |
| `albero` | periscope or mast seen on radar or visually | +1, up to A3 | — |
| `ping` | enemy ping intercepted | +1, up to A3 | — |
| `arma` | launch, hit, gunfire salvo on target: the one acting and the one on the receiving end | A3 at once | +1 |
| `affondato` | a unit of the same side sunk within 20 km | A3 at once | at least A2 |
| `flash` | the mission FLASH to the player's side, at the first broadcast, even if the player does not receive it; applies to submarines too (**ESTIMATE**) | +1 | +1 |

Source: `data/motore/interazioni.toml [allerta]`, dossier 24 §8.1 [FLEETEX 83, Korshun], confidence low.

Since 30/10/2026 `possub` and `probsub` raise the alert only if they concern a submarine believed hostile or of
unknown side, and not if the observer is neutral or civilian. A hull transient heard on a hostile counts as a
`possub`, or as a `probsub` if the contact was already there or if it is a blow (§2.3). A mast seen by a neutral, or by
a side at peace with the player's, leads at most to vigilance (A1, `ALBERO_PACE_MAX`, **ESTIMATE**).

**Decay:** −1 every 2,700 s without events (`discesa_s`, **ESTIMATE**: the dossier gives 30-60 minutes), down to the
starting value and never below the situation's minimum: A1 in crisis, A2 in war (`minimo_crisi`, `minimo_guerra`).

**Effects:**
- from A2 ships go to gunnery battle stations (`posto_combattimento`, chapter E4);
- at A3 combat EMCON (event `scoperti` of the EMCON state machine, `emcon_combattimento`, chapter C10);
- the false contacts of the AI's sonar operators (the biologic taken for a submarine) × 1 / 1.5 / 2 / 3 from A0 to A3,
  at most 0.9 (`falsi_contatti`). As the alert comes down, the profile returns to the starting one;
- the “got you” ping in peacetime (§2.11) and those of the library, with the P from the table;
- closing in and the reaction to medium tracks in the library.

The script reads the alert with `m688.allerta(u)` (nil in the Classic). The log writes `allerta_forza` at every change
of the force and at every rise of a formation; the decay of a formation is not written.

### 2.7 The AI's situation and rules of engagement

**The situation** is per pair of sides (`situazione_fra`): peace, crisis, war. The starting one comes from the career
block, or from the `situazione` of the editor scenario, or for the originals from `carriera.toml`. With nothing set it
is war, like the 1989 missions. The neutrals are at peace with everyone until someone provokes them.

**Provocation.** In a crisis, a launch, a hit or a gunfire salvo on target by one side on the other takes the pair to
war, and both sides to at least A2 (log `provocazione`). The same applies to a hostile act against a neutral or by a
neutral, even from peace. It also applies between AI units: an attack between AIs escalates the crisis. Between the two
main sides at peace a hostile act does not change the situation. A warning salvo does not provoke. A mission rule can
declare war with `m688.situazione(u, nome [, parte, parte])`, which also raises the minimums.

**Weapons free** (`armi_libere_ia`, in Lua `m688.armi_libere(u [, bersaglio])`), on the believed side (§2.4):
- on its own believed side, or on a biologic, never;
- on a neutral, never, except in two cases: the side is at war with the neutral, or the unit is at A3 on a contact not
  classified down to class. In the second case firing is decided once per pair, with P 0.3 (`neutrali_a3`;
  dossier 24 §4.6 and §8.7, confidence medium);
- outside war, never: in a crisis the AI fires only after the hostile act that takes the pair to war;
- in war yes, except in friendly zones (§2.9). For torpedoes and guns the code does not distinguish military and
  civilian; for missiles it does (§2.13.1: no firing on unidentified merchantmen or on a class believed civilian);
- without a target: free if the side is at war with the other.

**The sandbox** (`Missione::regolazioni`, before the first step) can give each side its starting situation and the
ROE per category. The situation applies to that side's decisions (`situazione_di`): the two sides can see it
differently, and the one that believes it is at war fires. The ROE per category sit above the situation: a category
on hold is not attacked, not even in war. For the player's side they also become the initial ROE of his radio room.

**The local party** (M7, runtime, 28/10/2026; for S08 “Valona” and S11 “Hold the Line”).
An armed local force, hostile to only one of the two navies. It is a fourth side, side 24 (`0x18` in the
flag), only for units marked with the unit key `schieramento = 'luogo'`. No 1989 mission uses it, so the Classic and
the originals do not change; traffic stays neutral.
- Weapons launched by the local party inherit its side.
- The starting situation comes from the mission key `situazione_luogo = { usa = 'guerra', urss = 'pace' }`; without
  it, the local party is at peace with everyone. `m688.situazione(u, 'guerra', 'luogo', 'usa')` changes one pair; a
  general declaration between US and USSR does not touch the local party's pairs.
- The local party is hostile to whoever is at war or in crisis with it (`ostili()`). Weapons free, AI ROE, alert per
  side, zones and EMCON apply per side as for the other sides; the force alert has code 24. INCSEA stays between the
  two navies.
- In the log, for the player a local-side unit is an enemy if the pair is at war or in crisis, neutral if at peace,
  recomputed during the game.
- The nationality checks on bit `0x10` (Soviet navy, Soviet EMCON, Western mark) see the local party as Soviet: for a
  local force with 1989 Soviet weapons that is fine.
- Statistics and series in the sandbox call it “LOCAL” (`LUOGO`), in yellow (chapter F8 §7 for what is missing).

### 2.8 Contact reports and the radio plot

The God's-eye slide's interference (`disturbo_radio`, chapter F8 §2.7b) adds loss and delay to these messages. Once
per second every AI unit reports the hostile contacts it can use: solid track or position, heard in the last 60 s, not
neutral. It reports when the classification goes up (unknown, category at 800, class at 1,400) and, with the position,
every 600 s (`riferire_ogni_s`). A submerged submarine does not transmit: it needs antenna depth, as for receiving,
and the report is a transmission that can be located (“When it reports”, below). The reported position includes the
navigation error of the reporting unit (§2.14).

| `[messaggi.*]` | US | USSR |
|---|---|---|
| Formation: voice and Link 11 (s), loss | 30-120; 0.02 | 60-180 (KPUG); 0.05 |
| Aircraft → ship (s), success | 60-180; 1.0 | 720; 0.16 (Be-12 → Ka-25) |
| Theater FLASH (s) | 300-600 | 450-900 |
| Theater IMMEDIATE (s) | 900-1,800 | 1,350-2,700 |
| Loss at the theater | 0.05 | 0.05 |

Source: dossier 24 §8.2 and §4.5, [ART-Be12] for the Be-12, confidence medium; the Soviet theater × 1.5 is
**ESTIMATE**.

- the **formation** receives from the side's ships and aircraft within 20 km; submarines have no link and report only
  to the theater;
- the **theater** receives one report per side and target every 600 s, or when the classification goes up: FLASH for
  a submarine classified at least by category, IMMEDIATE for the rest. It delivers it to the side's ships and
  aircraft, and to submarines at the next **broadcast**. Each side's broadcast cycle is drawn at the start between
  600 and 900 s (`broadcast_ciclo_s`, dossier 24 §8.2). The submarine receives only at antenna depth (below),
  otherwise at the next cycle; a report waits at most one hour from the fix;
- the side's **player** receives from his radio room the reports with position on other units, as an intelligence
  contact: sensor “force” (`forza`), originator OTC or KP, “CONTACT REPORT”, FLASH or IMMEDIATE. The radio's reception
  limits apply (chapter C11);
- a unit that already has a fresh, usable contact of its own does not record the report.

**The radio plot** (`contatto_radio`, `quadro_radio`) is kept apart from the contacts, which the classic engine lets
decay without signal. The ellipse grows with time:

```
r(t) = r0 + u · (t − t_fix)        r0 = 1852 m;  position valid while r < 10 km
```

`u` is the plausible speed of the believed category: 20 knots for a submarine or an unknown, 30 for a ship, 0 for an
aircraft (`[messaggi.comuni]`, **ESTIMATE**, confidence low). **Example:** the report on a submarine counts as a
position for (10,000 − 1,852) / (20 · 0.514) ≈ 790 s, about 13 minutes after the fix. An airborne ASW aircraft that
receives the position of a submarine or an unknown makes it a datum of 1,852 m. The log writes `messaggio_ia`
(channel, delay, arrived or lost). Dossier 24 §8.2, 17 §5.2.

**The plot for the AI's submarines** (since 05/11/2026, `passo_radio_sottomarini` in `missione_forze.cpp`; the design
and the decisions are in `tools/re/prove/quadro_radio/proposta.md`). It applies in the Enhanced with the AI's weapons,
never in the original missions (`armi_ia_->originale`). There, and with the switch off (§2.18), the previous rule
remains: the boat receives and reports with a mast or down to 20 m, without being located, and the spy delivers to it
at any depth. The numbers are **ESTIMATE**, except the two measured ones (§3). What comes of it in play is in §7: so
far, little.

*When it receives.* It is the rule of the player with the mast and of the radio orders; a single predicate
(`a_quota_antenna`) serves the plot, the ROE and the false order:
- mast or periscope raised, or depth down to 6.6 m, and no ice pack;
- at the side's cycle. If it does not copy, it retries at the next cycle, as long as the report is less than one hour
  from the fix;
- the message is copied in full: the boat must stay at depth for the last 80 s before the cycle (`COPIA_S`, from the
  78 s measured on the player);
- above 10 knots the copy succeeds one time in two, as for the player (chapter C11 §2.4), with a separate generator
  (`caso_radio`) so that the other draws do not shift.

The side's interference hits the transmitter, in the passage to the theater, as for the player: on reception there is
no second hit. The **spy**, toward a submarine, enters this channel: it arrives at the cycle, at antenna depth, with
the loss and delay of the interference, and per cycle and target the last plot remains. Toward ships and aircraft it
stays immediate (chapter F8 §2.7b).

*When it reports* (since 06/11/2026). The boat reports a contact only if it is already at antenna depth and out of
the ice pack, with the same predicate. It does not come up on purpose to report: it comes up to listen, and if it has
a contact up there it reports it. Every report that leaves for the theater is a real transmission, with the rules of
the player's (`radiogoniometria_ia`, chapter C11 §2.9):

| Who transmits | Duration | Who catches it | Probability | What comes of it | Delay |
|---|---|---|---|---|---|
| USSR, HF burst | 0.72 s | the strategic network | 34% | a fix with 65 km of error | from 1 to 3 hours |
| The others, UHF | 1.5 s | the strategic network | 2% | a fix with 185 km of error | from 3 to 6 hours |
| The others, UHF, with an enemy AI ship or aircraft within 50 km | 1.5 s | that unit | 24% | the bearing only | immediately |

- **At most one transmission per minute** per boat (`TRASMISSIONE_OGNI_S`, **ESTIMATE**): several contacts in the same
  round count as a single roll of the dice.
- **The fix** reaches the enemy theater as a report on an unknown, with its own error (`errore_m`) in place of the
  1,852 m of `r0_m`. From there it follows the path of every report, down to the player of that side, as an
  intelligence contact with that error (chapter C11 §2.8).
- **With such a large error** the ellipse is already beyond 10 km: for a boat it is not enough to hunt or to fire. An
  airborne ASW aircraft that receives it makes it a datum as wide as the error and goes there (chapter E5 §2.7). How
  often this happens in play is not measured (§7).
- **In the original missions nothing changes.**

*When it comes up on purpose.* The model is the AI commander (§2.17): one window every 1,800 s, never during TMA or an
attack. Neutrals and non-combatants (flag 40h) do not come up.

| Side's situation | What it does |
|---|---|
| Peace | does not come up on purpose: it receives only if it is already there on its own account |
| Crisis | comes up at the windows, but does not go to the datum, because weapons are not free |
| War | comes up at the windows and uses the datum |

- **The window:** every 1,800 s (`ASCOLTO_OGNI_S`), every 3,600 s at A3, the first one after the same interval from the
  start of the game. One attempt per cycle: an ascent cut short by something else does not start again before the next
  cycle (`ciclo_tentato`).
- **It does not come up, and if it is coming up it stops:** with a script order at that instant, a defense or reaction
  in progress, a trail, a TMA, a **locked target** (`agganciato`, which lasts until the contact is lost or the
  engagement triggers), a firing maneuver, an evasion, an order from the slide. Under the ice pack it does not begin.
- **The maneuver:** it starts in time to be at depth 120 s before the cycle, counting 0.25 m/s of ascent
  (`RATEO_SALITA_M_S`, measured from 100 m), goes to 5.5 m and raises the antenna; 5 s after the cycle it goes back to
  its previous depth and speed. If it has not arrived within 900 s, it gives up until the next window.
- **The cost** is the player's: enemy ESM and radar see the mast (§2.3), with no new rule at all.

| Experience | Postpones with a solid hostile contact | Speed at depth | Speed to the datum |
|---|---|---|---|
| Recruit | with the position within 5 km | up to 12 knots | 15 knots |
| Average | with the position within 15 km | up to 10 knots | 10 knots |
| Expert | any, even with the bearing only | up to 5 knots | 8 knots |

Solid means quality at least 800, heard in the last 60 s. The recruit makes noise and runs to the old point, and above
10 knots copies 50% of the time.

*What it does with the datum.* **The radio datum steers the boat, it is never a solution:** a torpedo needs the boat's
own contact, as before (§2.13.1 for missiles). It goes to the nearest datum among those with a position, weapons free
and a side believed hostile. Never aircraft, non-combatants or classes believed civilian by its own sight or its sonar
operator; the expert also ignores unknowns. **If it has a solid contact of its own, at any range, or a locked target,
the datum does not count.**

| Datum | When | What it does |
|---|---|---|
| Fresh | `r` under 10 km | goes to the point, corrected with its own navigation error (§2.14) |
| Old | `r` up to 30 km, never at A3 | the same |
| Expired | `r` beyond 30 km, or 3 cycles from arrival as for the player | drops it and resumes the script's course |

At 30 km a ship is good for 1,824 s from the fix and a submarine for 2,736 s: the American IMMEDIATE reports
(900-1,800 s) remain almost always usable, the Soviet ones (1,350-2,700 s) only sometimes. Under 10 km, as it was, none
would arrive on a ship.

The hunt ends when it gets within 2 km of the point without a contact (`ARRIVATO_M`: that datum is not reused, a newer
one is needed), when it finds a contact of its own (the script takes over, for example `R_sottomarino`), when the
datum expires, or with a script order, and then it does not start again for 60 s (`CACCIA_DOPO_SCRIPT_S`). At the next
window it can come up and refresh the datum. Precedence: script, defense, reaction, TMA, firing maneuver, ascent, hunt.
The hunt sits at the bottom of `manovra_ia` and does not touch navigation, so the script's course resumes by itself.

### 2.9 Friendly submarine zones and friendly fire

Every friendly submarine has a **moving haven** around it: 15 nm ahead, 30 astern, 5 on each side (`[zone]`;
dossier 24 §8.3 on the game's scale, confidence low; historical 50/100/15 [WP-Dorado]). For the player, the havens the
mission declares to him by radio apply in its place, if there are any.
- Ships and aircraft do not use ASW weapons on an underwater contact they believe to be inside a friendly haven. What
  counts is the contact's estimated position, if there is one, otherwise the true one;
- except for a contact classified down to class (duration from 1,400, even by mistake);
- and except, in the first hour after an enemy attack on the side, for the friendly-fire P: 0.05 US, 0.15 USSR, once
  per pair;
- the zone message is lost with P 0.05, once per pair: that zone remains unknown to the shooter.

The same rules apply to the crew of an airborne ASW aircraft: with the drop point inside a friendly haven it does not
drop (`Missione::sgancio_vietato`, chapter E5 §2.8).

The submarine itself can fire inside its own haven. The script asks with `m688.in_zona_amica(u [, bersaglio])`. An AI
that launches at, hits or fires on a unit of its own side writes `fuoco_amico_ia`.

### 2.10 Reactions by situation

Phase 4 C (`passo_reazioni`, `missione_reazioni.cpp`; dossier 24 §8.4). Three log events:
- **ally attacked**: a hit, or a launch against it that the target hears (it already has a contact on the weapon);
- **ally sunk**;
- **enemy detected**: a submarine classified POSSUB or higher by an AI sonar operator. The point is the contact's
  estimated position or, with the bearing only, a point 8 km along it.

The side's formation reacts, by role, after the voice delay (30-120 s, KPUG 60-180), according to the situation. In
peacetime nobody reacts: detection belongs to trailing (§2.11). A sinking counts as an attack in war.

| Event | Situation | Nearest ASW ship | Other ships | Friendly submarines | Aircraft |
|---|---|---|---|---|---|
| Detected | crisis | holds it down: active every 30 s | — | cover (P 0.5) | datum |
| Detected | war | on the contact | — | TMA legs (§2.5) | datum |
| Attacked | crisis | to the datum | move away | stop to listen | datum |
| Attacked | war | to the datum within 1-15 min | away at flank speed for 10-20 min | stop to listen | datum |
| Sunk | — | as attacked in war | | | |

The numbers (`missione_reazioni.cpp`, **GAME ESTIMATE** on dossier 24 §8.4):
- **ASW ship**: the one nearest the point within 30 km, military (not a merchantman, freighter, tanker, fishing vessel
  or AGI) and with a sonar. It goes to the datum or the contact for 900 s, at 0.9 of flank speed. When holding down it
  goes at 0.6 and pings every 30 s;
- **other ships** within 20 km: toward a point 20 km on the opposite side; in war at flank speed for 600-1,200 s, in
  crisis at 0.7 for 600 s;
- **friendly submarines** within 20 km: stop to listen at 3 knots for 600 s; those that cover go to the point at
  10 knots for 900 s;
- **aircraft** of airborne ASW within 60 km: at once a datum of 1,852 m to the controller (`cue_asw`; chapter E5).

Each unit reacts once per event. A more serious reaction (sunk, then attacked, then detected) is not replaced by a
milder one. Weapons stay with the scripts and the ROE: here only the maneuver is decided. Log `reazione_ia` (role,
reaction, cause).

### 2.11 Peace: trailing and INCSEA

Phase 4 D (`passo_pace`, once per second; dossier 24 §8.5).

**Trailing.** An AI warship or submarine trails a hostile submarine if it has a solid track on it heard in the last
60 s, and its side is at peace with the submarine's believed side. It picks the nearest and follows it at the desired
range:

| Who trails | Range (`missione_reazioni.cpp`) | Dossier 24 §8.5 |
|---|---|---|
| Ship | 3.5 km | 2-5 km, ESTIMATE |
| Submarine with the array | 6 km | 2-10 km |
| Submarine without the array | 1.2 km | 500-2,000 m |

With the position it goes to the point at that range on its own side, along the measured bearing. The speed is the
target's, plus 5 knots if it is beyond 1.5 times the desired range, between 3 knots and flank speed. With the bearing
only it goes along the bearing at 10 knots, until the TMA or a ping gives the position. The log writes a “trail”
(`pedina`) reaction at the start.

**The “got you” ping.** The trailing ship pings once a minute with the P from the alert table (0.05, 0.2, 0.4, 0.7
from A0 to A3), if it has an active sonar. An AI submarine that receives a hostile ping within 2 nm in peacetime moves
away with P 0.7, once per pinger: 10 km on the opposite side, at 12 knots at most, for 600 s (`ritirata_ia` “ping”).
The ping also makes it evade (§2.12).

**INCSEA** (the 1972 agreement, confidence high). Two ships of different sides not at war closer than 1,000 yards
(914.4 m) write the event `incsea`. Every AI ship involved turns away: 3 km on the opposite side, at at least 8 knots,
renewed while it stays under 1.2 times the distance. The event re-arms beyond 1.2 times the distance. The mission key
`incsea = false` removes it, for a deliberate collision scenario.

**Aircraft INCSEA** (dossier 24 §4.2, **ESTIMATE**). Outside war an aircraft does not pass below 500 feet within 1 nm
of a ship of the other side. It applies to the aircraft of the airborne ASW controller, which have a real altitude; the
other aircraft, the neutrals and civilian traffic are left out. From 2 nm the aircraft climbs to 600 feet (182 m)
(`quota_minima_m`); the helicopter climbs at 5 m/s and makes it in time, but in a hover with the dipping sonar it does
not climb. A violation writes `incsea`, one per pass (“overflies … below 500 feet”). The same key `incsea = false`
removes it.

**Who does not trail** (since 30/10/2026, `missione_reazioni.cpp`). Ballistic missile submarines (Ohio, Typhoon,
Delta III and IV, Yankee, Lafayette) keep to their patrol. Carriers, auxiliaries and the Iowa never trail
(`non_pedina_mai`); the other ships only if they have an active sonar. Neutrals do not trail.

**Close trailing** (since 31/10/2026, `missione_pedinamento.cpp`; Enhanced only). The script asks for it with
`m688.pedina_vicino(u, b [, distanza_m [, sopra_m]])`: a submarine, of any side, places itself dead astern of another
submarine, on the course it sees it on, `distanza_m` behind it (400 m by default) and at the depth it sees it at plus
`sopra_m` (negative: below).
- Dead astern is inside every deaf cone. `cono_sordo_gradi` computes the cone (the narrower of the baffles of the
  trailed class and the endfire of its array: 45° for the Alfa, 35° for the 688, 25° for the 688 with the array
  deployed, 60° for a trailed boat with no sensors listening; **ESTIMATE**), but the pilot does not use it yet.
- The trailer follows what it hears, not the truth: a change of course over 10°, of depth over 10 m or of speed over
  2 knots reaches it after 20-60 s; it estimates the depth with 8 m of error (**ESTIMATE**).
- The AI's collision avoidance (§2.12) does not look at the pair: the trailer does it itself, on the geometry it sees
  and with its own delay. If the closest point of approach in the next 2 minutes drops below 120 m, within 30 m of
  depth, it turns away toward a point 2 km off, at at least 5 knots, and goes 40 m above the depth it sees (below, if
  `sopra_m` is negative). A sharp turn by the trailed boat can therefore lead to a collision, as with the Tautog and the
  K-108 in 1970.
- It ends with `m688.pedina_vicino(u, -1)` or after 5 minutes (`PERSO_S`) without contact. Log `reazione_ia`
  “pedina_vicino” and “fine_pedina_vicino”.

The library uses it in scene S24 “Zero Depth” (`Quota zero`) (the rule `R_pedina_vicino`).

**Script trailing.** A hostile unit that in peacetime holds the player as its target, has contact on him and is within
10 km for 300 s writes a “trail” (`pedina`) reaction with cause “script” (the library's `R_pedina` rules).

### 2.12 Defense: evasion, decoys, withdrawal, collision avoidance, return fire

Phase 4 A (`passo_difesa`, `missione_difesa.cpp`; dossier 24 §8.6, 17 §6.7 and §9, 16 §4.3). It applies to every AI
submarine against any hostile source, not only against the aircraft hunting it. Sides count, not the truth: neutrals
do not evade and neutrals' torpedoes frighten nobody.

**A hostile torpedo in the water:**
- a submerged submarine evades if the torpedo is within 3 km and it has contact on it, or in any case within 1.5 km
  (`SILURO_SENTITO_M`, `SILURO_VICINO_M`). Under 1.5 km the stimulus is “torpedo close”. Torpedoes from the aircraft
  already hunting it are handled by airborne ASW (chapter E5);
- a ship that has contact on a torpedo within 4 km moves away at flank speed, toward a point 10 km on the opposite
  side, for 180-300 s, once per torpedo (`ritirata_ia` “torpedo” (`siluro`)).

**The intercept alarm** (sonar block 2, chapter C7 §2.10). An AI submarine with an intercept receiver (Skat, Rubikon,
Rubin, or the WLR-9 of the AI's American boats) hears the pinging torpedo seekers. When its alarm goes up:
- **TORPEDO IN THE WATER** gives the stimulus “torpedo”;
- **TORPEDO ACQUIRING** gives the stimulus “torpedo close”.

The point it evades from lies 3 km along the bearing of the intercept track (astern, if there is no track). Not with
the sandbox's defense switched off (`passo_intercettazione`).

**Evasion** (`Evasione`, `nucleo/evasione.cpp`; **ESTIMATE** on the doctrine of dossier 17). A stronger stimulus
changes the maneuver, an equal one prolongs it, a weaker one does not count. The order of strength is that of the
table.

| Stimulus | Course | Speed | Depth | Duration (s) |
|---|---|---|---|---|
| Distant ping | away from the sonar, ±30° | measured: 12 kn SSN, 6 SSK | below the layer | 600 |
| Splash | 60-90° from the course, not toward the splash | quiet: 5 kn SSN, 3 SSK | below the layer | 900 |
| Overflight | 70-110° from the course | quiet | at least 150 m | 600 |
| Close ping | away from the datum, ±20° | measured | below the layer | 900 |
| Torpedo, torpedo close | stern to the torpedo, ±10° | flank | torpedo floor + 50 m, or the maximum | 480 |

- “Below the layer” is 50 m past the layer depth of the month's profile, 150 m with no layer; never shallower than the
  current depth;
- quiet speed does not exceed the current one, and none exceeds flank speed;
- depth stays between 30 m and the lesser of maximum depth − 20 m and bottom − 15 m;
- in waters of 50-150 m, against an overflight, a close ping or a torpedo, the boat bottoms with P 0.67 (SSK) or 0.25
  (SSN) and stays there 1,800 s (the San Luis in the Falklands, dossier 17 §9).

Evasion uses the airborne ASW module: it is there with the simulation rule and the ASW data. Log `evasione_ia`.

**Decoys** (`lancia_esca_ia`, `missioni/src/missione_asw.cpp`; **ESTIMATE** on dossier 05 §5 and §7). On a torpedo
stimulus the submarine launches:
- an acoustic decoy with the ADC Mk 2 model: at most 4, one every 45 s, life from the decoy data (600 s in
  `siluri.toml [esche.adc_mk2]`; 160 s without the entry). All submarines launch it, the Soviet ones too;
- a Soviet nuclear submarine also the MG-74 self-propelled decoy: at most 2, one every 120 s, on the course it is
  leaving (chapter D2).

Decoys do not come from the unit's loadout (§2.13). Log `esca_ia`.

**The launch transient and return fire.** Every launch by a non-air unit (the player's or the AI's) is heard within
20 km. Every submerged submarine of the other side, with P 0.5 per launch (`P_OCCHIATA`, **ESTIMATE** on dossier 24
§8.6):
- gets a contact on the launcher along the bearing, with 2° of error (sensor “transient” (`transitorio`));
- performs the anti-torpedo maneuver (stimulus “torpedo”), with decoys;
- if weapons are free on the launcher, it answers with a torpedo from its tubes along that bearing
  (`tiro_di_risposta`, `missione_armi_ia.cpp`). This is the *snap shot* of dossier 24 §8.6. It needs a loadout
  (§2.13): the weapon is the one chosen, and the tube is emptied.

Return fire also applies in the original missions: it is a defense, not a script tactic (decision of the main session,
27/10).

**The intercepted ping** makes a submerged submarine of the other side evade: “close ping” within 5 km, “distant ping”
beyond (`intercetta_impulso`).

**The unit hit withdraws.** An AI submarine that has been hit heads for a point 20 km from the launcher (or from the
point of the hit), at 0.8 of flank speed, for 1,200 s (`RITIRATA_S`), like ships that are hit (`ritirata_ia` “hit”
(`colpito`)).

**Collision avoidance.** An AI submarine watches the units it has contact on within 1,000 m, at a nearby depth (within
30 m; a ship counts at 10 m depth). If the future closest point of approach is under 150 m:
- it changes depth by 40 m: deeper, if the bottom minus 30 m and the maximum depth allow it, otherwise shallower, not
  above 20 m;
- it turns away, toward a point 3 km on the opposite side, at at least 5 knots, for 120 s.

It uses only what its sensors give at close range (dossier 16 §4.3, **ESTIMATE**). Log `ritirata_ia` “collision”
(`collisione`).

Since 30/10/2026:
- AI ships too do not run down a submarine near the surface, that is, above their keel plus the height of a sail: with
  its position known, a closest point of approach under 150 m within 1 km makes them turn away for 120 s. Before, the
  frigate in S16 passed over the surfacing Alfa;
- after a collision the two units separate by 10 m beyond the interpenetration, and an AI submarine changes depth by
  40 m, for 120 s of maneuver (`SEPARA_M`, `SALTO_SEPARA_M`, `SEPARA_S`, **ESTIMATE**);
- collisions at the first step (units created overlapping) do not count, and a moored submarine does no collision
  avoidance.

**The ruptured tank** (since 31/10/2026, `Missione::casse_squarciate_ia`, **ESTIMATE**). With the Enhanced gunnery
(chapter E4) an AI submarine with a ruptured ballast tank, on the surface or above 10 m, stays afloat even under fire:
diving would sink it. The player decides for himself (chapter E2).

### 2.13 The AI's weapons

Phase 4 B (`missione_armi_ia.cpp`, with the core modules `nucleo/armi_ia.hpp`).

**The loadout.** Every AI submarine with data gets the loadout of its year the first time the engine sees it
(`carico_ia`):
- 688 and Alfa: the standard loadouts of `carico.toml` (chapter D5);
- the other classes: `[armi_ia.<classe>]` of `interazioni.toml`;
- variants not yet in service or already retired become the family default, then the most recent one in service.
  What-if and nuclear variants are not loaded. In the first two years of service a variant with a cap has at most that
  many (the ADCAP in 1989: 6);
- the 650 mm tubes stay empty: the 65-76 is not in the catalog.

| Class | Tubes | Weapons (in the tubes and in reserve) | Confidence |
|---|---|---|---|
| Sturgeon | 4 × 533 | 19 Mk 48, 4 Harpoon | medium |
| Trafalgar | 5 × 533 | 20 Tigerfish, 5 Harpoon | medium |
| Victor III | 4 × 533 + 2 × 650 | 6 USET-80, 4 TEST-71M, 4 SET-65, 4 53-65K | medium |
| Akula | 4 × 533 + 4 × 650 | 10 USET-80, 6 TEST-71M, 6 SET-65, 6 53-65K | medium |
| Oscar | 4 × 533 + 2 × 650 | 6 USET-80, 6 SET-65, 8 53-65K | medium |
| Typhoon | 6 × 533 | 8 SET-65, 6 USET-80, 4 53-65K | low |
| Charlie II | 6 × 533 | 6 SET-65, 6 53-65K | medium |
| Kilo | 6 × 533 | 8 SET-65, 6 53-65K, 4 TEST-71M | medium |
| Foxtrot | 10 × 533 | 6 SAET-60M, 8 SET-65, 8 53-65K | medium |

Source: `data/motore/interazioni.toml [armi_ia.*]`, dossier 01 §2 and 14 §1.4; the compositions are partly
**ESTIMATE**.

**Weapon choice** (`scegli_arma_ia`, `arma_ia_al_lancio`). The script's launch takes from the tubes, among torpedoes
only, in this order of preference:
1. those in range (range under 0.9 of the weapon's range);
2. with more effectiveness stars against the target, submarine or ship (chapter D5);
3. if tied, the wire-guided one;
4. then the longest-ranged.

The range is that of the estimated position, or 8 km with the bearing only (`DISTANZA_IGNOTA_M`, **ESTIMATE**). If none
has stars, the first torpedo in a tube. **Without torpedoes in the tubes the weapon is lost at birth** and the log
does not count it as a launch. A unit of a class without data fires as before, without a loadout. The tube is reloaded
in 300 s from the reserve (`RICARICA_S`, **ESTIMATE**: 4-6 minutes by hand or with the hydraulic system), with the same
variant if there is still one, otherwise with the most numerous. `m688.armi_rimaste(u [, famiglia])` says how many
torpedoes remain, in the tubes and in reserve.

**Launch on the contact** (`Missione::nuovo_siluro`; phase 1). The AI's torpedo leaves with what the launcher knows,
not with the truth:
- with the estimated position: course toward it, enable run `max(500 m, 0,6 · d)`, search depth the estimated one.
  Since 31/10/2026, with the TMA's last observable solution (§2.5), the course and the enable run go to the intercept
  point with the estimated motion (`stima_tma_ia`), not to the current position;
- with the bearing only: that bearing, enable run 2,000 m (`RTE_SOLO_RILEVAMENTO_M`, **ESTIMATE**), the launcher's
  depth;
- the truth only with no contact at all: the script firing blind;
- seeker mode mixed, high speed.

The editor's library fires only with `m688.soluzione(u)`, that is, with an estimated position, and with torpedoes on
board.

**When the AI does not fire** (since 31/10/2026, `missione_armi_ia.cpp`, **ESTIMATE**):
- the torpedo stays in the tube if the run to the intercept point (or, with no solution, to the estimated position)
  exceeds 0.9 of its high-speed range (`PORTATA_UTILE`). The classic script fired on every solid track, at any range;
- no launch if the target may have moved more than 2 km from the last datum (`SPOSTAMENTO_MAX_M`): with the speed of
  the observable solution, or 15 knots without one, never less than 3 (`VELOCITA_IGNOTA_KN`, `VELOCITA_MINIMA_KN`).
  The datum is the instant of the position (`Contatto::t_posizione`): an echo, a sighting, the radar or the TMA's last
  observable solution. Passive listening, which does not give the position, does not renew it.

**Wire guidance** (`GuidaFiloIa`; dossier 02 §6.2 and §6.4). The wire-guided torpedoes launched by an AI submarine
are guided toward the launcher's contact: onto the estimated position, or along the bearing at the range the torpedo
will have at the next correction. The doctrine follows the sonar operator's experience (§2.4):

| `[filo_ia.*]` | Recruit | Average | Expert |
|---|---|---|---|
| Correction every (s) | 60 | 20 | 10 |
| Deviation that triggers a correction (°) | 15 | 8 | 5 |
| Cut after acquisition (s) | 10 | 30 | 60 |
| Cut near the estimate (m) | 1,500 | 1,500 | 1,000 |
| Rejects decoys (stationary echo beyond the deviation) | no | yes, 15° | yes, 10° |
| Contact lost: seeker to active and fast onto the estimate | no | yes | yes |

The wire is also cut when the launcher has to evade or the wire is about to part. While guiding, the launcher does not
exceed 12 knots and does not turn faster than 2°/s (`VincoliFilo`, chapter D1). The constraints are reapplied at every
step and enforced by the motion; when guidance ends they lapse. All values are **ESTIMATE**, confidence low.

**The other weapons.** Ship gunnery (also between ships: chapter E4), the airborne ASW weapons (chapter E5) and the
AI's mines, laid even without an initial field (chapter D4), have their own chapters. Every gun mount has its own
magazine (`DatiPezzo::deposito`) and the gun fires only on an exposed submarine (chapter E4).

**The ships' ASW attack** (`m688.attacca`). In the Enhanced:
- it does not apply to an aircraft guided by the ASW controller, nor on a unit that is already sinking, nor on a unit
  of its own side;
- it does not hit beyond the script's range (per axis, at least 2 nm); a short-range rocket launcher fires only within
  its band (the Oslo's Terne III between 425 and 1,600 m);
- every ship has an allowance of salvos per class (`Missione::salva_asw`, **ESTIMATE**): once the salvos are used up,
  `m688.attacca` no longer does anything. Before, they were unlimited: in S1G, with seed 2, one ship fired 67 of them
  (`docs/19`, Status).

| Class | Salvos |
|---|---|
| Kara | 20 |
| Kresta II, Udaloy, Spruance | 16 |
| Grisha, Petya | 8 |
| Oslo | 6 |
| the others | 12 |

**The ships' real ASW torpedo** (since 29/10/2026, `missione_antisom_navi.cpp`, **ESTIMATE** on the 1989
allowances). The classes in the table do not roll the original's die: `m688.attacca` launches
the real torpedo with the model of chapter D1, onto the contact's estimated position. With no position, or out of
range, it does not fire, and it never falls back on the die. Not on a submarine on the surface (2 m or less) either:
the seeker searches below and the fuze passes under the hull, so the guns remain (chapter E4; since 03/11/2026).

| Class | Weapon | Range | Tubes or cells | Stowage | Reload |
|---|---|---|---|---|---|
| Perry | Mk 46 from the Mk 32 | 7 km | 6 | 18 | one tube every 5 min |
| Type 22 (Batch 1 and 2) | Mk 46 from the STWS | 7 km | 6 | 12 | one tube every 5 min |
| Spruance, Kidd | ASROC with the Mk 46 | 9 km | 8 | 16 | one cell every 2 min |
| Ticonderoga | ASROC with the Mk 46 | 9 km | 8 | 12 | one cell every 2 min |
| Knox | ASROC with the Mk 46 | 9 km | 8 | 8 | one cell every 2 min |
| Krivak II, Udaloy | 533 mm SET-65 | 8 km | 8 | — | — |
| Kara, Kirov, Slava | 533 mm SET-65 | 8 km | 10 | — | — |

- The ASROC lays the torpedo at the target's point; the others leave from the ship.
- One weapon at a time: the next one leaves after the outcome of the first plus 90 s (`VERIFICA_S`), the time to
  regain contact (scene S12).
- The salvo allowance counts only for the die-roll attack: a ship with the real weapon uses its own tubes and reserve
  (since 03/11/2026; before, the salvos were also consumed while the real torpedo was waiting).
- The weapons a script makes a ship launch always come from the launcher's allowance, and never at a friend; an
  anti-ship weapon never at a submerged submarine.

**The embarked helicopter** (since 30/10/2026, **ESTIMATE**). If, at a call to `m688.attacca`, the contact is beyond
the tubes and within 60 km, and the ship could fire (a loaded tube, no weapon running), it launches its helicopter,
with the airborne ASW model (chapter E5):

| Class | Helicopter | Sea state at most |
|---|---|---|
| Perry, Spruance, Ticonderoga | SH-60B | 5 |
| Type 22 | Lynx HAS.3 | 5 |
| Knox | SH-2F | 4 |
| Kara | Ka-25 | 4 |
| Udaloy, Kirov | Ka-27 | 5 |

- In flight the ship passes it the contact every 45 s (`CUE_OGNI_S`), with a radius between 300 m (echo or sighting)
  and 3,000 m.
- It is ready again 30 minutes after landing on, within 1.5 km of the ship (`RIFORNIMENTO_S`). Aircraft and helicopters
  cannot be shot down (E5 §7): the case of the destroyed helicopter, which would leave the ship without a replacement,
  is in the code but does not come up in play. The ship loses it if its hangar burns (E2 §2.6): the one in flight
  returns on board and does not take off again.
- It does not take off if the mission already has a helicopter on that ship, until that one has landed on (the end of
  the flight is in E5 §7).
- With the hangar burned out nobody takes off any more. A mission helicopter that enters by event with `base_unita` on
  that ship does not enter, and the log says so: “X does not take off: Y's hangar has burned”. A helicopter without
  `base_unita` is not covered.

#### 2.13.1 The AI's missiles

Since 29/10/2026 (`passo_missili_ia`, `missione_missili.cpp`). An AI unit with its class's anti-ship missile fires it
on its own, without a script, with the same plan as the player (chapter D3). Only in the Enhanced with the forces and
the AI's weapons, never in the original missions.

**Who fires** (`data/motore/missili.toml [[lanciatore]]`, **ESTIMATE**):

| Class | Missile | Salvo | Reserve |
|---|---|---|---|
| Oscar | P-700 | 4 | 24 |
| Kirov | P-700 | 4 | 20 |
| Slava | P-500 | 4 | 16 |
| Iowa | Harpoon | 4 | 16 |
| Nanuchka | P-120 | 3 | 6 |
| Charlie II | P-120 | 2 | 8 |
| Spruance, Kidd | Harpoon | 2 | 8 |
| Perry | Harpoon | 2 | 4 |
| Los Angeles, Sturgeon, Trafalgar | Harpoon from the tubes | 2 | those of the loadout |

On a surfaced submarine the salvo is one missile. Submarines come up to launch depth and slow to launch speed; after
15 minutes without getting there they give up, and when the salvo is over they return to their previous depth and
speed. The script and the defense of that instant come first.

**When:** one minute from the choice of target to the first launch (`REAZIONE_MISSILI_IA_S`), with the position
updated within the last 30 s and weapons free (§2.7). Then it waits for the end of the missiles plus 120 s, the damage
assessment. Out of range or inside the minimum range it does not fire, and tries again after 20 s.

**The clean box** (`scatola_pulita`, since 04/11/2026): it does not fire either if in the search area, besides the
target, there is a contact it believes neutral, friendly or of unknown side, because the seeker takes the first echo.
It also applies to the scripts' MISSILE, that is, to the original missions: inside the convoy the Perrys do not fire.
Before, a Perry in S5 hit the one next to it. The belief is the launcher's, its sight and its sonar operator, not the
player's log. A ship also knows where the friendly ships within 40 km are without a contact (`AMICI_SUL_RADAR_M`,
**ESTIMATE**: radar and data link; its radar does not put them among the contacts). The sandbox commander reads the
same warnings in generic fire and closes in for the torpedo; in land attack and in the launches the mission requests,
it does not.

**On whom:** the nearest surface target with a solid track and a position, if:
- the class is known: from sight, from the ESM that has identified its radar, from the sonar operator, or from a long
  radar contact. A long passive-only contact is not enough: the Perry with the SQR-19 held a Soviet freighter for hours
  at 30 km and fired 4 Harpoons at it;
- or the track has been held for 5 minutes and the contact behaves like a warship: over 18 knots
  (`VELOCITA_MERCANTILE_KN`), maneuvering, or within 10 km of a military unit of known class of the same side;
- or the mission declares `zona_di_guerra = true`: then every held track counts.

A submarine only if it is on the surface and seen on radar or visually. Without a contact of its own, a classified ship
from the radio plot with a position (the over-the-horizon datum, §2.8). A submarine reads only what it has received at
antenna depth. With the real channel a report on a ship always reaches it beyond 10 km (at least 900 s from the fix
against 528 s of validity), so it fires on the plot only with the spy. The radio datum is not a solution: for the
torpedo it is never enough.

**Never:** on a unit it believes neutral, on non-combatants (flag 40h), on a class believed civilian by sight or by the
sonar operator. The script's `MISSILE` with an invalid plan does not launch.

### 2.14 The bottom-following pilot and the AI's uncertain navigation

**The pilot** (`Missione::pilota`, `nucleo/rotte.hpp`) steers AI ships and submarines over the theater's real bottom
(chapter C12 §2.3). Not the player: he runs aground. Every step:
1. **Route through navigable water.** If the direct way to the destination passes through shallow water, an A* route
   over the connected cells (8 neighbors), trimmed by line of sight to a few points. Minimum water: draft + 0.5 m.
   Between the minimum and the comfortable depth (draft + 3 m for ships, + 10 m for submarines) the cost is
   quadrupled. It replans when the destination moves by more than 500 m (at most every 10 s; every 60 s if it cannot
   be reached), every 30 s to recheck the direct way, and after a grounding. A point is reached at 100 m, or when the
   next one is already in sight. If the destination cannot be reached the unit stops at the nearest reachable point,
   braking in time.
2. **Avoidance by sight.** Without a planned route, a shoal ahead within the look-ahead range (60 s of motion,
   300-3,000 m) makes it choose the first free course in steps of 15°, on the side already chosen or on the one with
   more water (`evita_secche`).
3. **Clearance.** Submarines keep the keel 7.62 m (25 feet) above the bottom, here and at four points along the bow
   (`FRANCO_IA_M`). If the bottom rises faster than the boat can come up, it slows down.
4. **Emergency brake.** Engines stopped if within 1.5 times the stopping distance plus 200 m, straight ahead or along
   the arc of the turn, the keel meets a higher bottom (48 samples at most).
5. **Mines seen** (since 30/10/2026). An AI submarine with its mine-detection sonar on goes around the mines it has
   seen: if the course would pass less than 300 m from a mine seen in the last hour within 2 km, it takes the nearest
   free course (`evita_mine`, chapter D4 §2.8) and slows to 5 knots; inside 300 m it moves away from the mine, and if
   boxed in on every side it turns back. The sonar switches on by itself, except when running silent (A3, or a hostile
   within 15 km), within 5 km of its own side's mines or of those already seen (`SituazioneFondo::campo_minato`), under
   the ice pack and near the bottom while under way. The mines are seen by the BQS-15, or by the Soviets' MG-70 and
   MG-24 at every sweep, with the player's measurement errors (`rileva_mine`, `Missione::mine_scoperte_ia(id)`). The
   free course is the one closest to the desired one that passes 300 m from all the mines for 2 km, tried in steps of
   5° (`PASSO_VARCO_GRADI`), starboard first; in the test it passes at 326 m.

While going around a shoal or turning more than 45° the unit goes at 5 knots (`MANOVRA_IA_KN`). The AI changes depth
at at least 0.5 m/s. Units that start, or that a script creates, in less than comfortable water or in a closed pool
under 500 cells (20 km²) go to the nearest comfortable water (`colloca`). An unknown draft counts as 8 m for a submarine
and 6 m for a ship. The TMA legs, evasion and the Crazy Ivan also pass through the pilot for shoals.

**Script navigation.** Destination, pursuit and arrival are the original's: arrival threshold per axis; more than 3°
off the course to take, the unit slows to a quarter of flank speed and resumes once aligned (chapter A3). Pursuit turns
onto the bearing until the track is solid.

**The uncertain position of the AI's submarines** (`passo_navigazione_ia`, `missione_navigazione.cpp`). It exists only
with the realistic navigation option (`usa_navigazione`), together with the player's (chapter C12):
- every AI submarine has its class's navigator in the theater (`NavigazioneStimata`), with the mission's initial
  sigma, which drifts every 10 s. The AI's inertial system fails with damage, like the player's (`inerziale_ia_giu_`,
  from `DanniSottomarini`);
- when exposed (a mast up, or depth down to 18 m) it takes the most precise fix that navy, theater and year allow. No
  fixes with emissions or by chart; a satellite only if one is passing now;
- at most one every 1,800 s (**ESTIMATE**), and only if it is more precise than the estimate;
- the error enters the positions of its contact reports (§2.8);
- under the ice pack no fix, neither with the mast nor with the wire, not even at periscope depth (chapter E11);
- every fix goes into the log as `punto_nave_ia` (value: the shift of the estimate; range: the sigma after; `noto`
  false). `Missione::sigma_navigazione_m(id)` now also gives the sigma of AI units.

**The AI's ships** (since 29/10/2026), not traffic, also have their class's navigator and the mission sigma, and take
a fix (Loran-C, Transit, Chayka; GPS with the key `navigazione.gps` or with the “1990+” option, like the player, since
03/11/2026) at most every 10 minutes. After 15 minutes a Perry is off by 387 m, a Krivak II by 2,450 m.

**The pilot on the estimate** (since 29/10/2026, `missione.cpp`). With realistic navigation the AI submarine steers on
the water it believes it has:
- **the margin**: it asks for 1 m more under the keel for every 20 m of sigma, at most 40 m
  (`MARGINE_INCERTO_SIGMA_PER_M`, `MARGINE_INCERTO_MAX_M`), and looks 2σ further ahead, at most 5 km
  (`PORTATA_INCERTA_MAX_M`);
- **the believed bottom** (`fondo_creduto`; the Enhanced is also needed): that of its own picture, its side's chart
  plus its own soundings (chapter C12), at the point where it believes it is, minus one sigma of the cell. It is used by
  the pilot, the shoal ahead and the avoidance;
- **routes** are planned on the estimate, with shoals widened by 1.5σ, at most 3 km, in steps of 500 m
  (`allarga_secche`). If the widening closes a strait it uses the chart as it is; if it is already too close to a
  shoal it first goes back out to open water, to the nearest free cell within two radii;
- **the prudent captain**: with sigma over 500 m and less than 100 m of water under the keel it goes at 5 knots; no
  Crazy Ivan toward a shoal (it looks 2σ farther). To come up it looks at the bow at the normal range.

Groundings are always computed on the real bottom. In the test an SSN with one mile of sigma passes 5.2 km from the
center of an island instead of 2.9.

**What stays true in the script** (since 28/10/2026). The original's VM has no estimated positions, but in the Enhanced
with realistic navigation:
- on the estimate: the zone tests on the unit itself (`in_rettangolo`, `in_cerchio`, `x_maggiore`), the destination of
  `vai_a` (true if the arrival yields an outcome), the first point of the waypoint route (since 29/10) and the ships'
  destinations;
- true: the outcome handlers (`leggi_gestori_esito`), pursuit, `vai_al_bersaglio`, the player and the timers.

So a waypoint route brings the SSN 8.7 km from the true point, and mines are laid where the boat really is: the field
turns out shifted by its error.

### 2.15 Other habits

- **Crazy Ivan** (`missione_collisioni.cpp`; dossier 03 §C4, confidence medium): Soviet AI submarines under way,
  submerged, not hunting or evading, every 30-120 minutes and 5-15 minutes after a turn of more than 30°, turn through
  120-180°, listen at 4 knots for 120-300 s and with P 0.3 change depth by 20-40 m (chapter E3). Since 29/10/2026 the
  return to course does not call another one (in 6 hours an Alfa does 5), and with uncertain navigation nobody turns
  toward a shoal (§2.14).
- **Periscope looks**: 10 s every 180-720 s; the Soviets raise the radar warning receiver first (chapter C9).
- **The ships' off-board sonar** (since 30/10/2026, `missione_vds.cpp`): ships with VDS or an array stream it on their
  own, take the fish 30 m below the layer, recover before accelerating beyond towing speed and hunt by sprint and drift
  while holding the script's average speed (chapter C6 §2.10).
- **EMCON** of the AI's radars: silent, navigation, search, engagement (chapter C10). A ship with a solid track on a
  hostile aircraft switches to “air threat”.
- **Diesel boats' battery** (Foxtrot and Kilo; `missione_diesel.cpp`, **ESTIMATE**): the charge starts at 0.8 and is
  consumed with `P = P_bordo + k v³`, calibrated so that a full battery lasts 175 hours at 2 knots (Foxtrot) or 133 at
  3 knots (Kilo) and one hour at flank speed. Below 0.3 the boat goes to periscope depth at 6 knots and recharges 0.1
  per hour up to 0.9. It does not do so while hunting, until the charge drops to 0.05: then it is forced to surface
  (log `emersione_forzata`).
- **The diesel boat under the pack** (since 29/10/2026, `missione_diesel.cpp`, **ESTIMATE**). Snorkeling and forced
  surfacing are done only in open water. Under the ice the diesel boat stays at 50 m and goes on battery to the refuge,
  checked every 10 minutes (`RIFUGIO_OGNI_S`): the most recent polynya seen by its ice canopy sounder, within 20 km and
  seen less than half an hour ago (`POLYNYA_RAGGIO_M`, `POLYNYA_ETA_S`; when running silent the sounder does not
  sound); otherwise the nearest point of the pack's edge, where the true ice cover drops to 0.3 or less, within 100 km
  (the engine takes it from the real ice, not from what the boat has seen: a limitation). There it waits at 1.5 knots;
  if the ice closes again it goes back under and searches again. Under the ice it does not recharge. In the test a Kilo
  in the Kurils, with cover 0.47, finds open water at 2.7 km and recharges from 0.239 to 0.255 in 6 hours
  (chapter E11).

### 2.16 The spectator: the AI's log

The AI's decisions go into the log (`missioni/registro_missione.hpp`, chapter F1 §2.1) with the types appended at the
end, because the ids are replay keys: `lancio_ia`, `scoperta_ia`, `ingaggio_ia`, `evasione_ia`, `artiglieria_ia`,
`collisione_ia`, `classificazione_ia`, `allerta_forza`, `messaggio_ia`, `provocazione`, `fuoco_amico_ia`, `esca_ia`,
`ritirata_ia`, `tma_ia`, `reazione_ia`, `incsea`, `punto_nave`, `comandante_ia`, `punto_nave_ia` (§2.14). The complete
list of types, the player's included, is in chapter F1.
- `scoperta_ia` triggers on a contact the AI can use (solid track or position), not on the first signal;
- the `noto` field is true when the player's crew has a visible contact on the unit acting (launch, salvo, collision,
  decoy, withdrawal, reaction). Detections, classifications, engagements, evasions, TMA and alert are internal: `noto`
  false;
- in the game the player knows only what his crew hears or sees; in the debriefing and in the replay everything is
  there;
- with the God's-eye slide's interventions, `reazione_ia` also carries the events for the spectator: `messaggio_perso`,
  `localizza`, `cambio_saputo`, `attribuisce_*` and `ordine_*` (chapter F8 §2.7b);
- the plot for submarines (§2.8) writes in `reazione_ia` `ascolto_broadcast` at the start of the ascent,
  `dato_radio_usato` and `dato_radio_lasciato`, the latter with the reason: `scaduto`, `contatto`, `a_vuoto`, `script`.

### 2.17 The sandbox AI commander

In the sandbox, the AI's “slide” (`docs/19_sandbox.md` §5), the player's boat is commanded by an AI commander
(`missioni/include/missioni/comandante_ia.hpp`, `missioni/src/comandante_ia.cpp`). The game runs without a player
(`Missione::senza_giocatore`) and outside the career (`Missione::sandbox`). The commander thinks once per second and
commands only through the player's `Ordine`, which passes through the order log like the keys. Replay and game code
remain valid, and in the replay the commander is not needed: the recorded orders are enough.

**What it sees.** What the player sees, never the truth:
- the contacts as the chart shows them (`segni_contatti`, `barra_bersaglio`), with the class only if known;
- it deduces a contact's side from the known class, like the AI. A contact without a class is not hostile, except a
  weapon that is not its own;
- the boat's estimated position, with uncertain navigation;
- the weapons station, the mission objectives (`RegistroMissione::aree_obiettivi`) and the ROE received from the radio
  room. Without a radio room, weapons are free only in war.

**The tanks** (since 04/11/2026, `DanniSottomarini`). The commander has `giocatore = true` but has no Ctrl+E: it takes
the AI's rules. It attempts an emergency surface after flooding (above 150 m, 30-70% of cases), after 5 minutes of fire
or smoke, and when it is heavy on the bottom. With the tanks exhausted the violent surfacing also applies (chapter B3),
and once surfaced damaged it goes at 3 knots at most. The log does not mark as a contact the decoy it has just
launched.

**Its TMA in the objectives.** At every observable solution it calls `Missione::stima_tma_giocatore`, like the
player's MATE: it counts for the `rotta_stimata` objectives with `da_tma`. In S20 this is not enough: without a plan it
does not run TMA on the SSBN (§7).

**Conduct** (`ComandanteIa::passo`; numbers **GAME ESTIMATE** from dossier 02 §5):
- **objective**: the first primary one with an area; the classes to look for from the first sink, hit or detect
  objective. At start-up depth 120 m, array streamed on the 688, and the order to arm the tubes loaded with torpedoes;
- **transit** toward the area at 8 knots, until 3 km from the center or half the radius;
- **patrol** with sprint and drift: 300 s at 14 knots and 900 s at 5, on the four sides of an 8 km square around the
  area or the starting point;
- **TMA** on the chosen target (hostile, weapons free, the objective's classes first): one bearing every 20 s and one
  solution per minute with `risolvi_tma` (σ 1.5°). The legs with `ManovreTma` follow the doctrine of the boat's navy
  and class (`Missione::dottrina_tma_ia`, `interazioni.toml [tma]`), like the AI submarines (§2.5). The options level
  (`OpzioniComandante::livello`) decides how many bearings are needed before trusting the solution
  (`rilevamenti_minimi`): recruit 18, average 12, expert 8. It is the level chosen in the settings for the boat's side:
  the Pact if it flies the Pact flag (`flag & 0x10`, the Alfa), otherwise NATO (`app/main.cpp`, where the commander is
  created); with “FROM MISSION” it is average. The same level gives the wire doctrine. After 5 minutes or two legs without
  a solution, an active ping at most every 2 minutes for range;
- **attack** with the solution (valid 2 minutes) or with the position: closing at 12 knots to 15 km, then designation,
  course, enable run `max(500 m, 0,7 · d)`, search depth (its own on a submarine, 15 m on a ship) and launch. At most
  two torpedoes per target, 120 s apart;
- **wire guidance** of its torpedoes with the AI doctrine for its level (`GuidaFiloIa`, `Missione::dottrina_filo_ia`,
  §2.13), with the player's wire commands (`comando_filo`, `taglia_filo`, `spegni_siluro`). While guiding it stays
  under 12 knots and turns with 5° of rudder (`BARRA_FILO_DEG`), so that the wire holds;
- **reload** of the empty tubes from the racks, with realistic reloading (chapter D5), and arming of all the loaded
  tubes;
- **missiles** (Harpoon, TASM) on the ships whose position it has, between 15 km (below that, torpedoes) and 100 km
  (`PORTATA_MISSILE_M`), from periscope depth;
- **mines** with the `minare` objective (phase `mine`): it goes to 12 km from the field and launches the Mk 67 mines from
  the tubes, one per minute, with course and run fanned out over the objective's circle (`CORSA_MINA_M`), and reloads
  the tubes. As long as it has mines to lay it does not attack; defense remains;
- **defense** against a new weapon that is not its own: for 180 s at flank speed toward the opposite side, depth
  ±60 m, a decoy from the tube if one is armed, the self-propelled decoy too, launched abeam of the threat;
- **radio** (phase `radio`): the contact report (`radio_trasmetti`) on the first hostile of the objective or a
  recognized hostile submarine, at periscope depth with the antenna, at most every 10 minutes (`RAPPORTO_OGNI_S`); and
  listening to the broadcast at the radio room's windows (chapter C11), at most every 1,800 s (`ASCOLTO_OGNI_S`), but
  not during TMA or an attack. The AI submarines come up with the same interval and the same restrictions (§2.8); it,
  however, receives from the radio room, and they from the forces' channel;
- **fix** at periscope depth at 4 knots, with the antenna, when the estimate's sigma exceeds 1 nm: the most precise
  one without emissions;
- **withdrawal** toward the starting point at 0.7 of flank speed, if hit or out of torpedoes with an objective to sink.

Without an area in the objective the commander patrols on the spot; in the original missions it instead follows the
briefing plan (`data/motore/sandbox_originali.toml`, chapter F8 §2.8). It is deterministic from the seed. The phases
(transit, patrol, TMA, attack, defense, fix, withdrawal, radio, mines) go to the log (event `comandante_ia`: phase,
reason, target, known) and to the panel, as “AI CAPTAIN: phase - reason”. In TORPEX (SCENE1A) it patrols, runs TMA
at 5 minutes, attacks at 10 and fires three times; the outcome is 5, because in 15 minutes it does not sink all three
Forrest Shermans (`docs/19`, Status).

**Per-side settings** (`Missione::RegolazioniParte`), for NATO, Pact and neutrals:
- **level** (recruit, regular, expert, or the mission's): sonar operators and wire doctrine of all the side's AI units
  (`esperienza_di_ia`). It wins over the career opponent and over the `sonarista` key;
- **starting alert** (A0-A3): that of the side's force and formations. It wins over the situation's minimum only at
  the start, so a force at A0 in war is a force taken by surprise; afterwards it rises and decays as always (§2.6);
- **loadout by class and year**: the AI already has it; the commander's boat takes `SalaSiluri::carico_standard()`;
- **ROE per category** (`Missione::roe_parte`): they also apply to gunnery (chapter E4) and to airborne ASW
  (chapter E5). With weapons free the guns fire as in war and the aircraft drops; with weapons held, no fire, not even
  warning shots, and the aircraft hunts without dropping.

The 30-character sandbox code (`app/codice_partita`, by the main session) holds the game code and the slide's
settings: situation, ROE, AI level, starting alert and loadout per side, duration in quarter hours, stop at the
outcome, weather and navigation, the app's six AI switches (forces, defense, weapons, reactions, AI ESM, AI sonar
operators; `app/regolazioni_sandbox.hpp`).

### 2.18 The comparison switches

Every piece can be switched off, before the first step, for the calibration comparisons (`missioni/missione.hpp`). In
the sandbox `Missione::interruttori_ia` sets them all together (`InterruttoriIa`: forces, defense, weapons, reactions,
ESM, sonar operators, evasion, mobile decoys).

| Switch | What it switches off | What it drags along |
|---|---|---|
| `usa_forze` | alert, situation per pair, provocations, AI ROE, messages, zones | defense and reactions, which run only with the forces; not the AI's weapons and uncertain navigation: they start anyway, each with its own switch |
| `usa_difesa` | evasion and decoys outside the air hunt, ships moving away, transient and return fire, withdrawal of the unit hit, collision avoidance | — |
| `usa_armi_ia` | loadout, choice, tubes, TMA legs, wire | reactions, peace and return fire |
| `usa_reazioni` | reactions by situation, trailing, “got you”, moving away from the ping in peacetime, INCSEA | — |
| `usa_sonaristi_ia` | the AI's sonar operators and the soundscape for the AI | the solid track and the duration no longer wait for the report |
| `usa_esm_ia` | the ESM of AI units | — |
| `usa_evasione` | every evasive maneuver of the AI submarines | the decoys too, which start from evasion |
| `usa_esche_mobili` | the AI's MG-74 decoys | — |
| `usa_crazy_ivan` | the Crazy Ivan | — |
| `usa_asw` | airborne ASW | evasion and decoys |
| `usa_navigazione` | switches on (off by default) the uncertain navigation of the player and of the AI submarines | — |
| `usa_quadro_sottomarini` | reception and reports at antenna depth, location of the reporting unit, ascent at the windows, the hunt on the datum, the spy in the channel (§2.8) | the previous rules remain: mast or 20 m, no location, spy at any depth. It switches on only with the AI's weapons and outside the originals; it is not among the `InterruttoriIa` nor among the sandbox toggles |

Reactions and peace run only with forces and weapons on and outside the original missions. Defense runs only with the
forces.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Symmetry principle, picture per unit | roadmap 31; dossier 24 §8.0 | design decision |
| Per-pair fluctuation τ 300 s, σ 4 dB | dossier 02 §1.6 | medium |
| Solid track and classification after the report | scene fix, `docs/18` 27/10 | design decision |
| Sonar operator profiles | dossier 09 §3.9 | **GAME ESTIMATE** |
| AI TMA, observability | dossier 02 §5.1 (Ekelund) | high for the principle |
| TMA step (20 s, 60 s, 0.3°) | runtime | **ESTIMATE** |
| TMA legs, bow offsets, speeds | dossier 02 §5.1 [WMS] [Hervey]; 24 §3.3 | medium (NATO), low (VMF) |
| Alert levels, events, false contacts × 1-3 | dossier 24 §7.1-7.2, §8.1 [FLEETEX 83, Korshun] | low |
| Alert decay 45 min, formation radius 20 km | dossier 24 §8.1 (30-60 min) | **ESTIMATE** |
| Message channels, delays and losses | dossier 24 §8.2, §4.5; Be-12 [ART-Be12] | medium |
| Ellipse r0 + u·t, r0, speeds, threshold; broadcast 10-15 min | dossier 24 §8.2, 17 §5.2, 10 §0 | **ESTIMATE**, low |
| Plot for submarines: antenna depth, no wire, no ascent in peacetime, spy in the channel, old datum up to 30 km, no torpedo on the datum, originals excluded | the user's decisions of 05/11/2026 (`tools/re/prove/quadro_radio/proposta.md` §6) | design decision |
| Message copy 80 s; ascent 0.25 m/s | measured in game: 78 s on the player (S5, seed 1), ascent from 100 m | high for the game |
| Windows 1,800 and 3,600 s at A3, lead 120 s, return 5 s, give-up 900 s, 60 s after the script, 2 km from the point | AI commander for the 1,800 s; the rest runtime | **ESTIMATE** |
| By experience: postponement ranges, speed at depth and to the datum | runtime | **ESTIMATE** |
| Zones 15/30/5 nm, friendly fire 0.05 and 0.15 | dossier 24 §8.3 [WP-Dorado], 17 §5.4 | low |
| Neutrals at A3 P 0.3 | dossier 24 §4.6, §8.7 (Falklands) | medium |
| Reactions by situation and role | dossier 24 §8.4 [CIA-REG86] | **GAME ESTIMATE** |
| Trailing, “got you” ping | dossier 24 §8.5, §4.2-4.3; dossier 03 §C4 | medium |
| INCSEA 1,000 yd | 1972 agreement; dossier 24 §8.5 | high |
| Snap shot P 0.5 within 20 km | dossier 24 §8.6 | **ESTIMATE** |
| Evasion and bottoming | dossier 17 §6.7, §8.3, §9 (San Luis) | **ESTIMATE** on the doctrine |
| AI decoys (4 ADC every 45 s, 2 MG-74 every 120 s) | dossier 05 §5.1-5.3, §7 | **ESTIMATE** |
| Ships away from the torpedo 3-5 min, withdrawal 20 min | runtime, like ships that are hit | **GAME ESTIMATE** |
| Collision avoidance 1,000 m, CPA 150 m, 40 m | dossier 16 §4.3 | **ESTIMATE** |
| AI loadouts by class | dossier 01 §2, 14 §1.4 | medium; compositions **ESTIMATE** |
| AI reload 300 s, unknown range 8 km, RTE 2,000 m | runtime | **ESTIMATE** |
| Wire guidance by experience | dossier 02 §6.2, §6.4 [Mk48] | low, **ESTIMATE** |
| AI fix every 30 min | runtime; dossier 06 §2, §6 | **ESTIMATE** |
| AI commander (speeds, depths, times) | dossier 02 §5 | **GAME ESTIMATE** |
| Bottom-following pilot, clearance 25 feet | `sensori_e_navigazione.md` §9.3; EMODnet, ETOPO | high; margins **ESTIMATE** |
| Diesel boats' battery | Jane's, open sources; dossier 23 E02 | **ESTIMATE** |
| Crazy Ivan | dossier 03 §C4, 02 §7.2 | medium |

## 4. Classic and Enhanced

**In the Classic** the AI is the 1989 one, identical: the survey of the 110 games does not change.
- The units are driven by the VM scripts (118 opcodes, three scripts per unit: on arrival, on target, on loss). There
  is no group doctrine: coordination goes through scene variables and contact marking; the helicopter goes where a
  friendly ship has been hit (`docs/originale/comportamenti_ia.md`). The details are in chapter A3.
- Detection is the VM's (`Missione::valuta`; `docs/originale/sensori_e_navigazione.md` §3): passive only in the bow
  sector (±30°, ±90° with the array), additive range per axis up to 20 nm, thermoclines, acoustic events; ships' and
  aircraft's radar and ESM against periscope and antenna. A solid track gives the **true position**.
- The editor's rule library also runs in the Classic. The Enhanced functions answer like this: `m688.allerta`,
  `m688.armi_libere` and `m688.armi_rimaste` return nil, `m688.situazione` and `m688.in_zona_amica` false,
  `m688.soluzione` the solid track. The paranoia and the mission constant `ARMI` apply (0 peace, 1 crisis: the AI
  fires only after a launch by the player, 2 war). The exception is the ships' salvo cadence (one every 20 passes),
  which applies at both levels; in the 22 originals nothing changes.
- The bottom-following pilot applies at both levels: the Classic has the real bottom (chapter C12 §4). In 1989 ships
  sailed over land.

**Only in the Enhanced**, with the simulation rule: per-pair acoustics, the AI's sonar operator and TMA, ESM, radar and
sighting among all units, alert, per-pair situation and ROE, messages and zones, radio plot, defense and decoys,
loadout and wire, reactions and peace, dead reckoning, diesel boats' battery, Crazy Ivan, the AI's log, AI commander.

**The original missions in the Enhanced** (without an `editor` block, `armi_ia_->originale`) keep their scripts and
their timing: no TMA legs, no reactions, no trailing, no “got you” and no INCSEA, no submarine coming up for the
broadcast or going to the radio datum (§2.8). What applies: perception with the sonar operator, alert, situation and
ROE, messages and zones, defense with return fire, loadout with weapon choice and the wire. Without torpedoes in the
tubes, a launch by an original's script is lost too. At the instant the script gives an order, the script wins.

## 5. How it shows in the game

- **Volume 1, chapter 8** (“The enemy”): §8.1 what the AI knows and how it moves, §8.2 airborne ASW, §8.3 gunnery,
  §8.5 collisions; §8.6 announces the interactions between AI units, which are now in the game (§2.6-2.13 of this
  chapter).
- **Chapter 3 §3.5**: the boat's sonar operator, the same module as the AI's sonar operators.
- **Chapter 4**: §4.5 ESM (the AI's radars), §4.6 the boat's radar, which the AI intercepts (messages 458 “Radar on:
  we can be intercepted” and 459 “Radar off”), §4.7 the radio room, where the force's contact reports arrive as
  intelligence contacts (sensor “force”).
- **Chapter 5**: the player's TMA, the same mathematics as the AI's.
- **At the sonar**: message 312 “We're being pinged” for an enemy ping; the distant pings of a unit holding another
  submarine down; the decoys and explosions of a battle between AI units.
- **Chapter 10 §10.2 and §10.4**: debriefing and replay show all the AI's events, known or not, with the mini
  postcards (chapter F1); the replay's truth view finds them with Tab (chapter F5).
- **Chapter 11 §11.2**: in the editor the paranoia of the mission and of the units, the situation, the rules `R_nave`,
  `R_sottomarino`, `R_pedina`, `R_aereo`, `R_vigila`, the havens “from the radio”, the key `incsea`.
- **The sandbox** (key V, by the main session): the per-side settings, the switches, the AI commander and its phases
  in the panel.
- **Test scenes** S1-S7: `--cartella-missioni data/missioni/prove`; they are not in the menu.

## 6. Calibration and tests

**Scenes S1-S7** of dossier 24 §8.9 are test missions (`data/missioni/prove/PROVA_S*.lua`, written by
`engine/strumenti/scene_interazioni.cpp`). `scene_interazioni --semi 3` plays them with the player stationary and
writes who sees whom, the weapons in the water and the units hit (`tools/scene_interazioni_riassunto.txt`). The summary
counts only the contacts the AI can use, like `scoperta_ia`. The state as of 06/11/2026, over three seeds, with the
scene's date and with the player stationary (S5 is from 27/10):

| Scene | Dossier expectation | Today |
|---|---|---|
| S1 KPUG and allied SSN (crisis) | the KPUG holds the Sturgeon within a few minutes | KPUG on the Sturgeon at 120-200 s; nobody fires |
| S1G (war) | attack after the PROBSUB, 15-25 min | first weapon in the water at 790 s in all three seeds, hit at 1,010-5,470 s; the test asks for the first launch between 780 and 1,560 s, and **passes** |
| S2 trailing (peace) | the P-3 gets the Victor within the hour | the P-3 at 57-62 min; in peacetime nobody fires |
| S3A bastion, from the Alfa | someone finds the intruder within 90 min | the first of the KPUG at 250 s; **passes** |
| S4 two friendly SSNs | the Trafalgar hears on the boundary and does not fire | hears the 688 at 150-560 s, solid at 590-1,040 s; the Victor solid at 30 min; fires on the Victor at 88-108 min, never on the 688 |
| S5 convoy | the escorts search before being hit | tanker hit at 310-510 s; **passes** |
| S6 SSBN sortie | found only after the spy ship | the Los Angeles has the Typhoon at 6,910 s in one seed, never in the other two in 2 hours |
| S7 carrier, crisis → war | the Victor does not fire without copying the order | the Kara fires at 60 min; the Victor does not fire before copying; **passes** |

As of 27/10 the AI's detections of submarines went from 10-130 s (phase 2) to 70-330 s: the effect of the solid track
that waits for the sonar operator and of the TMA. Surface ships were still seen at 10-50 s.

**The recalibration after phase 4** (100 seeds per scene; `tools/taratura/risultati/fase4/`, LEGGIMI.md):
- the ASW scenes a6 stay within the noise of the 100 seeds, except the deep datum (detection from 0.76 to 0.89) and the
  pair of Be-12 aircraft. The pair had risen to 0.73 for two causes unrelated to the forces: 113 buoys laid and the MAD sweeping
  a fifth of the area on its own. With 32 buoys per aircraft and the MAD at 0.7 it went back to 0.63, AT-1 hits 0.22
  per launch, single aircraft 0.35 (chapter E5);
- **in the evening, with the new bottom loss** (`tools/taratura/risultati/fondo_2710/`): ASW detections rise on the
  shelf and the slope, where sand and rock reflect. The SH-60F on the datum goes to 0.85, the P-3C from SOSUS to 0.88,
  the Il-38 to 0.31, the Foxtrot to 0.90. The quiet “as in history” case is now played on the Porcupine abyssal plain
  (0.02 against 0.05 historical); on the Faroes slope (a6_3s) it is 0.39. The tables per scene are in chapter E5 §6;
- G7.3 (gunfire heard) drops from 0.91 to 0.75 because of the forces: war takes the ships to battle stations from the
  start, the Kara fires at 33 s and the Perry fires 37 rounds instead of 213. Without forces it goes back to 0.91
  (chapter E4);
- the SH-3Hs' Mk 46 torpedoes against an alerted Victor with decoys hit 0 times in 8 seeds in S7, even with defense off;
  without evasion they hit in 7 seeds out of 8. The deep-datum Victor gives 0.36 per launch, inside the dossier's band
  of 0.2-0.4. S7 is the worst case and stays that way;
- defect found and fixed: the defense and reaction generators did not have the mission seed.

**The automated tests:**
- `test/prove_percezione_ia.cpp` (`percezione dell'IA:` …): radar against the AI's antenna, the AI's ESM, lookouts
  against the AI's periscope, “from passive sonar the bearing and the TMA, not a position given away”, the player's
  radar intercepted, sonar operator who reports and then classifies, radar against ships, soundscape for the AI;
- `test/prove_sonarista.cpp`, `sonarista:` “the level and the seed of the AI's sonar operator”;
  `test/prove_sonarista_missione.cpp` (`sonarista missione:` …);
- `test/prove_forze.cpp` (`forze:` …): ROE in crisis and provocation, the weapon takes the formation to A3 and the
  force to the FLASH, `m688.situazione`, `attacca` with and without range, reports to the formation and to the force,
  friendly zones (including the drop forbidden inside the zone and allowed outside), the mission FLASH that raises the
  US alert and not the Soviet one, the IMMEDIATE that does not raise it, “the local party (M7) at war with the US and at
  peace with the USSR, until a script changes it”;
- again `test/prove_forze.cpp`, `quadro ai sottomarini:` …, 16 cases: at 100 m and at 15 m without a mast it does not
  receive, having come up 10 s before the cycle it does not copy, above 10 knots half the time, under the ice pack, the
  interference and the spy, the windows by situation and alert, a disturbed ascent, the postponement by experience, the
  hunt and its end, the old datum at A3, the report on an aircraft, no torpedo with the datum alone, originals and
  switch off with the same log. A seventeenth case, 200 seeds above 10 knots, is skipped by default (`--no-skip`, 785
  messages copied out of 1,600, 49.1%). Every rule was also broken on purpose: 34 faults out of 34 make the tests fail
  (`tools/re/prove/quadro_radio/`);
- again `test/prove_forze.cpp`, `rapporti dei sottomarini:` …, 8 cases: at antenna depth yes, at 15 m without a mast
  no; the transmission does not shift the forces' `caso`; the fix at the enemy theater with its error and delay, which
  is not enough for the hunt; the player of that side who receives it; the originals as before; several reports in the
  same minute counting as a single transmission (40 seeds, 11 fixes, never two in the same minute); the fix that
  reaches a P-3C at 150 km as a 65 km datum, and in 300 s the aircraft closes by 33 km. The 200-seed case is skipped by
  default (`--no-skip`): USSR 68 out of 200, US without ESM 4 out of 199, with ESM 41 out of 200. The rules were also
  broken on purpose, and the faults make the tests fail;
- `test/prove_difesa.cpp`: `difesa:` “the AI submarine evades and launches decoys on any torpedo, the ship moves away”,
  `difesa:` “without it, no evasion or decoy outside the air hunt”, `difesa:` “the submarine hit withdraws from the
  launcher”, `difesa:` “two submarines on a collision course, the AI changes depth and turns away”, `reazioni:` “an
  ally attacked in war, the ASW ship goes to the datum, the friendly submarine listens”, `pace:` “the ship trails the
  submarine it has classified, and two ships of different sides keep the 1,000 yd” (and an SH-60B hunting an escorted
  Alfa stays at 182 m within 1 nm of the Krivak, without the agreement it descends to 45.7 m), `pace:` “the player's
  trailing done by the script is a reazione_ia ‘pedina’”;
- `test/prove_manovre_tma.cpp` (`manovre tma:` …): doctrines, legs and bow offsets, observability with and without
  legs, solution and resumption, bottom, giving up and seed;
- `test/prove_armi_ia.cpp` (`armi dell'IA:` …): catalog, loadout of the year, weapon choice, wire guidance, decoys
  rejected; `test/prove_armi_ia_missione.cpp`: “the Victor fires the chosen torpedoes from its tubes; with the fifth
  launch the tubes are empty”, “with the bearing only the submarine runs the TMA legs, but not in the original
  missions”, “in the Classic no loadout”;
- `test/prove_siluro.cpp`, `siluro dell'IA:` “it is launched on the launcher's contact, not on the true position”;
- `test/prove_asw_missione.cpp`, `asw missione:` “the AI's Alfa evades the P-3C's hunt, and without evasion it does
  not”;
- `test/prove_artiglieria.cpp`: with `fra_navi` in war a Kara and a Perry shell each other;
- `test/prove_navigazione_missione.cpp`, `navigazione:` “the AI submarines too know where they are only by dead
  reckoning, and correct it when exposed”;
- `test/prove_comandante_ia.cpp`: `comandante IA:` “in TORPEX it changes phase, commands with the player's orders and
  finishes the mission”, `comandante IA:` “same seed same orders, and the recorded orders replay the game without
  him”;
- `test/prove_missioni.cpp`: `fondale:` “the AI keeps its clearance and goes around the coast, the player runs
  aground”, `fondale reale:` “the AI of the original scenes does not hit the bottom”;
- `test/prove_collisioni_missione.cpp`: the Crazy Ivan, the Foxtrot's battery;
- `test/prove_replay_schermo.cpp`: the AI's events in the timeline, the AI's detections not known to the player;
- `test/prove_interazioni_scene.cpp`: the scenes are read, rewritten identically and played on two seeds. The eight
  dossier expectations run only with `M688_PROVE_LUNGHE=1`: S5 and S7 pass, the other six are still “to be
  completed” (`doctest::may_fail`).

To diagnose a scene: `test/diag_scena_runtime.cpp`, off by default (`DIAG_SCENA`, `DIAG_UNITA`, `DIAG_SEME`,
`DIAG_S`).

**The plot for submarines in the scenes** (05/11/2026). The expectations were written before measuring and are not
rewritten (`tools/re/prove/quadro_radio/proposta.md` §4). Scene M4 (`PROVA_M4_QUADRO`) was made for this measurement:
a Victor 40 km from a convoy with a Perry. It stays among the test scenes, outside the ready-made slides.

**These measurements are of 15 October 1989, 0900 UTC.** At the time a scene started from the command line or from
code did not take the date from its file (fixed on 06/11/2026: `app/data_missione.hpp`, chapter C2 §2.1). Now M4 is in
June and S5 on 21 October. The rows below are from the measurements of 05/11. The games of S5, M4, M3 and S22 were
replayed on 06/11/2026, with the right date and the sonar at 300 km: the figures are in the second table and in
chapter T12 §5 and §10.

| Scene | Expected | Measured |
|---|---|---|
| M3 with the spy, 10 seeds | identical to before | identical byte for byte, 10/10 |
| S22, 12 seeds, at peace | same as the reference | same, 12/12; outcome 40 in 4 of 12 (05/11, superseded) |
| S5 without the spy, 10 seeds | 4-8 games diverge | **0**: identical to before. Within expectations ships 9, torpedo hits 20, launches 27, Victor sunk 2 |
| S5 with the spy, 10 seeds | first launch the same in at least 9, ships 8-12, Victor 2-6 | first launch the same 10/10, ships 9, Victor 2 |
| M4 A, no datum, 10 seeds | contact at most 2/10, launches in 0-2 | **no:** solid contact 10/10 at 83 s, launches in 3/10 |
| M4 B, with the spy, 10 seeds | contact at least 7/10, launches in at least 6 | **no:** identical to A, same fingerprint 10/10 |
| M4 C, Krivak reporting, 10 seeds | contact 3-7/10 | **no:** solid contact 10/10, launches in 1/10 |

`dato_radio_usato` does not appear in any of the 30 games of M4. These 30 predate the “one attempt per cycle” fix.
8 seeds redone (A 1, 2, 3, 5; C 2, 6, 7, 10): solid contact always at 83 s, datum never used, Victor firing in 2 of 8.
The events dropped from a maximum of 335 per game to 3 at most, one per Victor and per cycle. M3 and S22 have no ascents
and were not replayed after the fix; S5 only on seeds 1 and 2, with identical `.m688tr`. Survey of the Classic: 0
games out of 110. What it means for the rule is in §7. These measurements predate the 300 km grid and the lower
spectrum of civilian ships: today's numbers are below and in §7.

The same scenes replayed on 06/11/2026, 10 seeds:

| Scene | Replayed on 06/11 |
|---|---|
| S5 without the spy | ships 8, torpedo hits 15, launches 24, Victor sunk 5 |
| S5 with the spy | no divergence 10/10, first launch the same 10/10, ships 8, Victor 5 |
| M4 A | solid contact 10/10, first at 85-119 s, on the merchantman at 113-235 s; the Victor fires in 3/10 (seeds 2, 6, 7) |
| M4 B, with the spy | no divergence 10/10 |
| M4 C, with the Krivak | solid contact on the merchantman 10/10, at 101-275 s; the Victor fires in 3/10 (seeds 1, 2, 5) |
| M3 with the spy | P-500 90, hits 56, Perrys sunk 20 out of 20, first launch 62 s, 10/10 |
| S22 from hiding, 12 seeds | free 2 2 2 3 1 2 2 2 2 2 1 2, mean 1.92, outcome 40 in 1 of 12 |

`dato_radio_usato` has not been recounted over these 30 games of M4: the `QUADRO` rows do not come out of this series.
In the seeds played on 06/11 with the reporting rule (`tools/re/prove/quadro_radio/proposta.md` §9.9), M4 B, M4 C and
S5 with the spy have 0 games with the datum used.

## 7. Known limits and planned work

**Limits:**
- The AI commander does not achieve the S20 secondary objective “three courses”. Without a plan it does not run TMA on
  the SSBN; with a trailing plan tried by hand (seed 1, 2 hours) it chases the escorting Victor on a contact that comes
  and goes, and does not reach an observable solution.
- The AI commander trusts the TMA solution and does not check the true range: it fires the Mk 48 when the solution puts
  the target within 15 km, even if the target is much farther away. Over 10 seeds: M3, in 5 seeds, at 103-109 km
  between 546 and 2,433 s, 0 hits out of 12; M4, in 1 seed, at 100-101 km, 0 out of 2. It concerns only the slide: the
  AI's weapons check the range, and in a human game the commander is not there.
- The levels are not separate modules: doctrine is in the data, the mission in the scripts, and there is no planner
  that chooses a unit's objectives. The scripts do that.
- S1G, the first attack is early compared with the dossier: `PRIMO_ATTACCO_S` is 780 s, that is, 13 minutes against
  the dossier's 15. It stays that way: changing it would change the games.
- S1G, the hit comes late and not in the same way in all seeds: the first weapon is in the water at 790 s, but the
  Sturgeon is hit at 1,010 s in one seed and at 4,510 and 5,470 s in the others. Why the torpedoes miss has not been
  investigated, by decision.
- S6: with the new sonar the Typhoon becomes solid late: 6,910 s in one seed, never in the other two within the
  scene's 2 hours. The dossier expects it to be found after the spy ship's message; the test only checks that it is
  not found before 30 minutes, and passes.
- The AI's detections of surface ships remain quick (10-50 s in the scenes) and the LA in S6 hears the Typhoon on the
  surface at 61 km with 15-23 dB of excess: this is propagation and source level, to be looked at with the acoustics
  (chapter C2).
- At peace between the two main sides a hostile act does not change the situation and makes nobody react.
- A reaction to a launch starts only if the target already has contact on the weapon; otherwise it comes with the hit.
- Trailing with the position uses the target's true speed, not the estimated one (estimation between two positions does
  not exist yet), and picks the nearest target by true range.
- A diesel boat decides whether it is “being hunted” by checking whether a hostile unit has its position: information
  the boat does not have.
- The AI's decoys do not come from the loadout: every submarine has 4 decoys on the ADC Mk 2 model and Soviet nuclear
  boats 2 MG-74.
- The AI's reload takes 300 s for all classes, without noise or silence on board (chapter D5).
- The 650 mm tubes are empty: the 65-76 is not in the catalog. From the 533 mm tubes the AI fires torpedoes and, in
  Western SSNs, the Harpoon (§2.13.1); ships and Soviet missile boats fire their anti-ship missiles without a script.
- For torpedoes and guns the AI's ROE in war do not distinguish military and civilian: the Oscar in SCENE9C fires
  Type 53 torpedoes at freighters. The AI's missiles do (§2.13.1), and so do the sandbox's ROE per category.
- The decay of a formation's alert does not go into the log.
- The original's contact pool (300 records for all units) applies in the Enhanced too: with many units it can fill up.
  That is why the AI's soundscape does not create contacts.
- ASW aircraft almost never find a quiet submarine: this is consistent with the calibration of the Il-38 and the P-3C,
  but in S3A nobody finds the intruder in two hours. The Il-38 on the 18 km datum discards its detections as false
  alarms.

**The plot for submarines (§2.8): the rule is tested, but little of it shows in play.** The games below were all of
15 October 1989, the library ones too, not of the mission date (§6): P3 replayed them with the right date (06/11/2026,
`tools/re/prove/quadro_radio/proposta.md` §9.9). Where a figure is still from October, the row says so.
- **The datum is rarely used.** In 18 measured games (I02, I05, I06, I07, S03, S07, S08, S11, S15, 2 seeds each, played
  to the written duration or to the outcome) the listening ascents are 10 below A2 and 41 from A2 up, the groups of
  copies 27, but the datum was used **once in 18 games**: I07 seed 1, at 13,923 s, and it ends at 14,393 s with no
  launches. Launches on the datum alone are 0; the player was sunk once. Of these 18, T12 replayed S03 and I07 seed 1:
  same outcome (40 at 9,380 s, 21 at 14,400 s). The copies with data on hostile units, among the US and USSR boats, in
  the October games were 7 groups: three in I07 seed 1, the others in I02, S03 and S15. They have not been recounted
  with the right date.
- **Why it is used so little.** The solid contact with bearing only and the locked target block the datum, even without
  a position (§2.8): the lock covers a whole cycle in 21 cycles out of 41 in M4 (8 games) and in 10 out of 11 in S5
  (3 games). In the missions the main brake is something else: the reports on hostile units are few (those 7 groups,
  and only I02 seed 2 had a contact with bearing only), and in crisis weapons are not free. These are readings of the
  traces of 05/11, partly estimated, not a measurement with the rule changed. The block with bearing only remains, by
  the user's choice: it is a limitation.
- **The comparison with the plot switched off only goes up to 7,200 s,** and these games are still of 15 October: there
  are no new numbers. Up to that point no game clearly got worse: 16 outcomes out of 18 coincide, and the two of S07
  change, where the player is sunk once in two in both cases, but in different seeds. Beyond that point I06, I07, S03,
  S07 and S15 have no comparison, and the judgment rests on losses, outcomes and launches: no new loss, all at time
  expired except S07 seed 2, already sunk at 3,888 s. The AI's launches in I07 seed 1 go from 0 to 2, not from the boat
  that uses the datum. Two seeds are not enough to say more.
- **M4 does not measure the hunt on the datum.** The Victor hears the convoy on its own: in the scene, at 40 km, the
  first solid contact comes at 85-119 s, and on the merchantman at 113-235 s (10 seeds). In runs of 3,000 s at bearing
  90°, in June, over 3 seeds: at 99 km solid on the tanker at 264-432 s and on the merchantman at 840-1,650 s, with
  losses of contact; at 130 km on the tanker in 3 seeds, on the merchantman in 1. The rule steers only a boat that has
  no contact of its own, at any range: where a submarine hears noisy ships, even very far away, the radio datum does not
  trigger. The scene stays as it is: the hunt is proven by the tests (§6).
- **In S5 the Victor never comes up.** The locked target stops it: this is the written rule, not a defect, but it is
  stricter than estimated, because `agganciato` stays on even with contacts at 30 km. At A3, moreover, the first window
  comes after 3,600 s. With and without the spy the games are the same as before. The reason is a reading of 05/11, not
  remeasured; on 06/11 the spy changes none of the 10 games.
- **One attempt per cycle.** An ascent cut short by something else loses that cycle. Before, it restarted after 2 s, up
  to 335 events per game.
- **Not measured:** how many ascents actually reach antenna depth, beyond copies and cut-offs. The extra reports of the
  Victors, measured before the fix, are few: 3 in 10 games of M4 A, 3 in 10 of M4 C, out of 150-180 reports per game;
  25 in seed 7 of S5 alone, with the game identical.
- **Under the ice pack** the AI does not reach antenna depth anyway: the engine keeps it at about 22 m, and the guard
  counts for little.

**A delayed copy for a single unit does not exist.** The situation applies to the whole side: at war the Victor in S7
too has weapons free. The scene keeps it from firing with a behavior that does not shoot (`R_pedina_vicino`) until the
copy at 75 minutes. Over six seeds at 7,200 s the Kara fires at 3,600-3,610 s in all of them; the Victor makes no
launch before the copy, then at 6,510 s in seed 2 and at 6,230 s in seed 6, never in the other four.

**The submarines' reports (§2.8), measured on 06/11/2026** over the 18 earlier games
(`tools/re/prove/quadro_radio/proposta.md` §9.9 and §9.10):
- **The reports** go from 29 to 22, all with the mast: those at 20 m without a mast were 9, and they are gone.
- **The transmissions** yielded no fix: 0 out of 3 for the USSR, 0 out of 13 for the others, and no contact to the
  player. In S5, seeds 4 and 9, 8 fixes per game out of 23 and 27 transmissions, almost all arriving after the end of
  the 7,200 s.
- **Limitation: the fix → ASW aircraft branch** works and is tested on a purpose-built scene, with a single seed and in
  peacetime. How often it starts in a game and what it yields are not measured: in the 30 games measured no fix sent an
  aircraft (0 `datum` rows).
- **The reports still draw from the forces' `caso`** for loss and delay, as before. Removing one report reshuffles the
  rest: in S03 seed 1 the Foxtrot surfaces at t = 9,380 (outcome 40) instead of reaching time expired. It is not the
  rule: with a separate `caso` the two rules give the same state, second by second, in 4 seeds out of 4. Over 10 seeds
  outcome 40 comes up once on each side.

**Asymmetries that remain with the player, on the radio:**
- **the floating wire and ELF: the AI does not have them,** neither the boats nor the AI commander. He receives down to
  120 m, the AI boat never at depth. It is the user's choice (06/11/2026). The reason is that the datum would not be
  used: with the wire, in the 18 measured games, the extra radio data used would be 0, because at A3 a datum counts
  only with the ellipse under 10 km, that is, for about 790 s on a submarine, and at the broadcast cycle it is almost
  always older. The wire would instead remove about 30 ascents, and with them the masts to be detected: in I02, I05,
  I06, I07, S03 and S07 the listening ascent is the only exposure. It can be reopened by changing the datum rule at A3,
  after the final verification;
- the same age gives the player an ellipse of 10 knots and the AI one of 20 or 30: the AI is more cautious;
- for the AI the first cycle is aligned with time, for the player it goes on the air at once: on average half a cycle
  more;
- the “radio warning” FLASH reaches the alert of submarines at depth too (**ESTIMATE**);
- ROE and false order arrive at any instant at depth, not at the cycle;
- the player does not receive the spy's data;
- the AI does not isolate a compartment and does not change repair priorities: it is a written limit to symmetry, by
  the user's choice (06/11/2026). The measurements are in B3 §7.

**Planned** (`docs/18_interazioni_ia.md`, `docs/19_sandbox.md`):
Sandbox V3 has been closed since 28/10/2026: the table for the originals (`data/motore/sandbox_originali.toml`) and the
multi-seed series (`serie_sandbox`, `--serie FILE`) are there (chapter F8).

## 8. References

- **Code, mission:** `missioni/src/missione.cpp` (`passo_sensori`, `valuta`, `ascolta_con_acustica`,
  `impulso_sonar_enhanced`, `intercetta_impulso`, `passo_elettronica`, `radar_contro`, `passo_paesaggio`,
  `navigazione`, `pilota`, `colloca`, `evita_secche`, `nuovo_siluro`, `avanza`), `missione_sonarista.cpp`,
  `missione_forze.cpp`, `missione_reazioni.cpp`, `missione_difesa.cpp`, `missione_armi_ia.cpp`,
  `missione_navigazione.cpp`, `missione_diesel.cpp`, `missione_asw.cpp` (`stimola_evasione`, `lancia_esca_ia`,
  `passo_evasione`), `missione_periscopi.cpp`, `missione_collisioni.cpp`, `comandante_ia.cpp`,
  `scenario_missione.cpp` (rule library), `danni_missione.cpp`; `missioni/missione.hpp`,
  `missioni/forze_missione.hpp`, `missioni/armi_ia_missione.hpp`, `missioni/comandante_ia.hpp`,
  `missioni/registro_missione.hpp`.
- **Code, core:** `nucleo/tma_ia.hpp`, `nucleo/manovre_tma.hpp`, `nucleo/armi_ia.hpp`, `nucleo/evasione.hpp`,
  `nucleo/sonarista.hpp`, `nucleo/rotte.hpp`, `nucleo/tma.hpp`, `nucleo/navigazione.hpp`.
- **App:** `app/regolazioni_sandbox.hpp` (the sandbox).
- **Data:** `data/motore/interazioni.toml` (from `tools/pipeline/interazioni.py` and `interazioni_forze.py`),
  `data/motore/carico.toml`, `data/motore/siluri.toml` (decoys), `data/motore/navigazione.toml`; scenes in
  `data/missioni/prove/`.
- **Tools:** `engine/strumenti/scene_interazioni.cpp`, `tools/scene_interazioni_riassunto.txt`,
  `engine/strumenti/taratura.cpp`, `tools/taratura/risultati/fase4/`.
- **Research:** dossier 24 (all of it, in particular §4, §7, §8), dossier 02 §5.1, §6.2-6.4, §7; dossier 17 §5-9;
  dossier 16 §4.3; dossier 09 §3.9; dossier 05 §5 and §7; dossier 03 §C4; dossier 01 §2 and 14 §1.
- **Project:** `docs/18_interazioni_ia.md` (plan and status of phases 1-5), `docs/19_sandbox.md`, `docs/00_ROADMAP.md`
  (entries 31 and 32, phase 4), `docs/04_vm_missioni.md`, `docs/originale/comportamenti_ia.md`,
  `docs/originale/sensori_e_navigazione.md`; shared notes ia-fase3-contratto.md, ia-fase4-contratto.md,
  sandbox-v1-runtime-contratto.md, navigazione-aggancio-contratto.md.
- **Related chapters:** A3, B1, C1, C2, C5, C9, C10, C11, C12, C13, D1, D2, D4, D5, E3, E4, E5, E7, F1, F5, F8.
