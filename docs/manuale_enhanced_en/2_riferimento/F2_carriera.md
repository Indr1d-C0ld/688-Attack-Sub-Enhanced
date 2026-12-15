# F2. Career

*Author: disassembler. Review of 29/10/2026 (career realism). Status: reviewed (editor: kit).*

## 1. What it is for

It gives the missions a sequel. Every mission has a **score**, and the score makes the career: the qualifications, the
selection boards that promote you or pass you over, the decorations, and the disciplinary actions when things go wrong
(a neutral hit, a boat lost, a straying into foreign waters). The career is deterministic: no dice, the same games
give the same career. The two navies have their own ranks, their own selection boards and their own medals.

## 2. The model

The code is in `nucleo/carriera.hpp` (score, career, decorations) and `nucleo/fascicolo.hpp` (the saved service
record); the adapter from the mission is `missioni/carriera_missione.hpp`. The data are in `data/motore/carriera.toml`,
from `tools/pipeline/carriera.py`.

### 2.1 The mission score

```
P = max(0, (R + C + S + O + E + D + V) × M)
```

| Item | Maximum | How it is computed |
|---|---|---|
| R success | 400 | the mission objectives |
| C completeness | 150 | objectives (0.5), correct classifications (0.3), radio reports (0.2) |
| S stealth | 150 | `150 · max(0, 1 − exposure / 100)` |
| O orders | 100 | `100 · (0.6 · orders carried out + 0.4 · broadcasts copied)` − 30 per violation of the rules of engagement (ROE) − 50 per firing without orders − 30 per entry into territorial waters |
| E efficiency | 100 | `100 · (0.7 · hits / launches + 0.3 · (1 − deviation from standard load))` − 10 per inconsistent weapon; with no launches the hits part is worth 0.7 |
| D damage | down to −300 | −150 × hull damage, −20 per wounded, −50 per dead, −10 per weapon lost; −300 with the boat lost |
| V violations | down to −200 | −150 per neutral hit, −200 per friendly, −100 per firing without orders, −50 per prohibited area, −150 for the incident in territorial waters; below −400 the mission is disqualified (P = 0) |

**Exposure** adds up whatever gave the boat away: ping 5, fix 25, sighting 20, ESM intercept 15, transient 2, buoy 10.
Since 31/10/2026 the lights too: 10 every time the boat turns on its lights on the surface at night
(`luci_accese_notte`, `Missione::conti_giocatore`), in crisis and in war. In peace the lights are the rule (COLREG)
and carry no weight. At 100, stealth is worth zero.

The **multiplier**:

```
M = situazione × avversario × realismo × (1 + pericolo)
```

- situation (`situazione`): peace 1, crisis 1.3, war 1.6;
- opponent (`avversario`): unprepared 0.8, regular 1, veteran 1.25, elite 1.5. The lower of the one declared by the
  mission and the one computed from the hostile units (`minaccia_calcolata`) applies;
- realism (`realismo`): between 0.5 and 1, from the game's aids (`realismo_partita` in app/main.cpp; docs/26 §1). It
  starts at 1 and each aid takes off its weight:
  - exact navigation, with no uncertain position: −0.10; if navigation is uncertain, the “1990+” GPS: −0.05;
  - easy ASW difficulty, with the rangefinder aid: −0.10;
  - contact truth (V) switched on at least once: −0.05;
  - wakes of all units: −0.05;
  - expert sonar operator: −0.05;
  - LOFAR colored by bearing (RIL, modern sonar): −0.05, only if the player has looked at the LOFAR with RIL on
    (`InterfacciaMissione::ril_visto`); on by default does not count, if the station was never opened;
  - no acoustic variations: −0.05.

  The harder options do not raise it above 1, and the Classic stays at 1. The patrol report shows the whole chain,
  factor by factor (“exact sum × situation × opponent × realism × danger = total”), and below it the aids switched on
  with their weight, or “FULL REALISM: NO AIDS ON” if there are none (`app/esito.cpp`);
- danger (`pericolo`): up to +25%, the highest of a torpedo passing within 5 km, half an hour in contact with ASW and a
  margin from crush depth under 20%.

With the score comes a **grade** in words, with the strongest and the weakest item:

<!-- generato: giudizi_carriera -->
| From points | Rating |
|---|---|
| 850 | outstanding |
| 600 | excellent |
| 400 | good |
| 250 | satisfactory |
| 150 | marginal |
| 0 | unsatisfactory |
<!-- fine: giudizi_carriera -->

