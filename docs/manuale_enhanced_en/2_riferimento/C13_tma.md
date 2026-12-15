# C13. TMA

*Author: main session. Review of 28/10/2026 (CPA proposal, AI TMA). Status: reviewed (editor: kit).*

## 1. What it is for

With passive sonar you hear the contact, but you measure only its bearing. Range, course and speed must be derived from
the series of bearings: this is target motion analysis (TMA). In the game the captain does it by hand, with
period tools: the MATE on the chart, the bearing lines, the time-bearing panel and Ekelund ranging. There is no solver
that hands the player the solution. The lesson is the real one: on a single leg the range cannot be seen; a maneuver is
needed. The AI has a TMA of its own that solves by itself, with the same mathematics and the same rule (§2.9).

## 2. The model

### 2.1 The player's bearings

`missioni/src/stazioni_missione.cpp`, `StazioniMissione::dopo_passo`. With the simulation rule:

- **Cadence**: one bearing every 5 s of mission time, on the **designated target** (G), as long as the contact exists.
- **Measurement**: the contact's bearing, with the sensor error (chapter C1), only if the contact is visible at that
  instant (not blinking). Without the acoustic model: the true bearing plus a Gaussian error of 0.5° standard
  deviation (sum of 12 uniforms).
- **Own position**: that of the boat when the bearing is taken. At present it is the true position.
- **Memory**: at most 720 bearings (one hour at one every 5 s); beyond that, the oldest is dropped.
- **Change of target**: the series is reset and starts over.

The bearing error, from the acoustic model (`nucleo/src/acustica.cpp`, `errore_rilevamento_deg`):

```
σ = max(0.2°, θ₃dB / sqrt(d · 10^(SE/10)))        SE floored at −10 dB
```

- `θ₃dB`: beamwidth of the sensor at the band frequency and at the relative bearing;
- `d`: detection index of the sensor; `SE`: signal excess (chapter C1);
- sensors with a measured error (DIFAR, RGB-2) use their own.

### 2.2 The target model

`nucleo/tma.hpp`, `Tma`. The target moves in **uniform straight-line motion**. The solution is referred to the last
bearing: the target lies on that line, at a range `R`, with course `C` and speed `V`.

```
P(t) = Oₙ + R · u(Bₙ) + V · (t − tₙ) · u(C)          u(θ) = (sin θ, cos θ)
eₖ   = norm₁₈₀( rilevamento(Oₖ, P(tₖ)) − Bₖ )
scarto = sqrt( Σ eₖ² / N )
```

- `Oₖ`, `Bₖ`, `tₖ`: own position, measured bearing and time of bearing k; `n` the last one;
- `eₖ`: residual between the predicted bearing (`rilevamento`, bearing) and the measured one, in degrees between −180
  and +180;
- `scarto` (residual): the root mean square, in degrees.

The right solution gives small residuals, due only to the bearing error, and with no trend.

### 2.3 The MATE tool

*Manual Adaptive Target Estimator*: the player proposes `R`, `C`, `V` and watches the residuals (`app/interfaccia.cpp`).

| Command | Effect | Limits |
|---|---|---|
| T (Navigation station, F6) | opens and closes the MATE | — |
| Left and Right arrow keys | course, 30° per second | 0-360° |
| Up and Down | range, ×(1 ± 0.5) per second | 200 m - 150 km |
| Shift + Up and Down | speed, 4 knots per second (game knots) | 0-45 knots |

On opening, the proposal is 9,260 m (5 nm), course 000°, 5 game knots.

**What it shows:**
- **on the chart**: the bearing lines (one in three, each 1.3 times as long as the proposed range), the positions of
  the solution at the same instants (yellow dots), a cross at the current position;
- **the residual strip**, at the bottom: one dot per bearing, ±5° at full height, green below 1°, yellow above;
- **the panel**, on one line: range (NM), course, speed (knots), mean residual (degrees), bearing rate over the last
  2 minutes (°/min, §2.6) and number of bearings;
