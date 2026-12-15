# C1. The sonar equation

*Author: disassembler session. Review of 28/10/2026 (Soviet array). Status: reviewed (editor: kit).*

## 1. What it is for

It decides who hears whom. Every time one unit listens for another, the game compares the noise that arrives with the
background noise and with the capability of the sensor. The margin left over is the **signal excess** (SE). With a
positive SE the contact is born and the track grows; with a negative SE the contact fades and is lost. The model is the
same for the player and for the AI, and for submarines and for ships. It is the heart of the hunt: it explains why
nobody hears a slow 688, why an Alfa at 20 knots can be heard a hundred miles away, and why you are deaf astern.

## 2. The model

The code is in `nucleo/acustica.hpp` and `nucleo/src/acustica.cpp` (`valuta`); the mission calls it in
`missioni/src/missione.cpp` (`Missione::ascolta_con_acustica`). All levels are in dB: sources and noises re 1 µPa at
1 m, spectral (per Hz) at the band frequency.

### 2.1 Passive

```
SE = SL − TL − (NL − DI) − DT − penalità
```

- `SL`: source level at the band frequency (chapter C4).
- `TL`: transmission loss between source and receiver (chapter C2).
- `NL`: background noise at the receiver. It is the power sum of the ambient noise (chapter C3) and the self-noise
  (`NL_proprio`) of the listening boat:

  ```
  NL_proprio = max(NL_macchina, NL_flusso + 60 log(V / V₀)) − 20 log(max(f, 100) / 1000) [+ baffles] [+ 30 if deaf]
  ```

  `V` is own speed in knots; `V₀` and the two levels (machinery, `NL_macchina`, and flow, `NL_flusso`) belong to the
  sensor (table at the end). Above 1 kHz self-noise falls by 20 dB per decade. At sea state 5 and above, sea noise on
  sensors near the surface is added (chapter C3).
- `DI`: array gain, from size and frequency:

  ```
  sphere and hull:  DI = 20 log(π D / λ)
  array:            DI = 10 log(2 L / λ)          λ = 1500 / f
  ```

  In the baffles the DI is 0 and self-noise rises by `baffles_db` (15 dB for the BQQ-5): the hull and the screw
  mask the beams.
- `DT`: the threshold, that is the signal-to-noise ratio required in the band:

  ```
  DT = 5 log(d / (W t)) − abilità       W = 0.7 f (one octave),  t = sensor integration time
  ```

  `d` is the detection index of the sensor (14 for the main sonars: false-alarm probability 10⁻⁴ and detection
  probability 0.5). `abilità` (skill) is the operator's skill, ±3 dB.
- `penalità` (penalty): 30 dB if the array is blind, that is in a turn beyond its limit or with the source in the
  forward endfire. The endfire is the two directions along the array axis; the forward one looks toward the boat.
  After a turn the penalty is 10 dB, decaying to zero over the straightening time.

The sensor tries all its bands (`bande_hz`) and keeps the best.

### 2.2 LOFAR: the lines

Sensors with `lofar_bin_hz` also listen for the tonal lines of the signature: the ship's electrical plant, the pumps,
the turbines, the blades (chapter C4). A line sits in a narrow bin `b` and is integrated over a long time `T`:

```
SE_riga = L_riga − TL − (NL + 10 log b − DI) − DT_riga
DT_riga = 5 log(d / (b T)) − abilità
```

- TB-16: b = 0.05 Hz, T = 120 s; BQQ-5 sphere: 0.1 Hz and 60 s; Soviet third generation: 0.2 Hz and 60 s.
- If a line (`riga`) does better than the broadband, the detection comes from it (`Rilevazione::lofar`).
- The best line SE is kept in `se_tonale_db` in any case: at +3 dB the lines can be read, and this is the clue for
  classification (chapter C5).

### 2.3 Active