**Foreign territorial waters** (UNCLOS art. 20), declared by the mission, in peace and in crisis:
- every entry takes 30 off orders, like an ROE violation;
- getting detected inside (sighted, a fix, a ping, the warning or the fire of ships) is a diplomatic incident: −150 to
  violations, and a letter of reprimand (USN) or a censure (VMF) with promotions frozen;
- in special operations the entry is the order: detection is worth −75, with no reprimand; in war, nothing.

The example is S-363, the “U-137” that ran aground off Karlskrona in 1981.

### 2.2 The phases and the selection boards

The career (`Carriera::chiudi_missione`) proceeds in compressed phases, from the lowest rank to command: from Ensign
for the US Navy, from lejtenant for the VMF. Or the **short career**: you start as Commander or kapitan 2-go ranga with
a prefilled service record (`Carriera::nuovo`).

<!-- generato: fasi_carriera -->
| Navy | Rank | Billet | Missions | Exit | Average in zone / below zone (points) |
|---|---|---|---|---|---|
| US Navy | Ensign (ENS) | school and prototype | 2 | after the missions | — |
| US Navy | Lieutenant (junior grade) (LTJG) | officer of the deck under instruction | 3 | with qualification (dolphins) | average at least 150 |
| US Navy | Lieutenant (LT) | officer of the deck | 4 | with the board | 250 / 400 |
| US Navy | Lieutenant Commander (LCDR) | executive officer | 4 | with the board (command) | 300 / 450 |
| US Navy | Commander (CDR) | commanding officer | 10 | with the board | 400 / 550 |
| US Navy | Captain (CAPT) | squadron commander | — | end of career | — |
| Soviet Navy (VMF) | Lieutenant (л-т) | torpedo group commander | 1 | after the missions | — |
| Soviet Navy (VMF) | Senior Lieutenant (ст. л-т) | BCh-3 department head | 2 | with qualification (watch-standing exams) | average at least 150 |
| Soviet Navy (VMF) | Captain-Lieutenant (к-л) | assistant commander | 3 | with the board | 250 / 400 |
| Soviet Navy (VMF) | Captain 3rd Rank (к3р) | first officer | 3 | with the board (VSOK) | 300 / 450 |
| Soviet Navy (VMF) | Captain 2nd Rank (к2р) | commanding officer | 10 | with the board | 400 / 550 |
| Soviet Navy (VMF) | Captain 1st Rank (к1р) | senior brigade commander | — | end of career | — |
<!-- fine: fasi_carriera -->

- **Exits**: after a number of missions; with a qualification (the dolphins, the Soviet watch-standing exams, the
  command qualification); with a **selection board** every 3 missions.
- **Selection boards**: with the average above the “below zone” threshold the promotion is early, above “in zone” it
  is on time, below it you stay “above zone”. Two failures of selection lead to separation, or to retirement after 20
  years.
- **VMF**: the zampolit's character reference shifts the average by ±10% according to orders and ROE; early promotion
  also requires a decoration from the Red Star up.
- **Calendar**: 2 months per mission, 3 in command, from June 1989. The same mission played again yields less and less:
  1, 0.5, 0.25, then 0.

### 2.3 Disciplinary actions

| Event | Action |
|---|---|
| neutral or friendly hit | relief of command; court-martial with ROE violations; in the VMF, reduction in rank |
| boat lost, crew saved | board of inquiry: fault or misfortune |
| boat lost with all hands | the death of the commander |
| grounding, reactor damage, firing without orders in peace | letter of reprimand and two selection boards frozen |
| incident in territorial waters | letter of reprimand (USN) or censure (VMF), promotions frozen |
| three marginal results (below 150) | transfer ashore |

**Leniency** is chosen per career: realistic; lenient, with a second chance; arcade, with no relief of command but
with a penalty.

**What counts** (`Carriera::conta`): the original missions; quick missions with a recorded seed and not modified;
editor missions with the `carriera` block, only in the “open” career. A mission resumed from an instant of the replay
does not count.

### 2.4 Decorations

**Personal**: one per mission, from the navy's table for the situation (peace and crisis together, war separately).