- **the comparison with the measured CPA** from the sonar vernier (chapter C5): the CPA the solution predicts against
  the one from the Doppler curve of a line, with “AGREES” if time, range and relative speed lie within two sigma of
  the measurement (`nucleo/src/misure_sonar.cpp`, `confronta_cpa`). The comparison applies to the solution being
  adjusted;
- **the CPA proposal** (sonar block 3, L): when the vernier is locked on a line of the target and the CPA has been
  observed, above the residual strip appears “ENTER: CPA PROPOSAL x KM ±σ COURSE ±σ x KN ±σ”. **Enter** loads that
  solution into the MATE, which is then adjusted like any other.

**The CPA proposal** (`soluzione_da_cpa`, by the disassembler session). At the CPA the bearing is perpendicular to the
relative motion. Therefore:
- **the bearing at CPA** and its rate come from a least-squares straight line through the bearings within 2 minutes of
  the CPA (at least 3);
- **the target at CPA** lies on that bearing, at the CPA range measured by the vernier;
- **its velocity** is that of the boat plus the vernier's relative speed, perpendicular to the bearing, in the
  direction of the rate;
- **the boat's motion** is the mean between the first and the last bearing;
- **the solution** is carried forward to the last bearing, like those of the MATE.

The sigmas come from the measurement:
- in speed, that of the relative speed;
- in range, that of the CPA, combined with that of the speed times the time elapsed since the CPA;
- in course, the speed sigma over the target's speed.

There is no proposal if the measurement is not valid, if the CPA has not been observed or falls outside the bearings,
or with fewer than 3 bearings. It holds if the target has not maneuvered: a turn after the CPA shifts the solution,
and the residual shows it.

**The MATE estimate** (`app/stima_mate.hpp`, since November 3, 2026). A `rotta_stimata` objective with `da_tma` counts
the courses the player estimates with the MATE (LIB-S20). With the MATE open, every 30 s, the proposed course becomes
an estimate if the contact's bearings have a solution with observable range (`risolvi_tma`, with σ 1.5°) and the MATE's
solution explains them almost as well: residual at most 1° worse (**ESTIMATE**). The objective compares it with the
true course, within its `errore`, and counts the good estimates at least 300 s apart. On two legs of 300-600 s, at
2-4 km, with 90° turns, the solution becomes observable after 600-900 s (trailer-1 measurement, without a game). The
sandbox AI captain records no estimates.

### 2.4 Observability

![Two-leg TMA](../figure/schemi/c13_due_gambe.svg)

With a single leg (own course and speed constant) the range cannot be seen. If the range and the target's relative
velocity are scaled by the same factor, the bearings stay identical:

```
P'(t) − O(t) = k · (P(t) − O(t))     for every t        →   same bearings, zero residual
```

An own-ship maneuver (change of course or speed) breaks the family: only the true solution stays at zero residual.
This is the test `tma:` “on a single leg the range cannot be seen (unobservable)”.

### 2.5 The bearing lines on the chart

Enhanced chart (`app/interfaccia.cpp`, `dopo_passo`; `nucleo/strumenti_carta.hpp`, `LucidoCarta`). The plotter marks
on the overlay a line from the boat's position at the instant of the measurement.

- **5** cycles: lines off, target only, sonar trackers too.
- **Cadence**: one line every 30 s in modern mode, every 2 minutes in 1989 mode (the period plotter).
- **Source**: the letter of the target contact (or “B”); `S1`, `S2`... for the trackers; plus the lines from airborne
  ASW (splashes, SUS, dipping sonar, smoke markers, aircraft radar on ESM).
- **Memory**: the last 12 lines per source.
- **Label**: the source and the four-digit UTC time.

### 2.6 The time-bearing panel and the bearing rate

**9** opens the panel to the right of the chart: the last 20 minutes, one dot per line, one straight line per source
and the bearing rate.