```
SE = SL − 2 TL + TS − max(NL_banda − DI, RL) − DT
NL_banda = NL + 10 log(1 / τ)          DT = 10 log(d / 2) − abilità
```

- `SL`: ping level of the sensor (`sl_attivo_db`), `τ` the pulse length.
- `TS`: target strength from aspect: `TS = TS_prua + (TS_traverso − TS_prua) |sin φ|³` (bow, `prua`, and beam,
  `traverso`), plus a +4 dB lobe at ±7° from the beam.
- `RL`: **reverberation**, the power sum of three parts:
  - volume: `SL − 2 TL − 80 + 10 log(r² ψ c τ / 2)`, with ψ from the DI;
  - surface: the Chapman and Harris scattering strength with wind, over the annulus that returns together with the
    echo;
  - bottom: Lambert's law, −27 dB.
  A target with more than 2.5 knots of radial velocity stands out of the reverberation by 10 dB (Doppler). A boat
  bottomed on the seabed blends into the bottom reverberation.

### 2.4 The intercepted ping

A unit listening with an intercept receiver (WLR-9 on the 688, the Soviet intercept receivers) hears the others' ping
much farther away than the ping hears it: the path is one way only, not out and back.

```
SE_ping = SL_ping − TL − (NL + 10 log B − DI) − 5 log(d / (B τ))      B = 0.7 f
```

It is an energy detector over the pulse length, in a one-octave band.

### 2.5 Probability and fluctuation

- The detection probability for a given SE is `P = Φ(SE / σ)`, the cumulative normal (`probabilita_rilevazione`).
- The signal is not steady: for each pair (listener, listened-to) there is a slow **fluctuation**, an AR(1) process
  with a correlation time of 5 minutes and σ = 4 dB (`Fluttuazione`; constants `TAU_PASSIVO_S`, `SIGMA_DB` in
  `missione.cpp`). So a marginal contact comes and goes for minutes, not at every step.

| SE (dB) | −4 | 0 | +4 | +8 |
|---|---|---|---|---|
| P with σ = 4 dB | 0.16 | 0.50 | 0.84 | 0.98 |

### 2.6 From signal to contact

In the mission (`Missione::ascolta_con_acustica`):

1. the cadence is that of the original: one observer per step, in rotation (chapter A1);
2. for the observer, the best sensor of its suite is taken (the array only if streamed);
3. the pair's fluctuation is added to the SE;
4. track quality integrates the SE over time: `qualità += 0.55 · clamp(SE, −10, 20) · dt` (at most 1500).
   With a steady +10 dB the track becomes solid (quality 800) in about two and a half minutes;
5. with a negative SE the quality drops; at zero the contact is lost;
6. the measured bearing carries the sensor error (chapter C5); the array also gives the mirror bearing.

Own weapons, radar and visual count as +30 dB, with the position; ESM intercept as +5 dB, bearing only.

### 2.7 An example

Faeroe Islands in February, wind 7 m/s. The 688 listens at 150 m and 5 knots; a Victor III at 5 knots and 150 m on
the beam. The numbers come from the engine (`tools/manuale/esempi_acustica.cpp`).

| Range | Sensor | Band | SL | TL | NL | DI | DT | SE |
|---|---|---|---|---|---|---|---|---|
| 3 km | TB-16 | line at 250 Hz | 118.0 | 64.5 | 65.8 | 13.9 | 1.8 | **+12.7** |
| 3 km | BQQ-5 sphere | 1 kHz | 103.3 | 64.7 | 64.1 | 19.7 | −13.5 | **+7.7** |
| 10 km | TB-16 | line at 250 Hz | 118.0 | 74.6 | 65.8 | 13.9 | 1.8 | **+2.6** |
| 10 km | BQQ-5 sphere | 1 kHz | 103.3 | 75.3 | 64.1 | 19.7 | −13.5 | **−2.8** |
| 20 km | TB-16 | line at 250 Hz | 118.0 | 80.2 | 65.8 | 13.9 | 1.8 | **−2.9** |

