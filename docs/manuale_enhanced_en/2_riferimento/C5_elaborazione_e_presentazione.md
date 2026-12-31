# C5. Processing and display

*Author: disassembler session. Review of 03/11/2026. Status: reviewed (editor: kit).*

## 1. What it is for

The sonar equation (chapter C1) tells whether a sound is heard. This chapter tells what the operator sees of it and what
he makes of it: the bearing **waterfall**, the **LOFAR** spectrum of a beam, the propeller **DEMON**, the **trackers**,
**classification** with its confidence, the **bearing error**. It also tells how the crew's **sonar operator** works,
detecting, tracking and classifying with the errors of his experience: the same sonar operator the AI units have. The
station does not change the simulation: the same replay gives the same lines.

## 2. The model

The code is in `nucleo/analisi_acustica.hpp` (spectra, waterfall, DEMON, library matching),
`nucleo/acint.hpp` (classification and ACINT), `nucleo/sonarista.hpp` (the sonar operator) and `app/sonar_enhanced.hpp`
(the station, which keeps the histories and draws them).

### 2.1 The bearing error

```
σ_ril = max(0.2°, θ₃dB / sqrt(SNR))        SNR = d · 10^(max(SE, −10) / 10)
```

- `θ₃dB`: the −3 dB beamwidth at the detection frequency (`larghezza_fascio_deg`):
  - sphere and hull arrays: `58.4° · λ / D`;
  - towed array: `50.8° · λ / L` at broadside, widening toward endfire (the two directions along the array axis) as
    `1 / sin(angle from the axis)`, at most `2 sqrt(λ / L)` radians;
- `d`: the sensor's detection index; `SE`: the signal excess of the detection;
- sensors with a measured error (DIFAR sonobuoys, the Soviet RGB-2) use their own `sigma_rilevamento_deg`.

The mission gives the contact the true bearing plus `σ_ril` times a Gaussian. The towed array has **conical ambiguity**:
a bearing and its mirror image about the boat's axis, `2 · course − bearing`. You resolve it by turning. The same holds for
the AI (phase 2 of the AI interactions), and its TMA (`risolvi_tma`, chapter C13) uses that σ.

Example: the TB-16 (73 m) at 50 Hz has a 20.9° beam at broadside; the BQQ-5 sphere (4.6 m) has 127° at 150 Hz, and 19°
at 1 kHz. With SE +10 dB and d = 14 the TB-16 at 50 Hz is off by about 1.8°.

### 2.2 The bearing waterfall (BTR)

`cascata(sorgenti, ricevitore, ambiente, fasci, banda, caso, campi)`: the energy in the band (one octave; by default the
sensor's highest, with the narrowest beam) over 72 equal beams, in dB of (signal + noise) / noise. Each source enters
through the beam response; the beams in the baffles or at endfire are marked blind. With the noise speckle (1.5 dB) the
waterfall looks real.

In the mission the loss is the one the sensor is using for that source: the ray field in force and, where the sensor uses
level A, level A (before the first field, off the grid, civilian traffic beyond 30 km, landscape sources). The waterfall
reads the field without requesting it (`CacheCampiAsincrona::in_vigore`), so it does not shift the timing of the requests
and the game does not change. The Museum, which has no mission, uses level A.

**The defect fixed on November 7, 2026.** Until that date the waterfall always used level A. At 9 km in 53 m of water that
was 93-94 dB against the sensor's 66: 27-28 dB, hidden since at least October 28 by the extra 17 dB of the civilian
signatures. With those removed, the boat held the merchants with +27 dB of excess and there was nothing on the screen. In
the same scenes, with traffic on and seed 1, the solid units drawn went from 0 to 5 of 7 (SCENE2B), 6 of 7 (SCENE2A), 5
of 5 (SCENE1A).

**Limits.**
- Not everything the sensor holds has a trace. The sensor integrates and picks the best band, and has about 14 dB of
  margin over the screen: a solid contact can sit just above the waterfall's background (a fishing vessel at 19 km in
  SCENE2A, track 1500, +0.9 dB).
- LOFAR and DEMON stay on level A: they are other spectra, and DEMON enters the games. A trace on the waterfall can
  therefore appear with no LOFAR lines on the same beam.

The station keeps its history:
- one row every 2 s, newest at the top, with the **split-window normalizer** across the beams (it removes the
  background that changes slowly along the bearings);
- **integration**: each row shown is the mean of the last N measured (1, 2, 4, 8): the speckle drops by √N;
- **time scale** ×1, ×4, ×16: one row per 1, 4 or 16, decimated by maximum, so short transients survive;
- adjustable floor and ceiling of the color scale, AUTO in modern mode.

**False keel echoes** (under the ice pack, after an active ping; C12 §2.12): for 10 s a tick at the top of the column of
their bearing; on the Alfa's Enisej a dot on the rim.

### 2.3 The LOFAR spectrum

`spettro_fascio(sorgenti, ricevitore, ambiente, rilevamento, f_min, f_max, bin)`: the spectrum of the steered beam, bin
by bin, against the noise in the bin:

```
continuum:  SL(f) − TL + 10 log b
lines:      L − TL, at the received frequency (Doppler)
noise:      NL + 10 log b − DI
```

weighted by the beam response (for the towed array, the mirror image too). `f_min` and `f_max` act as filters. The
lines that can be read are those above +3 dB (`righe_osservate`, with the local background taken as the median around
the peak: a strong continuum is not a line).