<!-- generato: soglie_decorazioni -->
| Navy | Situation | Points | Decoration | Notes |
|---|---|---|---|---|
| US Navy | peace and crisis | 250 | Navy Achievement Medal | — |
| US Navy | peace and crisis | 400 | Navy Commendation Medal | — |
| US Navy | peace and crisis | 600 | Meritorious Service Medal | — |
| US Navy | peace and crisis | 850 | Legion of Merit | — |
| US Navy | war | 250 | Navy Commendation Medal | with the Combat “V” |
| US Navy | war | 400 | Bronze Star Medal | with the Combat “V” |
| US Navy | war | 600 | Silver Star | — |
| US Navy | war | 850 | Navy Cross | — |
| US Navy | war | 1100 | Medal of Honor | with hazard |
| Soviet Navy (VMF) | peace and crisis | 250 | Medal "For Distinction in Military Service", 2nd class | — |
| Soviet Navy (VMF) | peace and crisis | 400 | Order "For Service to the Homeland", 3rd class | — |
| Soviet Navy (VMF) | peace and crisis | 600 | Order of the Red Star | — |
| Soviet Navy (VMF) | peace and crisis | 850 | Order of the Red Banner | — |
| Soviet Navy (VMF) | peace and crisis | 1100 | Order of Lenin | special operations only |
| Soviet Navy (VMF) | war | 250 | Medal "For Battle Merit" | — |
| Soviet Navy (VMF) | war | 400 | Order of the Red Star | — |
| Soviet Navy (VMF) | war | 600 | Order of the Red Banner | — |
| Soviet Navy (VMF) | war | 850 | Order of Ushakov, 2nd class | — |
| Soviet Navy (VMF) | war | 1100 | Hero of the Soviet Union | with hazard |
<!-- fine: soglie_decorazioni -->

- a second identical decoration requires 1.5 times the threshold, a third 2 times; the classes of the Order “For
  Service to the Homeland” and of the Medal “For Distinction in Military Service” go up a class instead;
- the Hero of the Soviet Union brings the Order of Lenin with it;
- no decoration with violations.

**For gallantry** (Navy and Marine Corps Medal, Order “For Personal Courage”): for a fire or a flooding brought under
control outside war, if it ranks higher than the personal one. Since 31/10/2026 also for a rescue in peace, when the
mission counts men saved (`m688.salvati`, quick missions and editor missions with the career block). Then the
citation states the rescue, soberly (formula `soccorso`): “for heroism in the rescue of men at sea”, and for the VMF
“For courage and selflessness displayed in saving human lives at sea”.

**Unit awards**: MUC, NUC and PUC for the US Navy; the commendation and the Order of the Red Banner to the boat for the
VMF. Never with a failed outcome (failure, boat lost, recall, friendly fire), whatever the score: success is required,
even partial.

**Automatic**: Sea Service Deployment, Expeditionary, Arctic, Combat Action Ribbon, Purple Heart; the Medal “For
Impeccable Service” for the years. **Insignia**: dolphins, Command at Sea, Submarine Commander badge. At the end of the
command, after six missions, a decoration according to the average.

The **Combat Action Ribbon** requires a wartime mission in which the boat came under attack: a weapon launched at us, a
hit taken or a torpedo evaded. A shell on target, direct or splinters, is a hit taken; warning shots do not count
(chapter F1).

**Posthumous**, after the loss of the boat, only for a valorous action (P ≥ 600).

The **citation** (`motivazione()`) is written in Italian and in English from the dossier's templates, with the facts of
the mission; it is vague for special operations. The **ribbon bar** (`barretta()`) puts the ribbons in order of
precedence with the number and the device, with the striped colors from `carriera.toml`.

The decorations one by one, with the medal drawn, are in Appendix G11.

### 2.5 The service record

One TOML file per commander, with the format version, in `$XDG_DATA_HOME/melchior688/fascicoli/` (or
`~/.local/share/melchior688/fascicoli/`). `salva_fascicolo` writes to a temporary file and renames it. It contains
personal data, rank, phase, calendar, billets, qualifications, fitness reports (with the “1 of N” ranking among the
simulated peers), decorations with their citations, selection boards, disciplinary actions and status.

### 2.6 From the mission

`riassumi(m, opzioni)` (`missioni/carriera_missione.hpp`) derives the summary from the outcome and from the log:
inconsistent weapons from the launches, facts from the highlights, deviation from the load (chapter D5), weapons lost,
entries and detections in territorial waters. `contesto_carriera(m, regole)` gives situation, opponent and difficulty
from the mission's `carriera` block, or for the originals from the table below, and compares them with those computed
from the hostile units.