- At 10 km the array hears the Victor by the line of its electrical plant; the sphere does not.
- Beyond 3 km the sound travels in the surface layer (the duct, chapter C2).
- The same Victor pinged by the active BQQ-5 at 10 km gives SE +4.3 dB, and the Victor hears the ping from much
  farther away.

Detection ranges on the beam, same environment, TB-16 (sphere in parentheses):

| Target | Range |
|---|---|
| Los Angeles at 5 kn | 6.4 km (1.8) |
| Akula at 5 kn | 4.3 km (1.8) |
| Kilo at 3 kn | 4.2 km (2.6) |
| Victor III at 5 kn | 13.6 km (8.0) |
| Akula at 15 kn | 26.1 km (15.3) |
| Charlie II at 5 kn | 68 km (32) |
| Alfa at 20 kn | 161 km (125) |

These examples use level A, without rays: they do not depend on the grid, which in the mission extends to 300 km
(chapter C2 §7).

### 2.8 The sensors

<!-- generato: sensori_sonar -->
| Sensor | Mode | Array (m) | Bands (Hz) | Integration (s), d | Self-noise: machinery / flow at V₀ (dB, kn) | Max speed (kn) | Blind sector | LOFAR: bin (Hz), T (s) |
|---|---|---|---|---|---|---|---|---|
| BQQ-5, sphere (passive) | passive | sphere 4.6 | 150, 300, 1000 | 10, 14 | 45 / 50 at 8 | 25 | baffles ±35°, +15 dB | 0.10, 60 |
| TB-16 (towed array) | passive | line array 73.0 | 50, 150, 300, 1000 | 30, 14 | 35 / 45 at 12 | 17 | endfire ±25°; turn rate above 0.3 °/s | 0.05, 120 |
| BQQ-5, sphere (active) | active, SL 225 dB, τ 0.5 s | sphere 4.6 | 3500 | —, 14 | 45 / 50 at 8 | 25 | baffles ±35° | — |
| WLR-9 (intercept receiver) | passive | hull 0.3 | 3500, 10000, 25000 | 1, 14 | 50 / 52 at 8 | 30 | — | — |
| MGK-400/503 (third generation) | passive | sphere 4.0 | 150, 300, 1000 | 10, 14 | 50 / 52 at 8 | 25 | baffles ±40°, +15 dB | 0.20, 60 |
| active sonar of Soviet submarines | active, SL 222 dB, τ 0.5 s | sphere 4.0 | 3500 | —, 14 | 50 / 52 at 8 | 25 | baffles ±40° | — |
| Soviet intercept receiver (Enisej) | passive | hull 0.3 | 3500, 10000, 25000 | 1, 14 | 55 / 55 at 8 | 30 | — | — |
| Soviet towed array (Skat, Pelamida) | passive | line array 80.0 | 50, 150, 300 | 10, 100 | 50 / 58 at 10 | 14 | endfire ±25°; turn rate above 0.3 °/s | 0.10, 120 |
| MG-200 Kerch (second generation) | passive | sphere 3.0 | 300, 1000 | 10, 14 | 56 / 55 at 7 | 22 | baffles ±45°, +15 dB | 1.00, 30 |
| csu83 | passive | sphere 1.6 | 300, 1000, 3500, 10000 | 10, 14 | 45 / 50 at 8 | 18 | baffles ±40°, +15 dB | 0.20, 60 |
| csu83_attivo | active, SL 215 dB, τ 0.1 s | sphere 1.6 | 10000 | —, 14 | 45 / 50 at 8 | 18 | baffles ±40° | — |
| fas3 | passive | hull 12.0 | 1000, 3500 | 20, 14 | 45 / 50 at 8 | 15 | baffles ±30°, +10 dB | 0.10, 60 |
| SQS-53 (passive) | passive | sphere 5.0 | 1000, 3500 | 10, 14 | 60 / 56 at 10 | 30 | baffles ±30°, +15 dB | 1.00, 30 |
| SQS-53 (active) | active, SL 235 dB, τ 1.0 s | sphere 5.0 | 3500 | —, 14 | 60 / 56 at 10 | 30 | baffles ±30° | — |
| sqr19 | passive | line array 242.0 | 50, 150, 300, 1000 | 30, 14 | 40 / 48 at 12 | 25 | endfire ±25°; turn rate above 0.3 °/s | 0.05, 120 |
| type2016 | passive | sphere 4.0 | 1000, 3500 | 10, 14 | 60 / 56 at 10 | 30 | baffles ±30°, +15 dB | 1.00, 30 |
| type2016_attivo | active, SL 228 dB, τ 0.5 s | sphere 4.0 | 10000 | —, 14 | 60 / 56 at 10 | 30 | baffles ±30° | — |
| type2031z | passive | line array 500.0 | 50, 150, 300 | 30, 14 | 46 / 50 at 12 | 20 | endfire ±25°; turn rate above 0.3 °/s | 0.05, 120 |
| sqs35_vds | passive | sphere 4.8 | 3500, 10000 | 10, 14 | 50 / 52 at 10 | 20 | — | — |
| sqs35_vds_attivo | active, SL 220 dB, τ 0.5 s | sphere 4.8 | 10000 | —, 14 | 50 / 52 at 10 | 20 | — | — |
| sqr18a | passive | line array 200.0 | 50, 150, 300, 1000 | 30, 14 | 42 / 50 at 12 | 20 | endfire ±25°; turn rate above 0.3 °/s | 0.10, 120 |
| polinom | passive | sphere 7.0 | 300, 1000, 3500 | 10, 14 | 64 / 58 at 10 | 30 | baffles ±30°, +15 dB | 0.50, 60 |
| polinom_attivo | active, SL 232 dB, τ 1.0 s | sphere 7.0 | 3500 | —, 14 | 64 / 58 at 10 | 30 | baffles ±30° | — |
| polinom_vds | passive | sphere 4.0 | 1000, 3500 | 10, 14 | 54 / 54 at 10 | 20 | — | 0.50, 60 |
| polinom_vds_attivo | active, SL 226 dB, τ 1.0 s | sphere 4.0 | 3500 | —, 14 | 54 / 54 at 10 | 20 | — | — |
| bow sonar of Soviet ships | passive | sphere 4.0 | 1000, 3500 | 10, 14 | 64 / 58 at 10 | 30 | baffles ±30°, +15 dB | 1.00, 30 |
| MG-332 Titan-2 (active) | active, SL 228 dB, τ 0.5 s | sphere 4.0 | 3500 | —, 14 | 62 / 58 at 10 | 30 | baffles ±30° | — |
| shelon_vds | passive | sphere 1.5 | 3500, 10000 | 10, 14 | 50 / 55 at 3 | 3 | — | — |
| shelon_vds_attivo | active, SL 215 dB, τ 0.1 s | sphere 1.5 | 10000 | —, 14 | 50 / 55 at 3 | 3 | — | — |
| SQS-56 (active) | active, SL 222 dB, τ 0.5 s | sphere 2.5 | 10000 | —, 14 | 60 / 56 at 10 | 30 | baffles ±30° | — |
| vega_vds | passive | sphere 2.5 | 3500, 10000 | 10, 14 | 54 / 55 at 10 | 18 | — | — |
| vega_vds_attivo | active, SL 222 dB, τ 0.5 s | sphere 2.5 | 3500 | —, 14 | 54 / 55 at 10 | 18 | — | — |
| sqs36 | passive | sphere 3.0 | 3500, 10000 | 10, 14 | 60 / 56 at 10 | 25 | baffles ±30°, +15 dB | — |
| sqs36_attivo | active, SL 218 dB, τ 0.5 s | sphere 3.0 | 10000 | —, 14 | 60 / 56 at 10 | 25 | baffles ±30° | — |
| sa950 | passive | sphere 1.5 | 10000, 25000 | 10, 14 | 60 / 58 at 10 | 25 | baffles ±30°, +15 dB | — |
| sa950_attivo | active, SL 212 dB, τ 0.2 s | sphere 1.5 | 25000 | —, 14 | 60 / 58 at 10 | 25 | baffles ±30° | — |
| salmon_vds | passive | sphere 1.5 | 3500, 10000 | 10, 14 | 50 / 54 at 10 | 18 | — | — |
| salmon_vds_attivo | active, SL 215 dB, τ 0.3 s | sphere 1.5 | 10000 | —, 14 | 50 / 54 at 10 | 18 | — | — |
<!-- fine: sensori_sonar -->