With the final argument `coerente` the spectrum has the **interference fringes** of the paths (chapter C2, 2.7):
continuum and lines rise and fall with frequency and with range, in a “bathtub” at CPA, and the mean level stays what it
was. Without the argument, `false`, the spectrum is the usual one, bit for bit. The Enhanced station passes it in both
modes, because it is physics and not an aid. The same argument exists on `spettro_verniero`, `spettro_continuo` and
`righe_ricevute`, so the headphones too hear the lines that fade.

**The ray loss** (since November 19, 2026). `spettro_fascio` and `righe_ricevute` also take the ray fields, one per
source, like the waterfall (§2.2): the loss is the one the sensor is using for that source. Without a field it stays at
level A, i.e. traffic beyond 30 km, the first seconds and the landscape. Before, LOFAR, the sonar operator and the
analyzer always used level A, which in shallow water lies far above the rays: a solid contact showed few lines or none.
The station's LOFAR, the sonar operator's lines (player and AI) and the analyzer now use the rays.

**A fast ship covers the lines in its beam** (measured on November 24, 2026, the DEMON figure: a Perry at 25 knots at
2.6 km, in 32 m of water, the 688 at 4.6 m). With the rays the loss is 53 dB at all frequencies up to 400 Hz, against 82
for level A: the Perry's lines and continuum rise together by 29 dB.
- With level A the Perry's lines at 60-180 Hz lay 15-19 dB below the noise, and its continuum was below too. The lines
  visible at 60, 120 and 180 Hz were the 688's own, its electrical plant, which arrive through the hull and do not
  depend on propagation.
- With the rays the Perry's lines rise to 10-15 dB above the noise, but its continuum at 25 knots fills the bins
  between 30 and 300 Hz at 22-36 dB. The Perry's lines and own-ship lines stand less than 1 dB above it: the screen
  cannot tell them apart, and the analyzer, which wants 3 dB above the local background, does not count them. The lines
  below 20 Hz remain, where the continuum drops.

It is not an interference null: the game's rays are incoherent, and Lloyd's mirror would hit the low frequencies
harder. It is masking by the strong source in the beam, as in reality: up close a fast ship is heard very well in
broadband, and it covers the weak lines, its own and those of your own boat.

The **vernier** (`spettro_verniero`) is the zoom: 4 Hz around a line with bins of 0.01-0.02 Hz (50-100 s of
integration) and the Hann response, so the peak is estimated between two bins (`misura_riga`).

### 2.4 DEMON

The lines of the cavitation envelope between 2 and 8 kHz (chapter C4, 2.4): shaft, twice the shaft, blade and two
harmonics. `leggi_demon` derives the shaft frequency from them (the lower of the two strong lines), the blade frequency
and the number of blades, with a 6 dB threshold. Blades and revolutions, with the class's `giri_per_nodo`, give the
target's speed.

### 2.5 Classification

**Ratio matching** (`confronta_rapporti`): for each library entry (class signatures and library sources) it looks for
the factor `k = 1 + v/c` that aligns the most observed lines with the entry's fixed lines (not the sweeps), within a
Doppler of ±1.2%. Then it counts the matches within 0.3% relative:
- the score sums the matching lines weighted by level, minus the observed lines the entry does not explain, plus the
  DEMON blades;
- the confidence is a softmax over the entries (summing to 1): with few lines the hypotheses stay close and error is
  possible;
- the factor k gives the radial speed.

With the variations (chapter C4, 2.6) the shaft-rate lines are accepted within 3.5% (weighted 0.7), the electrical lines
within 0.6%; electrical plant and propeller keep the Doppler factor precise.

**Supported entries** (`voci_rette`, in the core since November 19, 2026). The matching confidence is relative to the
entries and says nothing: with random lines it gives a confident name. An entry is named only if the lines support it:
- at least 3 observed lines explained;
- at least 2 different lines of the entry;
- at least 60% of the lines read.

The entry that explains the most comes first. For the sonar operator and for ACINT only boats count: a torpedo, a
biologic, the ice or a volcano is not named from the lines.

**The NATO scale** (`classifica_righe`, the same one the sonar operator and the station use):

| Step | Condition |
|---|---|
| the class | the first supported entry, only if it explains more than the second |
| NONSUB | neither of the first two supported entries is a submarine |
| POSSUB | one of the two is a submarine; or both are, without DEMON confirmation; or no supported entry |
| PROBSUB | both submarines, with DEMON confirmation: a submarine by ear, or the blades of the named class |
| CERTSUB | never from acoustics |

Why it works this way, with the measurements of November 19, 2026 (§7):
- **Lines alone do not say “submarine.”** A submarine class named from lines alone was right 30 times out of 100: the
  50 Hz electrical lines of Soviet merchants resemble those of the boats. With DEMON confirming, PROBSUB is right 14
  times out of 19.
- **Blades count as much as the ear.** A Charlie II with 5 blades turning slowly sounds like a ship by ear, but its
  5 blades are its own.
- **CERTSUB needs confirmation of another kind:** sight, the recognition book (chapter C9). Confirmation from lines,
  when tried, was wrong 2 times out of 2.

**Harmonic families** (`famiglie_armoniche`): fundamental by least squares, multiples present, coverage, and a hint:
50, 60 or 400 Hz electrical, a library family, “propeller (blade)” below 30 Hz.

**ACINT** (`acint.hpp`): for each contact the stable lines (present in at least 30% of the samples), the most frequent
DEMON blade counts, the three best hypotheses and the lines the best class does not explain: the novelties to report.

### 2.6 The trackers