```
rateo = (N Σ tᵢ bᵢ − Σ tᵢ Σ bᵢ) / (N Σ tᵢ² − (Σ tᵢ)²)        [°/min]
```

- `rateo` (rate); `tᵢ` in minutes; `bᵢ` the bearings “unwrapped” around the first, so that passing through north
  causes no jumps;
- positive clockwise. At least two points are needed.

The MATE uses the same formula on the bearings of the last 120 s (`Tma::rateo`).

### 2.7 Ekelund ranging

**Q** at the chart (`nucleo/src/strumenti_carta.cpp`, `regolo_ekelund`; dossier 12 §5.2 item 9). It is the MATE in
geographic form: a strip graduated at the estimated speed, laid on the last line and rotated until the ticks fall on
the previous lines.

```
P₀ = Oₙ + R · u(Bₙ)
Pₖ = P₀ − V · (tₙ − tₖ) · u(C)                 one tick per line
scarto = sqrt( Σ norm₁₈₀(rilevamento(Oₖ, Pₖ) − Bₖ)² / N )
```

| Command | Effect | Limits |
|---|---|---|
| Q | opens the ruler on the target's lines (if it has at least two), or on those of the source of the last line | two lines needed |
| Left and Right arrow keys | course, 15° per second (60° with Shift) | — |
| Up and Down | range, ×(1 ± 0.3) per second (± 1.0 with Shift) | 200 m - 100 km |
| `[` `]` | speed, in steps of 0.5 knots | 0-45 knots |
| Enter | carries range, course and speed into the MATE | — |

On opening, the course is the last bearing plus 90°. The line at the bottom of the chart gives the source, the course,
the speed (knots), the range (NM) and the residual; with fewer than two lines it says that at least two are needed.

![Ekelund ranging](../figure/schemi/c13_ekelund.svg)

### 2.8 The 1934 rule and the Ekelund range

The two classic formulas are in the core (`Tma::rateo_1934`, `Tma::distanza_ekelund`, `Tma::attraverso`):

```
Ḃ = V⊥ / R                       [rad/s]       →   Ḃ [°/min] = 1934 · V⊥ [kn] / R [yd]
R = (OSA₂ − OSA₁) / (Ḃ₁ − Ḃ₂)                   (Ḃ in rad/s, OSA in m/s)
OSA = vₓ cos B − v_y sin B
```

- `V⊥`: relative speed across the line of sight;
- `OSA₁`, `OSA₂`: component of own speed across the line of sight on the two legs; `Ḃ₁`, `Ḃ₂`: the bearing rates on
  the two legs; the range is valid if positive and if the rates differ.

Examples:
- one knot across the line of sight at 1,000 yards (914.4 m) gives 1.934°/min (hence the name of the rule);
- at 5 nm, 10 knots across the line of sight give 1.91°/min;
- the boat at 5 m/s runs two legs of 5 minutes (000°, then 090°); the target, at 9 km bearing 045°, steers 270° at
  4 m/s. With two-minute rates around the turn the Ekelund range is within 10% of the true one (test `tma:` “bearing
  rate, 1934 rule and Ekelund range”). Ekelund ignores bearing acceleration: the legs must be taken short around the
  maneuver.

### 2.9 The AI's TMA

For symmetry (the AI sees and does what the player does, `docs/18_interazioni_ia.md`, phase 2), from passive sonar the
AI has only the bearing, and it derives the position with its own TMA (`nucleo/tma_ia.hpp`, `risolvi_tma`). Same
`Tma` class, same target model (§2.2).

**When** (`missioni/src/missione.cpp`, `Missione::ascolta_con_acustica`):
- an AI unit listens to a hostile unit with an acoustic sensor, with a solid track (quality ≥ 800);
- one bearing every 20 s of mission time, with the sensor error; one solution every 60 s;
- the contact's position is updated only if the range is **observable**. Depth: 0 for a ship already classified,
  otherwise its own.

**How it solves:**