**The Soviet array** (Skat-KS on the Victor III, Pelamida on the Akula; October 28, 2026, disassembler session): 200 m
of array but 80 m of effective aperture, 10 s of integration with detection index 100, and a self-noise of 50 / 58 dB,
higher than that of the TB-16. It is all an **ESTIMATE** (dossier 04 §3 and §6.2), tuned so that the detection
advantage between the classes of dossier 24 §5.1 stays within 4 dB. The first version had 200 m of aperture, 30 s,
index 14 and 38 / 48 dB. The isolation of own-ship lines for each sensor is in chapter C5 §2.9.

Which sensors each class carries:

<!-- generato: suite_sonar -->
| Class | Sensors |
|---|---|
| Los Angeles (SSN-688, Flight I) | BQQ-5, sphere (passive), TB-16 (towed array), BQQ-5, sphere (active), WLR-9 (intercept receiver) |
| Sturgeon (SSN-637) | BQQ-5, sphere (passive), TB-16 (towed array), BQQ-5, sphere (active), WLR-9 (intercept receiver) |
| Trafalgar (Royal Navy) | BQQ-5, sphere (passive), TB-16 (towed array), BQQ-5, sphere (active), WLR-9 (intercept receiver) |
| Victor III (Project 671RTM) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej), Soviet towed array (Skat, Pelamida) |
| Akula I (Project 971) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej), Soviet towed array (Skat, Pelamida) |
| Oscar II (Project 949A) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej), Soviet towed array (Skat, Pelamida) |
| Typhoon (Project 941) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej), Soviet towed array (Skat, Pelamida) |
| Kilo (Project 877) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Alfa (Project 705) | MG-200 Kerch (second generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Charlie II (Project 670M) | MG-200 Kerch (second generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Foxtrot (Project 641) | MG-200 Kerch (second generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Victor I (Project 671) | MG-200 Kerch (second generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Delta III (Project 667BDR) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Sierra I (Project 945) | MGK-400/503 (third generation), active sonar of Soviet submarines, Soviet intercept receiver (Enisej) |
| Ohio (SSBN-726) | BQQ-5, sphere (passive), TB-16 (towed array), BQQ-5, sphere (active), WLR-9 (intercept receiver) |
| Type 206 (U 13-30) | csu83, csu83_attivo, fas3, WLR-9 (intercept receiver) |
| Ticonderoga (CG-47) | SQS-53 (passive), SQS-53 (active), sqr19 |
| Type 22 Broadsword (Batch 1) | type2016, type2016_attivo |
| Type 22 Boxer (Batch 2) | type2016, type2016_attivo, type2031z |
| Knox (FF-1052) | SQS-53 (passive), SQS-53 (active), sqs35_vds, sqs35_vds_attivo, sqr18a |
| Udaloy (Project 1155) | polinom, polinom_attivo, polinom_vds, polinom_vds_attivo |
| Grisha III (Project 1124M) | bow sonar of Soviet ships, MG-332 Titan-2 (active), shelon_vds, shelon_vds_attivo |
| Oliver Hazard Perry (FFG-7) | SQS-53 (passive), SQS-56 (active), sqr19 |
| Kidd (DDG-993) | SQS-53 (passive), SQS-53 (active) |
| Spruance (DD-963) | SQS-53 (passive), SQS-53 (active), sqr19 |
| Krivak II (Project 1135M) | bow sonar of Soviet ships, MG-332 Titan-2 (active), vega_vds, vega_vds_attivo |
| Kara (Project 1134B) | bow sonar of Soviet ships, MG-332 Titan-2 (active), vega_vds, vega_vds_attivo |
| Slava (Project 1164) | bow sonar of Soviet ships, MG-332 Titan-2 (active) |
| Kirov (Project 1144) | bow sonar of Soviet ships, MG-332 Titan-2 (active) |
| Koni (Project 1159) | bow sonar of Soviet ships, MG-332 Titan-2 (active) |
| Nanuchka I (Project 1234) | bow sonar of Soviet ships |
| Ugra (Project 1886) | bow sonar of Soviet ships |
| Nimitz (CVN-68) |  |
| Kitty Hawk (CV-63) |  |
| Iowa (BB-61) |  |
| Sacramento (AOE-1) |  |
| Hauk (Norwegian fast attack craft) |  |
| Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk) |  |
| Merchant ship (Ravenstvo, Leninskiy Komsomol type) |  |
| Tanker (Sea Isle City, 1981) |  |
| Distant-water trawler (Atlantic Peace, 1987) |  |
| Bulk carrier |  |
| Coastal tanker and chemical tanker |  |
| Ro-ro passenger ferry |  |
| Ocean-going tug |  |
| Diesel-electric icebreaker |  |
| Oceanographic research ship |  |
| Soviet large freezer trawler (BMRT) |  |
| Coastal fishing boat (longliner, gillnetter) |  |
| Purse seiner |  |
| BQM-74C Chukar (target drone) |  |
| Oslo (F300) | sqs36, sqs36_attivo |
| Stockholm (K11) | sa950, sa950_attivo, salmon_vds, salmon_vds_attivo |
| Nacken (A14) | csu83, csu83_attivo, fas3, WLR-9 (intercept receiver) |
<!-- fine: suite_sonar -->

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Form of the equation, passive and active | dossier 02 §1.1 [Urick] | high |
| DT of the energy detector, `5 log(d/(W t))`, d = 14 | dossier 02 §1.2 [Urick] | high (form); **ESTIMATE** the value of d |
| DI of sphere and array | dossier 02 §1.2 | high (form); medium the dimensions |
| Self-noise `60 log(V/V₀)`, machinery and flow levels | dossier 02 §2.5 | **ESTIMATE**: tuned so that a 688 at 5 knots hears a Victor III at about 10 km |
| Baffles: 15 dB and zero DI | dossier 02 §2.5 | **ESTIMATE** |
| LOFAR bins and times | dossier 02 §1.2, §2.7 | medium |
| Volume reverberation −80 dB, bottom −27 dB | dossier 02 §1.3 [Mackenzie 1961] | medium |
| Surface: Chapman and Harris | dossier 02 §1.3 [Chapman-Harris 1962] | high |
| Target strength by aspect, +4 dB lobe | dossier 02 §1.4 | medium |
| Fluctuation: 5 minutes, 4 dB | dossier 02 §1.6 (2-10 minutes, 3-6 dB) | medium |
| Track quality, 0.55 per dB per second | game choice | **ESTIMATE**: two and a half minutes for a solid track at +10 dB |
| Intercepted ping | dossier 24 §5.1 | high (form) |

All sensor tuning values are GAME ESTIMATES (dossier 02 §10.6): the real performance figures are classified.

## 4. Classic and Enhanced

In the Classic, detection is the additive formula of the original (`docs/originale/sensori_e_navigazione.md` §3.3):

```
T = G + S · (Nb + 40 − ⌊32 v_oss / v_tutta⌋) + E
```

- `G` is the gain of the bow sector (±30°, ±90° with the array), `S` the observer's sonar, `Nb` the target's noise at
  its speed, `E` the acoustic events.
- There is a contact if T exceeds the per-axis distance, at most 20 nm. Each layer between the depths halves G and
  divides the noise by 4.
- A stationary observer hears almost everything in the bow sector out to 10-17 nm.

The sonar equation applies only in the Enhanced, with the simulation rule. The cadence (who observes at each step)
remains that of the Classic, because the scripts and the AI depend on that timing.

## 5. How it shows in the game

- **Sonar station** (Volume 1, ch. 3): contacts are born, blink while the SE is negative and become solid with
  quality.
- **Messages**: 310 new contact, 311 torpedo in the water, 312 we are being pinged, 313 we are cavitating, 314 array
  blind in turn; 340 and 341 classified submarine or ship, 344 contact cavitating, 345 transient, 346 biologic, 347 new
  LOFAR line.
- **Own speed**: going slow is the way to hear. Above the maximum speed of a sensor (TB-16 17 knots, BQQ-5 25) the
  sensor is deaf (+30 dB of self-noise).
- **Baffles**: a contact astern disappears. You turn to clear your baffles (Volume 1, ch. 3).

## 6. Calibration and tests

- **Order of magnitude** (dossier 02 §10.6): off the Faeroes in winter, with the TB-16 at 5 knots, a quiet 688 or
  Akula is heard at 4-6 km, a Victor III at 13, a Charlie II at 70.
- **Ping intercept**: the BQS-15 pulse is intercepted at 9.4 km in the beam and at 6.7 km outside it (dossier 24
  §5.1). Before a fix it was overestimated by 32 dB.
- **Pair advantage** (dossier 24 §5.1): the detection differences between the 1989 classes come out of the engine
  within 4 dB of the dossier, without adjustments.

Tests in `test/prove_acustica.cpp`:
- “sonar equation, relative ranges, active and probability”;
- “stationary AR(1) fluctuation with the given sigma”;
- “towed array blind in turns and in the endfire, bearing error”;
- “intercept of an active pulse (counter-detection)”;
- “LOFAR on the tonals”;
- “the BQS-15 pulse at the intercept receiver”;
- “the detection advantage between the 1989 classes comes out of the engine”.

Then `test/prove_acustica_missione.cpp` (detection in the mission) and `test/prove_acustica_asw.cpp` (the asymmetry
between the 688 and the Alfa, at least 5 times).

## 7. Known limits and planned work

- Only one sensor at a time gives the detection, the best one: signals from different sensors do not add up.
- The DT does not change with the chosen false-alarm probability: it is fixed per sensor.
- False contacts come from the soundscape and from the sonar operator (chapter C5), not from random noise above
  threshold.
- The soundscape (biologics, fishing, distant shipping) exists only within the 100 km disc around the player. AI
  listeners inside the disc hear the same instances, every 10 s and within 30 km, and pass them to their sonar
  operator, who can get them wrong (phase 2 of the AI-to-AI interactions; `Missione::passo_paesaggio`). Outside the
  disc the AI hears only the units: the sea far from the player is emptier than the sea nearby.

## 8. References

- Code: `nucleo/acustica.hpp`, `nucleo/src/acustica.cpp` (`valuta`, `soglia`, `indice_direttivita`,
  `rumore_proprio`, `probabilita_rilevazione`, `Fluttuazione`); `missioni/src/missione.cpp`
  (`ascolta_con_acustica`).
- Data: `data/motore/acustica.toml` `[sensori.*]` and `[suite]` (from `tools/pipeline/acustica.py`).
- Examples: `tools/manuale/esempi_acustica.cpp`.
- Research: dossier 02 §1, §2.5, §10; dossier 24 §5.
- Original: `docs/originale/sensori_e_navigazione.md` §3.