In the station (`app/sonar_enhanced`): trackers S1, S2… follow the contact's peak on the waterfall, with bearing and
rate in degrees per minute. You place them by hand on the steered beam; in modern mode they lock on strong contacts by
themselves. With no signal for 30 s they are lost. ANALYZE on a tracker's beam gives the step and the report to the
conn. It reads the ratio matching (§2.5), with rules of its own:
- **the name** (`voci_rette`): an entry is supported with at least 3 lines explained, at least 2 different lines of the
  entry and at least 60% of the lines read. The readout (`lettura_analisi`) is “TRAWLER 5/5 LINES OR ICEBREAKER
  4/5”: the first two entries, with how many lines each explains out of how many read. Otherwise it is “NO NAME: 2 LINES
  ARE NOT ENOUGH”. No percentage, no K factor;
- **the lines** (P3, since November 19, 2026): the analyzer reads a beam spectrum without the interference fringes,
  integrated like the LOFAR. The fringes made lines with no source; the on-screen LOFAR keeps them;
- **the step** (`passo_da_voci`), from the two entries shown: POSSUB if one is a submarine (ssn, ssgn, ssbn, ssk), or if
  both are without DEMON; PROBSUB if both are with DEMON confirming, by ear or with the blades of the top entry;
  otherwise no step and no report. Below the thresholds the tracker stays as it was. The station never says NONSUB:
  measured on November 19, 2026, where it would have said so the target was a submarine 23 times out of 123, more often
  than by chance, because the wide beam borrows the ships' lines. And it never says CERTSUB, like the sonar operator;
- **the class** (`classifica_dai_tracker`): at PROBSUB the contact nearest that bearing, within 5°, is classified with
  the first entry.

With the full waterfall (§2.2) the automatic trackers stay on real peaks: over 12 runs, 1252 readings of locked trackers
(one every 20 s), none on a nonexistent unit. The price is turnover: in dense traffic more trackers are born, 23 instead
of 14 in 50 minutes in SCENE5A and 13 instead of 8 in one hour in S5.

### 2.7 The sonar operator

`Sonarista` (`nucleo/sonarista.hpp`) receives every second what the boat's sensors hear (per source: true bearing, SE,
sensor error, lines, blades, whether it is a biologic) and keeps the “Sierra” tracks:
1. a signal above threshold for the **delay** becomes a new track and a report (“new contact Sierra 1, bearing 045”);
2. after the **analysis time** the track is classified with the lines the operator sees (those above his line
   threshold) and the scale of §2.5: the class of the supported entry, or the second hypothesis with the probability of
   error (the second supported entry, or failing that the second matching entry that explains at least one line).
   Without supported entries:
   - a biologic is a biologic, NONSUB, barring the profile's error (item 3);
   - otherwise the nature from aural DEMON, if it can be read;
   - otherwise POSSUB with no class: nothing rules it out.

   Until November 18, 2026 the nature without a class was voted by the matching hypotheses, weighted by their relative
   confidence: POSSUB and NONSUB had the same 6-7% of submarines, and said nothing;
3. a biologic can become POSSUB;
4. the reported bearing has an extra error, `σ_extra`;
5. with no signal for the **hold time** the track is lost (“lost Sierra 1”); when it comes back, “reacquired”;
6. two tracks that cross (under 2°, until they separate beyond 5°) swap with the swap probability: the track follows the
   other source and the sonar operator does not know it;
7. every 300 s a track classified with seen lines is **reassessed**, without the deliberate mistake: always for the
   better, and since November 19, 2026 also in nature or class when the lines support a different entry. This is the
   case of the track swapped at a crossing (item 6), which follows another source with the earlier classification;
8. a **hull transient** from the source (a hatch slamming, a dropped tool, a pump: the seven in `missione_scafo`) says
   “submarine” at once: an existing track below PROBSUB becomes PROBSUB (“metallic transient on Sierra 3”); a new contact
   born within 60 s of the transient is born POSSUB;
9. a **false contact** from the God's-eye slide (F8; docs/28 §3.5) has the signature of a class, degraded by its fidelity
   (§2.11). Taken as real, the classification is wrong. The sonar operator unmasks it:
   - at classification and at each reassessment (300 s), with probability (1 − fidelity) × his ability to unmask
     fakes. The contact becomes NONSUB “false contact”, with the report “inconsistent signature, probable false contact”;
   - even if it is not classified. Below fidelity 0.7 the fake has no blades and not enough lines and would stay in
     analysis; the same test is made after the time of step B (1.5 times the analysis time) and then every 300 s.
     Before November 3, 2026 a poor fake was never unmasked, and was safer than a good one;
   - at once, if a ping finds a decoy echo: too small for the class. This holds for every contact, even one believed
     NONSUB with no class, because the point echo is too small even for a ship.

A track is held down to 3 dB below the detection threshold (hysteresis).

**TMA does not unmask a false contact.** A source running at constant course and speed gives bearings as consistent as
those of a real boat. The solution converges and the AI's TMA declares it observable, if the listener turns. What unmasks
it is the signature (missing lines, absent blades) and the active echo. A false contact that changes course in jumps,
on the other hand, does not let the solution converge: the TMA stays unobservable, as with a zigzagging boat.