| Step | Value |
|---|---|
| minimum data | 6 bearings over at least 120 s |
| bearing error | that of the sensor, at least 0.3° |
| range grid | 28 logarithmic steps from 300 m to 60 km |
| at fixed range | courses every 15° (24) for 9 speeds from 0 to 13 m/s (0-25 knots); then Levenberg-Marquardt (at most 30 iterations) on the velocity in components and on the error of the last bearing, with speed at most 35 knots |
| range refinement | golden-section search between the grid neighbors, down to 5 m (at most 30 steps) |
| compatible ranges | `N · (s² − s_min²) / σ² ≤ 1`: N bearings, s the mean residual at that range, σ the largest of the sensor error, the minimum residual and 0.1° |
| observable | maximum / minimum compatible range ≤ 1.6, maximum below 59.4 km, no distant second minimum, minimum not on the edge of the grid |
| uncertainty | along the line: half the compatible interval; across: `R · σ` |

Without an own-ship maneuver the residual profile stays flat over a wide interval of ranges and no position is given.
With the maneuver it converges in 10-30 minutes, depending on the geometry.

**A single leg never gives the range** (sonar block 3, October 28, 2026, disassembler session). Before, the
coordinate-wise refinement stalled in the curved valleys of the profile. On a single leg the true profile is flat, and
a notch in the profile looked like a narrow minimum: at times the AI had an “observable” range, narrow and wrong. One
example: a Victor at 2 km estimated at 3.9 km. In addition the track hung on the last measured bearing, with its
error. Both problems are now fixed:
- **the refinement** is Levenberg-Marquardt;
- **the compatible ranges** use the chi-square of all the bearings;
- **the second minimum and the edge:** a distant second minimum makes the range ambiguous, and a minimum on the edge
  of the grid is not a solution.

With two legs the estimate is honest, within its sigmas: the AI fires later, but better.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Unobservability on one leg | dossier 02 §5.1 [NA81] | high |
| 1934 rule | dossier 02 §5.1 (derivation: 1 kn = 33.756 yd/min; × 57.296 = 1934) | high |
| Ekelund range | dossier 02 §5.1 [TMA-wiki], [NHHC-Ekelund] | high |
| MATE as an interface tool | dossier 02 §5.1 | medium |
| Bearing error `θ₃dB / sqrt(SNR)`, minimum 0.2° | dossier 02 §5.1 | medium the form, low the numbers |
| One bearing every 5 s | game choice | **ESTIMATE** |
| Lines every 30 s (modern) and 2 minutes (1989) | dossier 12 §5.2 item 2 | **ESTIMATE** |
| Ekelund ranging on the geographic plot, time-bearing panel | dossier 12 §5.2 items 9 and 10 | medium |
| AI TMA: 20 s and 60 s, threshold 0.25 σ, ratio 1.6 | game choice | **ESTIMATE** |

## 4. Classic and Enhanced

- **Classic**: no TMA. A contact's position comes from the solid track, as in the original. The stations do not
  collect bearings (`app/partita.cpp`, `raccogli_tma` only with the simulation rule): the MATE opens but stays empty.
  The chart bearing is the true one.
- **Enhanced**: the whole chapter. Measured bearing, with the sensor error and the towed array's mirror image until
  the turn resolves it (chapter C6).
- **Enhanced 1989 mode**: lines every 2 minutes, rounded chart readings (0.1 nm close in, 0.5 nm far out, 1°); no
  alarms.

## 5. How it shows in the game

- **Navigation station** (F6): T the MATE, Q Ekelund ranging, 5 the lines, 9 the time-bearing panel, 8 the CPA on the
  target. Volume 1, §5.3 and §5.4.
- **Sonar**: the target is designated with G; the vernier measures the CPA from the Doppler curve (Volume 1, ch. 3).
- **Debriefing and replay**: the “player's picture” shows the MATE solution next to the truth (chapter F5; Volume 1,
  §10.4).
- **Headless**: `--mate` opens the chart with the MATE.

## 6. Calibration and tests