<!-- generato: carriera_originali -->
| Mission | Situation | Opponent | Difficulty | Special operation | Arctic |
|---|---|---|---|---|---|
| HIT AND RUN (SCENE0A) | war | regular | 4 | yes | — |
| TORPEX '89 (SCENE1A) | peace | unprepared | 1 | — | — |
| TORPEX '89 (SCENE1B) | peace | unprepared | 1 | — | — |
| TORPEX '89 (SCENE1C) | peace | unprepared | 1 | — | — |
| SHAKE 'EM (SCENE2A) | crisis | veteran | 2 | — | — |
| SHAKE 'EM (SCENE2B) | crisis | veteran | 2 | — | — |
| SHAKE 'EM (SCENE2C) | crisis | veteran | 2 | — | — |
| SUB OPS (SCENE3B) | peace | regular | 2 | — | yes |
| MUMAR CADAVER (SCENE4A) | crisis | regular | 3 | yes | — |
| ESCAPE (SCENE5A) | crisis | veteran | 3 | — | — |
| ESCAPE (SCENE5B) | crisis | veteran | 3 | — | — |
| ESCAPE (SCENE5C) | crisis | veteran | 3 | — | — |
| GOULASH (SCENE6A) | crisis | regular | 3 | — | — |
| CAT WALK (SCENE7A) | war | veteran | 4 | — | — |
| CAT WALK (SCENE7B) | war | veteran | 4 | — | — |
| CAT WALK (SCENE7C) | war | veteran | 4 | — | — |
| SURPRISE PARTY (SCENE8A) | war | regular | 4 | — | yes |
| SURPRISE PARTY (SCENE8B) | war | regular | 4 | — | yes |
| SURPRISE PARTY (SCENE8C) | war | regular | 4 | — | yes |
| HOMECOMING (SCENE9A) | war | elite | 5 | — | — |
| HOMECOMING (SCENE9B) | war | elite | 5 | — | — |
| HOMECOMING (SCENE9C) | war | elite | 5 | — | — |
<!-- fine: carriera_originali -->

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Ranks, billets, phases of the two navies | dossier 13 §2 | high (ranks), medium (compressed phases) |
| Selection boards, “up or out”, 20 years | dossier 13 §2.3 | high (USN rules), medium (VMF) |
| Decorations, precedence, ribbons | dossier 13 §3 (per decoration, Appendix G11) | per decoration |
| Score thresholds of the decorations | dossier 13 §3.7 | **GAME ESTIMATE** |
| Citations | dossier 13 §5.1-5.2 | medium (templates) |
| Weights of score and exposure | game choice, dossier 13 §5 | **ESTIMATE** |
| Territorial waters, diplomatic incident | UNCLOS art. 20; dossier 22; dossier 23 E14 | high (rule), **ESTIMATE** (weights) |
| Situation and opponent of the originals | reading of the 22 missions | medium |

## 4. Classic and Enhanced

In the Classic there is the original's outcome report, with no score and no career. The career applies with the
Enhanced simulation rule.

## 5. How it shows in the game

- **Debriefing** (chapter F1): the score by item, the grade, the decoration with its citation, the ceremony.
- **Service record and Captains' Roster**: rank, decorations with the ribbon bar, fitness reports, disciplinary
  actions (ch. 10 of Volume 1).
- **Briefing**: situation, opponent and difficulty of the mission.
- **Honor Roll** (chapter F3): the best closed careers.

## 6. Calibration and tests

Tests in `test/prove_carriera.cpp` (`carriera:`):
- “mission score”;
- “from Ensign to the selection board, with the dolphins”;
- “short career, wartime decorations, repetitions and yields”;
- “peace, violations and thresholds”;
- “foreign territorial waters in peace, the incident if they detect us inside (S-363/U-137, 1981)”;
- “relief, inquiry, leniency and death”;
- “selection boards, “up or out” and transfer”;
- “VMF, classes of the Service to the Homeland and Red Star”;
- “which missions count”;
- “service record saved and read back”;
- “summary and context from an original mission” and “unprovoked fire in the outcome of an original mission
  (SCENE2A)”.

## 7. Known limits and planned work

- The phases are compressed: a real career lasts twenty years, here a few dozen missions.
- The decoration thresholds are a game device: real decorations do not depend on a score.
- The peers in the ranking are simulated, not other players.

## 8. References

- Code: `nucleo/carriera.hpp`, `nucleo/src/carriera.cpp`, `nucleo/fascicolo.hpp`, `missioni/carriera_missione.hpp`.
- Data: `data/motore/carriera.toml` (from `tools/pipeline/carriera.py`).
- Research: dossier 13 §2, §3, §5; dossier 22; dossier 23 E14.