| Profile | Recruit | Average | Expert |
|---|---|---|---|
| detection threshold (dB of SE) | 3 | 1 | 0 |
| report delay (s) | 60 | 30 | 15 |
| analysis time (s) | 90 | 45 | 30 |
| class error | 0.30 | 0.15 | 0.05 |
| biologic taken for a submarine | 0.25 | 0.10 | 0.03 |
| extra bearing error (°) | 2 | 1 | 0.5 |
| hold time without signal (s) | 60 | 120 | 180 |
| swap at crossings | 0.40 | 0.20 | 0.05 |
| line threshold (dB in the bin) | 6 | 3 | 1.5 |
| own-ship lines masked (§2.9) | 0.6 | 1 | 1 |
| false contacts unmasked, per (1 − fidelity) | 0.3 | 0.6 | 0.9 |

**The AI sonar operator** (phase 2 of the AI interactions): each AI unit has the same sonar operator, with a seed of its
own (`seme_sonarista_ia`). The level comes from the mission's adversary (untrained → recruit, regular → average,
veteran and elite → expert) and the unit key `sonarista` overrides it (`esperienza_ia`). So the AI too can take a
fishing vessel for a submarine.

### 2.8 1989 mode and modern mode

It is chosen per game. It changes the display and the aids, not the physics:

| | 1989 | Modern |
|---|---|---|
| Look | green or gray phosphor, like a BQQ-5 | viridis, turbo, hot, like an A-RCI |
| Layout | the BQQ-5 console: two recessed CRTs, the lighted keys | the SDR layout |
| Band plan under the A-scan | fixed ticks at 50, 60 and 400 Hz | the lines of the overlaid entry, by type |
| Bearing color (BRG) | no | yes, on by default; counts toward realism |
| Color scale | by hand | AUTO too |
| Trackers | manual only | automatic too |
| Automatic lines (§2.10) | no | yes |
| DEMON waterfall (§2.10) | manual cursors | lock onto the series too |
| Spectrum slots | the 688 yes, the Alfa no | all |

**The layout** (user's choice of October 29, 2026; `docs/ricerca/30_sonar_grafica_sdr.md`, drafts in
`docs/ricerca/25_bozze/sonar_sdr/`):
- **modern, the SDR layout** (`SonarEnhanced::disposizione`): above the BTR the trackers as bookmarks (two rows if they
  touch, the step color, a frame on the followed one) and the scale with ticks every 5°, long every 10, numbered every
  30; the steered beam as a red bar with dotted edges all the way down; the blind beams hatched instead of the blue
  block. Between the A-scan and the LOFAR the band-plan strip; on the A-scan the circles of the confirmed lines (SDR#'s
  Mark Peaks); under the frequency scale the zoom bar (GQRX);
- **1989, the BQQ-5 console** (`SonarEnhanced::disegna_consolle`): the sheet-metal panel, two recessed CRTs (the BTR;
  the LOFAR above the DEMON), eight square lighted keys that show the state (BTR, LOF, DEM, INT, CURS, TRK, ANLZ, MASK;
  they are not clickable), the glass with contacts and status. In the narrow CRTs the LOFAR title is shortened, and the
  status line drops the mode name if it does not fit;
- **the cursor line**, in both modes: text that does not fit wraps at the last comma that fits. This happens in the
  HISTORY and, in the sonar room, LINES modes. With the wrap the lines below tighten, from 12 to 10 pixels, to stay on the
  console glass, and the FAMILIES line is not written (the first family stays on the analyzer page). “F VERNIER” or
  “F RELEASE” is written on the right only in the readout, difference and harmonic modes, if the line leaves room for it;
- **the analyzer page** (`SonarEnhanced::disegna_analisi`, in both modes; key 4 opens and closes it,
  `pagina_analisi()`): the LOFAR at full width (A-scan 50 high), the DEMON below on the left, on the right the analysis
  result and the eight slots in miniature (`pixel_lofar` of the saved spectrum). With the library open the library
  applies; the Alfa's Okean has no such page.

**The Alfa's Okean** (draft D, user's choice of October 29, 2026; `SonarEnhanced::disegna_enisej`):
- **Enisej** is a polar waterfall. The angle is the relative bearing (bow up), the radius is time: the latest row on the
  rim, one row per pixel at the chosen time scale;
- the rows are rotated with the current heading (ESTIMATE: the rows do not keep the heading of their moment);
- the floor, colors and dithering are those of the waterfall;
- the blind sector beyond ±120° and the blind beams are hatched, the minutes are dotted circles;
- the L/P scale is on the rim; the beam has brackets; the trackers are bookmarks, on two radii if they touch;
- in 1989 mode the long scale takes the `fosforo_alfa` tint (yellowish green, `grafica/scala_cascata`) and the text the
  theme's phosphor; in modern mode the 688's colors;