`test/prove_tma.cpp`:
- `tma:` “the true solution has zero residuals, a wrong one does not” (two legs: the range at 70% gives over 0.5°);
- `tma:` “on a single leg the range cannot be seen (unobservable)”;
- `tma:` “bearing rate, 1934 rule and Ekelund range” (within 10%);
- `tma dell'IA:` “with two legs and noisy bearings it finds the target; on a single leg it does not” (error of 1°:
  range within 20%, residual below 2°; one leg: not observable; fewer than 6 bearings or less than 120 s: nothing).

`test/prove_strumenti_carta.cpp`:
- `carta:` “Ekelund ranging, zero on the true solution and large off it”;
- `carta:` “time-bearing line and least-squares rate, also across north”;
- `carta:` “the overlay keeps the last lines per source, the numbered events and the datums”.

`test/prove_misure_sonar.cpp`:
- `misure sonar:` “the measured CPA checks a TMA solution”;
- `misure sonar:` “the CPA solution for the MATE (sonar block 3)”.

Effect in play (`docs/18_interazioni_ia.md`, October 26, 2026): without the AI's TMA maneuvers (phase 4) the AI
rarely derives the position from passive sonar and keeps those from echoes and radar.

## 7. Known limits and planned work

- **MATE speed in the original missions** (fixed on October 26, 2026). Positions are true meters, but units run
  k times faster than real (chapter A2, k from 2.02 to 4.29). The MATE now reads and sets speed in game knots with the
  mission's motion, like Ekelund ranging: 4 knots per second with Shift and the arrow keys, from 0 to 45 knots. Before,
  the panel divided by the true knot (in TORPEX a target at 10 knots read about 21.8) and the cap was 25 m/s.
- **The 1934 rule and the Ekelund range** are in the core and in the tests, but no tool shows them. The chart's Ekelund
  ranging is the geometric strip (§2.7), not the calculation from the rates.
- **True own position**: TMA errors come only from the bearings. **Planned**: uncertain position (chapter C12).
- **Lines and MATE do not take the same bearings**: the MATE only those of the visible contact; the chart lines also
  when the contact is blinking.
- **A single series**: changing target resets the MATE series; going back to the first one, the history is lost.
- **The mirror image** of the towed array does not enter the TMA.
- **AI TMA**: the speed grid goes up to 13 m/s; the refinement can go higher, but starts from there. In the original
  missions, with k, many targets go faster. **Planned** (phase 4 of the AI-to-AI interactions): the AI's TMA
  maneuvers, without which the range often stays unobservable.

## 8. References

- Code: `nucleo/tma.hpp` and `nucleo/src/tma.cpp`; `nucleo/tma_ia.hpp` and `nucleo/src/tma_ia.cpp`;
  `nucleo/strumenti_carta.hpp` and `nucleo/src/strumenti_carta.cpp` (`regolo_ekelund`, `retta_rilevamento`,
  `LucidoCarta`); `nucleo/src/misure_sonar.cpp` (`confronta_cpa`); `nucleo/src/acustica.cpp`
  (`errore_rilevamento_deg`); `missioni/src/stazioni_missione.cpp` (player's bearings);
  `missioni/src/missione.cpp` (`ascolta_con_acustica`, AI TMA); `app/interfaccia.cpp` (MATE, lines, Ekelund);
  `app/carta.cpp` (`disegna_ekelund`, `disegna_tempo_rilevamento`); `app/scena_prova.cpp` (Navigation panel).
- Research: dossier 02 §5.1 (`docs/ricerca/02_acustica_oceanografia_dottrina.md`); dossier 12 §2.4 and §5.2
  (`docs/ricerca/12_strumenti_plotting_e_carta.md`).
- Project: `docs/11_comandi_e_stazioni.md` §3.4 and phase C6c; `docs/18_interazioni_ia.md` phase 2.
- Chapters: C1 (bearing error), C5 (vernier and CPA), C6 (towed array), C12 (chart and tools), A2 (Classic motion).