- the labels are SPEKTR, IST. and GC (main session's choice). The DEMON title stays that of its view.

The above is the 640×480 view, which stays with `--consolle no`. **Since 26/12/2026 Okean is a 960×540 console**
(`SonarLargo::enisej` in `app/sonar_largo_alfa.cpp`; Volume 1, §3.11): the same polar waterfall, larger and with fine lines, with
the blind sector beyond ±120° left to the readings. Beside it is the analysis tube, the same drawing as the 688's, with the
analyzer page; the labels are in the game's language. The level on the dial is that of the strongest tracker within 3° of the
beam.

**Bearing color** (BRG, modern only; `SonarEnhanced::colore_rilevamento`): for each row, besides the spectrum of the
steered beam, `spettro_fascio` computes those of the beams at ±10° and ±20° (non-coherent). A bin takes the side of the
stronger neighbor, if it exceeds it by 3 dB and is above 3 dB: −2, −1, +1, +2 (−20°, −10°, +10°, +20°). On the LOFAR
waterfall, at scale ×1, bins with a side are tinted blue (left) or violet (right), light above half scale; the legend
“BRG: PORT BLUE  STBD VIOLET” sits at the bottom of the waterfall. The sides are kept in parallel with the ×1 history (`lati_`)
and are reset on a change of sensor. It is an aid: `colore_rilevamento_usato()` tells whether it was turned on at least
once in the game, for realism. It costs four more spectra per row, only when on. The spectra of a row are computed on
several threads (`app/spettri_fasci.hpp`): at most 5, never more than the processor cores nor more than the row's beams.
The values are the same, bit for bit, with one thread or with several (`test/prove_sonar_enhanced.cpp`).

**The waterfall colors** (aesthetic finishing, chapter E9 §2.9; `grafica/scala_cascata`, wired in by the main session
on October 28, 2026):
- **long scale:** on the 688, at the full station and in the sonar room, the scale takes 128 indices (96-223) instead of
  the earlier 32 (200-231), with 4×4 Bayer ordered dithering between two steps. The dB → color map stays linear between
  the station's floor and ceiling, and index 0 is black below the floor. The interference fringes (C2 §2.7), of
  3-10 dB, made contour lines at 32 levels;
- **1989 phosphor:** with 1989 mode and the phosphor palette, waterfall, LOFAR and A-scan go through a
  `cascate::Fosforo`: glow from the brighter neighbors, frozen grain, every other line at 85%, a veil of grain at 7%
  below the floor (`Effetti::fondo`, `SonarEnhanced::effetti_fosforo`: the screen stays lit even with no signal, like a
  BQQ-5), and for the A-scan, persistence. The foot of ramp P1 and the 1989 base ceiling will be decided after the
  in-window test with the user;
- **PERS:** the persistence field in the Tab cycle, 1989 mode only. Short, normal or long (0.80, 0.90, 0.95 per frame;
  normal by default). It persists between games in `~/.config/melchior688/preferenze.toml`, `[sonar]
  persistenza = 0|1|2` (0 short, 1 normal, 2 long): it is read at game start and written when it changes; without the
  file it is 1 (`main.cpp`, `leggi_persistenza_sonar`).

### 2.9 Own-ship lines (sonar block 2, F)

`Ricevitore::proprio` is the source of the listening boat, with signature, speed and variations (pump regime, shaft
speed, snorkel). The runtime fills it once per step for every listening unit (`ricevitore_acustico`), hence for the AI
too. With `nullptr` the spectra are the earlier ones, bit for bit.

**The lines.** They are the `righe_emesse` of the own source, so they change by themselves:
- the primary pumps slow or fast according to speed (the 688 shifts at 15 knots) or the forced regime;
- the SSKs' diesels only when snorkeling;
- the turbine and reduction-gear lines tied to the shaft (`RigaFirma::multiplo_asse`), which rise with shaft speed.

**Shaft-locked lines** (user's decision of October 28, 2026): every nuclear submarine has three, weak, as multiples of the
shaft frequency: one turbine and two reduction gear, −12 to −21 dB relative to the tonal (chapter C4 §2.3, the “at
10 kn” values). They can be seen rising with shaft speed on your own LOFAR and on others'. The library entries keep only
the fixed lines (`voce_da_firma`), and `confronta_firma` skips them too: classification stays on the fixed lines. The
library has a hint per class, for example on the 688 “weak lines that rise with rpm, in multiples of shaft rate:
turbine 23, reduction gear 78, reduction gear 375”.

**The paths to the sensors** (`righe_del_proprio`, ESTIMATE from dossier 28 §5):

| Sensor | Path | Attenuation |
|---|---|---|
| sphere and hull sensors | structural, in all beams | the sensor's isolation (`isolamento_proprio_db`): BQQ-5 30 dB, MGK-400/503 28, MG-200 24; 6 dB less in the baffles |
| towed array | through the water, only in beams within ±30° of forward endfire | `20 log d` over the distance (the cable streamed, at least 100 m, plus half the array) and 10 dB of directivity |

A damaged array also loses the own-ship lines above 300 Hz. Own-ship lines enter `spettro_fascio`, the vernier,
`righe_ricevute` (source −3) and the headphones; not `valuta`, because detection stays with broadband self-noise.

**The catalog and the mask.** `righe_proprie(ricevitore, ambiente, fascio, bin)` gives the current lines in the beam,
with frequency, S/N in the bin and machine (electrical, pump, turbine, reduction gear, propeller). `togli_righe` removes
from the observed lines those within 0.2 Hz of own-ship lines, before `confronta_firma` and `confronta_rapporti`. Without
the mask the matching takes own-ship lines for the contact's lines: a 688 with the mask off classifies as a 688
(dossier 09 §3.9).

**The sonar operator masks according to experience.** The crew's sonar operator and the AI's also receive own-ship
lines among the beam's lines: `righe_ricevute` marks them with source −3, the mission puts them in
`AscoltoSonar::proprie` (`missione_sonarista`). Among own-ship lines there is also the vibration of the streamed array's
cable (source −2, chapter C6 §2.9), which is also in the `righe_proprie` catalog, with machine “cable”. The operator
removes the fraction `maschera_proprie` of his profile:
- recruit 0.6, average and expert 1 (ESTIMATE);
- the choice is fixed for each line, because it comes from its frequency: a line the recruit does not mask stays
  unmasked at every step;
- the lines that remain enter classification as lines of the contact. So a recruit can misclassify a contact close to
  his own boat's frequencies, and the Soviet AI with a mediocre sonar operator masks worse (`docs/22` §3).

**In the station** (`app/sonar_enhanced`, main session):
- **MASK YES/NO:** the last field of the Tab cycle, in both modes; on by default. It is in the status line when on or
  selected. When on, ANALYZE works on the lines without own-ship lines (`righe_per_analisi`);
- **the catalog:** with MASK selected, the text panel shows, in place of DEMON and analyzer, the own-ship lines in the
  beam, at most four, with frequency and machine, and “(MASKED)” if the mask is on;
- **the new line:** when an own-ship line that was not there before enters the beam (more than 0.5 Hz from all
  others), the panel says “NEW OWN-SHIP LINE AT x HZ” for 30 s in place of the DEMON;
- **the ticks:** on the LOFAR, between the A-scan and the waterfall, one tick per own-ship line in the frequency range:
  cyan, blue if masked.

### 2.10 DEMON waterfall, automatic lines and long history (sonar block 3)

The design is `docs/23_sonar_blocco3.md`. The views are by trailer-1 (`app/cascata_demon`, `app/righe_automatiche`,
`app/vista_storia`); the pure modules are `nucleo/rilevatore_righe` and `nucleo/storia_cascata`. The hookup is the main
session's (`app/sonar_enhanced`, `app/interfaccia`). Key 9 cycles through seven cursor modes (`SonarEnhanced::Cursore`):
off, readout, delta, harmonic, DEMON, LINES (modern only), HISTORY.

**G. The DEMON waterfall** (`CascataDemon`). It shows the cavitation envelope of the steered beam, one row per station
step, in the lower third of the LOFAR column (dossier 09 §4.3). The envelope (`demon_fascio`) is that of all the sources
cavitating in the beam, weighted by its response: civilian ships and your own boat too. `leggi_demon_fascio` derives up
to 4 series from it (shaft, blade, blades), removing one at a time.
- **layout:** the A-scan at the top, the waterfall below, the readout at the bottom (“SHAFT 2.40 HZ 144 RPM BLADES 7
  BLADE 16.8 HZ”, revolutions per minute);
- **time scales:** the same as the station's; the slow rows are the maximum of 4 or 16 rows, like the LOFAR;
- **cursors:** the shaft and its harmonics up to the blade in yellow, the blade and its harmonics in cyan. In DEMON mode
  left and right move the shaft in fine steps (Shift for coarse steps), up and down the blades;
- **lock:** in modern mode F moves the cursors onto the series found (`leggi_demon_fascio`), and pressed again onto the
  next one if there is more than one in the beam. In 1989 mode the cursors are set by hand;
- **analysis:** the blades go to the signature analyzer (ANALYZE).

**H. Automatic lines** (`RilevatoreRighe`, modern only; dossier 09 §3.9). Like the A-RCI's ALI/ALT, they are an aid, not
the truth:
- **the integrator (ALI):** looks for peaks on the mean of the last 4 rows, more than 3 dB above the local background. A
  peak is confirmed when it recurs in 3 of the last 5 means;
- **the tracker (ALT):** follows the line in time with its drift (Doppler or shaft speed), within 2 bins beyond the
  predicted drift. Without the peak for 60 s the line is lost;
- **the errors** (ESTIMATE): the speckle makes about 4 false lines per hour over 200 Hz, a line that fades (fringes,
  dropping signal) comes back with another id, two lines closer than two bins become one, an unmasked own-ship line is
  marked like the others;
- **on the station:** green marks on the top edge of the waterfall, always. In LINES mode there is the list at the top
  left of the LOFAR: up and down select, F locks the vernier onto the selected line. The detector resets when the beam
  jumps.

**I. The long history** (`StoriaCascata`, `VistaStoria`, in both modes). Each waterfall has several resolutions, each a
ring buffer:

| Resolution | Duration |
|---|---|
| 1 row per second | 10 minutes |
| 1 row every 10 s | 2 hours |
| 1 row every 60 s | 12 hours |

- **decimation:** each level takes the maximum of the rows in its step, so a short line does not vanish when going down
  in resolution;
- **memory:** values are quantized to 8 bits at 0.25 dB. With 4000 bins the three resolutions fit in about 8 MB;
- **the controls**, in HISTORY mode: the LOFAR and the BTR show the history in their panes and scroll together. Up and
  down move the time cursor (Shift ten rows), `[` and `]` the resolution (1, 10, 60 s per row). F searches for “when it
  appeared” for the cursor line or the selected automatic line. Leaving the mode returns to live;
- **the beams:** the LOFAR history restarts when the beam jumps. The BTR history is on 72 fixed true beams, 5° wide from
  north, so the boat's turn does not break it.

The station recorder (S5d) remains for listening.

### 2.11 The false contact's signature (God's-eye slide, D3)

The false contact is a self-propelled source with no hull, with the signature of the chosen class (F8). Its **fidelity**
(`UnitaAcustica::fedelta`, from 0 to 1; real boats have 1) tells how well it imitates:
- **the lines:** some are missing; which ones is decided by a fingerprint of the source and the frequency, so they are
  always the same. The others are weaker by (1 − fidelity) × 6 dB;
- **the blades:** below 0.7 there are none, neither in the spectrum nor in the DEMON, because the source has no real
  propeller;
- **the broadband** stays that of the class: the false contact is detected like a real one, and the range is the same;
- **the echo** is that of a decoy, small and point-like. A ping gives it away.

| Fidelity | Lines remaining (approx.) | Weaker by | Blades and DEMON |
|---|---|---|---|
| 1 | all | 0 dB | yes |
| 0.8 | 4 of 5 | 1.2 dB | yes |
| 0.5 | half | 3 dB | no |
| 0.3 | 3 of 10 | 4.2 dB | no |

![The line spectrum of a false Victor III at fidelity 1, 0.8 and 0.5](../figure/acustica/c5_falso_victor.svg)

Game ESTIMATE: no open source describes the self-propelled acoustic decoys of 1989 in this detail.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Bearing error θ₃dB/√SNR, at least 0.2° | dossier 02 §10.5 | high (form) |
| Sphere and towed-array beamwidths | dossier 02 §1.2 | high |
| Waterfall, normalizer, integration, time scales | dossier 09 §2-§4 | medium |
| Vernier, 0.01-0.02 Hz | dossier 09 §2.2 | medium |
| NATO scale NONSUB-CERTSUB | dossier 09 §2.9 | high (the names); **ESTIMATE** the thresholds (0.8 and 5 lines, 0.55 and 3) |
| ANALYZE name thresholds (3 lines, 2 of the entry, 60%) and step from the two entries | rule P1 of November 7, 2026 for the thresholds; measurements of November 19, 2026 (§7) for the step | **GAME ESTIMATE** |
| Ratio matching, tolerances | dossier 09 §3.4-3.5 | **ESTIMATE** |
| Sonar operator profiles | dossier 09 §3.9 (step 2 of 30-45 s, §2.9) | **GAME ESTIMATE** |
| AI sonar operator level from the adversary | game choice (shared note of phase 2) | — |
| Own-ship lines: electrical, two-speed pumps, reduction gear with shaft speed | dossier 28 §4 | medium (the form); **ESTIMATE** the 688 catalog |
| Own-ship line isolation (24-30 dB), 6 dB in the baffles, ±30° cone of the towed array, 10 dB directivity | dossier 28 §5 (naval figures of 25-35 dB, none for the 688) | **ESTIMATE** |
| Shaft-locked turbine and reduction-gear lines, −12 to −21 dB | `docs/22` §3, dossier 28 | **GAME ESTIMATE** |

## 4. Classic and Enhanced

In the Classic there is no processing: the sonar station shows the contacts with the quality bar, and classification
comes with the track's duration (`docs/originale/sensori_e_navigazione.md` §3.4 and §10.5). The bearing is exact.
Waterfalls, LOFAR, DEMON, analysis, bearing error, towed-array ambiguity and the sonar operator are Enhanced only.

## 5. How it shows in the game

- **Sonar station** (Volume 1, §3.3-3.5): waterfall, A-scan, LOFAR, DEMON, trackers, ANALYZE and its page, library,
  slots; own-ship lines with the ticks on the LOFAR, MASK and “NEW OWN-SHIP LINE”; the SDR layout in modern mode, the
  BQQ-5 console in 1989 mode.
- **Messages**: 342 analysis ready, 343 analysis uncertain; 370 new tracker, 371 tracker lost, 372 POSSUB,
  373 PROBSUB, 374 CERTSUB and 375 NONSUB (they remain in the data, but the station does not send them: by measurement,
  §2.6), 376 trackers full; 410 the sonar operator reports a new contact, 411 classifies it (NONSUB, POSSUB, PROBSUB;
  never CERTSUB).
- **Chart**: from passive sonar the contact is an X on the bearing, with the mirror image for the towed array; the
  position comes from TMA (chapter C13).
- **Debriefing**: correct and wrong classifications, the sonar operator's track swaps (chapter F1).

## 6. Calibration and tests

Tests:
- `test/prove_analisi_acustica.cpp`: emitted lines, LOFAR, waterfall, DEMON, signature analyzer, ratio matching;
- `test/prove_acint.cpp`: stable lines, classification, ACINT;
- `test/prove_misure_sonar.cpp`: vernier measurements;
- `test/prove_sonarista.cpp`: delay, Sierra, classification, tracks lost and regained, experience, biologics and
  crossings, the AI's level and seed;
- `test/prove_sonarista_missione.cpp`: the sonar operator in the mission;
- `test/prove_sonar_enhanced.cpp`: the station (modes, trackers, the Alfa's slots, MASK in the cycle in both modes);
- block 3 (§2.10):
  - `test/prove_cascata_demon.cpp` (`cascata demon:`): history per time scale; manual cursors, locking onto the two
    series and the readout; the drawing;
  - `test/prove_rilevatore_righe.cpp` (`righe automatiche:`): a real line confirmed early, with stable id and drift;
    few false lines from the speckle; a line that fades and returns, two close lines that merge; repeatable; a weak line
    found by the integrator and one running through CPA followed;
  - `test/prove_righe_automatiche.cpp`: the list, the selection following the line, the lost line, the marks;
  - `test/prove_storia_cascata.cpp` (`storia delle cascate:`): decimation by maximum; when a line appeared; memory,
    saving and reloading;
  - `test/prove_vista_storia.cpp` (`vista storia:`): live, resolution, the cursor dragging the window; when it appeared,
    on the LOFAR and on the BTR across 0°;
- `test/prove_sonarista.cpp`: “sonar operator: own-ship lines, removed by the expert, partly left by the recruit”;
- `test/prove_righe_proprie.cpp` (`righe proprie:`): the sphere in all beams and stronger in the baffles, nothing without
  `proprio`; shaft speed and pump regime; the towed array only toward forward endfire; without the mask the 688 is
  mistaken for a 688, with the mask it is not; the damaged array;
- `test/prove_acustica.cpp`: “towed array blind while turning and at endfire, bearing error”.

## 7. Known limits and planned work

- The waterfall and the LOFAR are computed: no real signal goes through an FFT. The noise speckle is added noise with its
  own seed.
- The sonar operator does not use the station's waterfall: he works on the same simulation data, with his own errors.
- The AI sonar operator is in the mission (`missioni/src/missione_sonarista.cpp`). For units hostile to the player the
  adversary comes from the career block; friendly and neutral units have an average sonar operator.
  - Lines are computed every 5 s, only for hostile pairs with a solid track, for cost.
  - Its tracks decide the duration of the AI's acoustic contacts: below 800 until it has reported, below 1400 until it
    has classified.
  - Each classification is a `classificazione_ia` event in the log (believed class, right or not, confidence).
- MASK applies only to the station's ANALYZE: the sonar operator has his own mask, that of experience, and MASK does not
  change it.
- **How often the sonar operator is right** (measured on November 19, 2026: 85 runs of 17 scenes and missions, seeds 1-5,
  the final state of 3,723 tracks of the player and the AI; scripts in `tools/re/prove/sonarista_b/`). “Submarine” is
  the game's truth:

  | Level reported | Tracks | Is a submarine | Before Nov. 19 |
  |---|---:|---:|---:|
  | NONSUB | 1,075 | 5% | 6% |
  | POSSUB with no class | 827 | 6% | 7% (all POSSUB) |
  | POSSUB with a submarine class | 71 | 30% | |
  | PROBSUB | 19 | 74% | 47% |
  | CERTSUB | 0 | | 33% (2 of 6) |

  - **POSSUB with no class means “I don't know”:** it is the frequency of submarines among all contacts. NONSUB means
    that the lines, the DEMON or the sound say ship or biologic.
  - **The right class**, when it names one: player 67% on submarines, 68% on warships, 56% on civilians, 93% on
    biologics; AI 34%, 44%, 53%, 85%. Before November 19, on civilians, 12% and 29%. The AI sonar operator listens to more
    contacts, farther away and in more crowded scenes.
  - **Submarine class is lost with range:** right 11 of 14 within 3 km, 10 of 18 between 3 and 10, 4 of 23 between
    10 and 25, 0 of 4 beyond. The sonar operator now names more submarines (59 against 23), distant ones too: the right
    ones are 25 against 11, the percentage drops.
  - **The Victor III cannot be recognized from its lines:** 0 right classes out of 19. Its strongest lines are the 50 Hz
    electrical ones (50, 100, 150, 250), the same as Soviet merchants'; the pump at 36 Hz falls on a harmonic of their
    diesels (7.2 × 5). 7 of the 19 errors are tracks swapped at a crossing. One more rule (one non-electrical line needed
    to name) changed nothing; it remains a limit. The nature too: the Victor III is called NONSUB 28 times out of 46
    (before 21 of 32), almost always in the traffic of SCENE5A and of convoy S5, between 8 and 28 km.
  - **Swaps at crossings** remain the main source of error in crowded scenes (SCENE5A, convoy S5): a track that follows
    another source keeps the earlier classification until reassessment.
- **How often ANALYZE is right** (same measurement, 1,139 readings with the beam on the true bearing of each unit within
  40 km outside the baffles; “true” if the entry belongs to a source in the beam, ±12°, landscape included):

  | Target | Readings with lines | A name | The target among the names | True name | Before Nov. 19: among the names, true |
  |---|---:|---:|---:|---:|---:|
  | submarines | 131 | 30% | 2 of 39 | 56% | 1 of 31, 61% |
  | warships | 136 | 6% | 3 of 8 | 6 of 8 | 0 of 9, 8 of 9 |
  | civilians | 748 | 19% | 58% | 77% | 14%, 69% |
  | biologics | 114 | 22% | 0 of 25 | 36% | 0 of 11, 6 of 11 |

  - **A civilian's name is now almost always its own or a neighbor's:** with the LOFAR on rays and without the fringes
    the target is among the names 58 times out of 100, before 14.
  - **A submarine in the beam almost never gives its own name:** the wide beam of the sphere below 300 Hz picks up the
    stronger lines of nearby ships. The POSSUB step came out 10 times (3 on a submarine), PROBSUB never.
  - **The limits of the measurement:** readings with the mission paused, with the beam on the true bearing (the best
    case), hand-picked scenes, without a player maneuvering; the streamed TB-16 is not in this measurement.
- **Planned** (phase 4 of the AI interactions): the believed class in the contact. Until then, a false POSSUB does not
  become a target.

## 8. References

- Code: `nucleo/analisi_acustica.hpp`, `nucleo/src/analisi_acustica.cpp`, `nucleo/acint.hpp`,
  `nucleo/misure_sonar.hpp`, `nucleo/sonarista.hpp`, `nucleo/src/sonarista.cpp`, `app/sonar_enhanced.hpp`;
  `missioni/src/missione_sonarista.cpp`; block 3: `nucleo/rilevatore_righe.hpp`, `nucleo/storia_cascata.hpp`,
  `app/cascata_demon`, `app/righe_automatiche`, `app/vista_storia`.
- Research: dossier 02 §1.2, §10.5; dossier 09 §2-§4, §3.9 and §6.1; dossier 28 §4-§5 (own-ship lines).
- Design: `docs/11_comandi_e_stazioni.md` §11; `docs/18_interazioni_ia.md`; `docs/22_sonar_blocco2.md` §3;
  `docs/23_sonar_blocco3.md`.
