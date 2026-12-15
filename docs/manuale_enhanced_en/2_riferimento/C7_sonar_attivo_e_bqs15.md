# C7. Active sonar and BQS-15

*Author: kit session, for the runtime session. Review of 28/10/2026 (intercept and torpedo warning). Status: reviewed (runtime session, 27/10/2026), editor: kit.*

## 1. What it is for

Active sonar sends out a ping and listens for the echo. In exchange it gives what passive sonar does not: the range,
and with it the target's position in a single shot. The price is high. The ping travels only one way to whoever is
listening, while the echo has to make the round trip: the pinged boat hears the ping much farther out than the pinger
hears the echo. A ping tells everyone where you are. That is why in the game it is used for the final range before
firing, when surprise no longer matters. AI ships also use it to hold down a detected submarine: every ping warns you
that they are hunting you. The 688's **BQS-15** is a high-frequency, short-range active sonar for mines. When it is
on, it sweeps ahead every 8 seconds and puts the mines on the chart. It, too, can be heard.

## 2. The model

The active sonar equation and the probability of detection are in chapter C1 (§2.3 and §2.4). This chapter explains
the parts: target strength, reverberation, Doppler, the threshold, the ping in the mission, counter-detection and the
BQS-15. The code is in `nucleo/src/acustica.cpp` (`valuta`, `forza_bersaglio`, `forza_superficie_db`) and in
`missioni/src/missione.cpp` (`Missione::impulso_sonar_enhanced`, `Missione::intercetta_impulso`); the BQS-15 is in
`missioni/src/missione_bqs15.cpp`.

### 2.1 The active sonars

A sensor is active if it has `modo = "attivo"` in `data/motore/acustica.toml`. Besides the fields every sensor has
(C1 §2.8) it has the ping level `sl_attivo_db` (dB re 1 µPa at 1 m), the duration `impulso_s` (s) and, for FM pulses
with pulse compression, `risoluzione_s` (1/B, the equivalent duration after compression). It has a single band, one of
those in the model (`BANDE_HZ`: 50, 150, 300, 1000, 3500, 10,000, 25,000 Hz).

| Sensor | Fitted to | SL (dB) | Band (Hz) | Pulse (s) |
|---|---|---|---|---|
| `bqq5_attivo` (BQQ-5, sphere) | Los Angeles, Sturgeon, Trafalgar | 225 | 3500 | 0.5 |
| `sovietico_attivo` | all Soviet submarines | 222 | 3500 | 0.5 |
| `sqs53_attivo` (SQS-53) | Kidd, Spruance | 235 | 3500 | 1.0 |
| `sqs56_attivo` (SQS-56) | Oliver Hazard Perry | 222 | 10,000 | 0.5 |
| `titan2_attivo` (MG-332 Titan-2) | Krivak II, Kara, Slava, Kirov, Koni | 228 | 3500 | 0.5 |

Source: `data/motore/acustica.toml [sensori.*]` and `[suite]`; the full generated table is in chapter C1 §2.8.

- A ship with no suite but with the original game's sonar (`sonar` > 0) gets `sqs53_attivo` if it is Western and
  `titan2_attivo` if it is Soviet (`Missione::sensori_acustici`).
- The Nanuchka has no active sonar. Aircraft, weapons and decoys do not ping with a hull sonar.
- The active sensors of airborne ASW (DICASS buoys, RGB-55A, AQS-13 and VGS dipping sonars) use the same equation,
  with a given array gain, an omnidirectional echo and a range error (`sigma_distanza_m`): they are in chapter E5.

### 2.2 Target strength

Target strength TS (dB) says how much of the energy striking a target it sends back. It depends on the aspect φ, the
angle between the target's heading and the direction the ping comes from (0 = bow-on, 90 = beam-on):

```
TS(φ) = TS_prua + (TS_traverso − TS_prua) · |sin φ|³ + 4 · exp(−((φ − 90) / 7)²)
```

- `TS_prua` (bow), `TS_traverso` (beam): from the signature,
  `data/motore/acustica.toml [firme.<classe>] ts_prua_db, ts_traverso_db`.
- The last term is the specular lobe: exactly +4 dB at the beam, falling to +1.5 dB at 7° off the beam.
- Library sources (biologics, civilian sources) use a fixed value, the entry's `ts_db`.

Values in the data:

| Target | Bow TS (dB) | Beam TS (dB) |
|---|---|---|
| Los Angeles, Sturgeon, Trafalgar, Charlie II, Foxtrot, Kilo | 12 | 25 |
| Victor III, Alfa, Akula (anechoic coating) | 2 | 15 |
| Oscar II, Typhoon | 15 | 30 |
| frigates and destroyers | 18-22 | 30-35 |
| Nanuchka, AGI | 15 | 28 |
| Kirov, Iowa, Nimitz, cargo ship, tanker | 25 | 40 |
| Sacramento, merchant ship | 25 | 38 |
| heavyweight torpedoes (Mk 48, Type 53, generic) | −25 | −20 |
| lightweight torpedoes (Mk 46, AT-1) | −28 | −23 |
| ADC Mk 2 decoy | 10 | 10 |
| biologic | 0 | 10 |

The anechoic coating takes 10 dB off every aspect (`tools/pipeline/acustica.py`, dossier 02 §1.4). A Victor III
beam-on therefore gives 19 dB, bow-on 2 dB; at 45° about 6.6 dB. A 688 in the same conditions gives 29, 12 and
16.6 dB.

The mobile decoy (MG-74, MOSS) takes the signature of the boat that launched it, and so its TS as well
(`Missione::sorgente_acustica`, chapter D2). A wreck (sheet I10) is “mute”: no noise, but the echo remains.

### 2.3 Reverberation

Reverberation RL is the echo from everything else: the water, the surface and the bottom. In the equation the signal
is compared with the greater of the noise and RL (C1 §2.3). RL is the power sum of three parts, computed for the
sensor's band.

**Volume.**

```
RL_volume = SL − 2 TL + Sv + 10 log V          V = r² · ψ · c · τ / 2          ψ = 4π · 10^(−DI/10)
```

- `Sv` = −80 dB: volume scattering strength, midway between −90 and −70 (`SV_VOLUME_DB`).
- `r` the horizontal range, `c` = 1500 m/s, `τ` the pulse duration.
- `ψ` the equivalent solid angle of the beam, from the array gain DI. For the BQQ-5 at 3500 Hz the DI is 30.6 dB and
  ψ = 0.011 sr.
- `TL` is the same loss as the echo's: volume reverberation and echo rise and fall together.

**Surface** (Chapman and Harris, 1962). The model takes the ring of sea surface that returns its echo together with
the target, that is, at the same slant range R:

```
Ss = 3.3 β log(θ / 30) − 42.4 log β + 2.6          β = 158 · (v · f^(1/3))^(−0.58)
RL_superficie = SL − 2 TL_sup + Ss + 10 log(R · Φ · c · τ' / 2) − lobo(θ)
```

- `v` the wind in knots (at least 1), `θ` the grazing angle in degrees, limited to between 0.1 and 30.
- The ceiling on Ss is −20 dB (`SS_MASSIMA_DB`, ESTIMATE).
- `Φ` is the horizontal beamwidth in radians (for the sphere 58.4 λ / D: 5.4° for the BQQ-5 at 3500 Hz); for an
  omnidirectional sensor it is the full circle.
- `τ'` is the pulse resolution: `risoluzione_s` if there is one (compressed FM), otherwise the duration.
- `TL_sup` is the loss to the point on the surface, at horizontal range √(R² − z²).
- The transducer is at least 3 m deep (`QUOTA_MIN_RIVERBERAZIONE_M`): for ships, the keel.

**Bottom** (Lambert's law). The same ring, on the bottom:

```
RL_fondo = SL − 2 TL_fondo − 27 + 20 log(h / R) + 10 log(R · Φ · c · τ' / 2) − lobo(θ)
```

- −27 dB is the Lambert constant (`SB_FONDO_DB`, Mackenzie 1961); `20 log(h / R)` is the law's `10 log sin²θ`, with
  `h` the height of the transducer above the bottom.
- The bottom counts only if the depth of water is known and the slant range exceeds the height above the bottom.

**Vertical lobe.** Surface and bottom seen at an angle fall outside the beam. The code attenuates both ways with a
Gaussian lobe as wide as the beam (ESTIMATE):

```
lobo(θ) = 2 · min(30, 3 x²)          x = θ / (Φ_gradi / 2)
```

`lobo` (lobe), with `Φ_gradi` the beamwidth in degrees: 3 dB each way at the half-beam point, at most 60 dB in all.

**Bottomed boat.** If the target is sitting on the bottom (or is a wreck) its echo merges with the bottom. RL becomes
at least the bottom reverberation at the target's range, over the same loss as the echo:

```
RL ≥ SL − 2 TL − 27 + 10 log(r · Φ · c · τ / 2)
```

Here the true pulse duration counts, not the resolution. This is why bottoming hides you from active sonars
(Volume 1, §2.5).

### 2.4 Doppler

A CW pulse separates a moving target from the reverberation. The radial speed is the difference between the target's
speed and the pinger's, each projected onto the line between them (`V_bersaglio`, `rotta_b`: target speed and
course; `V_pinger`, `rotta_p`: the pinger's; `rilevamento`: bearing):

```
v_rad = V_bersaglio · cos(rotta_b − rilevamento) − V_pinger · cos(rotta_p − rilevamento)
```

With |v_rad| > 2.5 knots (`DOPPLER_RIVERBERAZIONE_KN`) RL drops by 10 dB (`DOPPLER_GUADAGNO_DB`). The gain is a
step: 2.4 knots are worth nothing, 2.6 are worth the full 10 dB. A stationary target, or one moving across the
pinger's line of sight, gets none.

### 2.5 Noise and threshold

- The noise NL is the usual one (ambient plus self-noise, C1 §2.1), integrated over the pulse bandwidth:
  `NL_banda = NL + 10 log(1/τ)`. For a 0.5 s pulse that is +3 dB; for 1 s, zero.
- In the baffles (`baffles_gradi` each side of the stern: 35° for the BQQ-5, 30° for ship sonars, 40° for the Soviets)
  the DI is zero and self-noise rises by 15 dB (`baffles_db`), as with passive sonar. With a zero DI, ψ also becomes
  4π: volume reverberation rises by 30 dB. The sphere cannot see astern.
- The active threshold is that of a replica-correlator receiver: `DT = 10 log(d / 2) − abilità` (`soglia`;
  `abilità`, skill). With d = 14 that is 8.45 dB, ±3 dB for the operator's skill.
- The same threshold applies against noise and against reverberation.

### 2.6 An example: echo against volume reverberation

Volume reverberation and the echo have the same loss, so their ratio does not depend on the sea:

```
eco − RL_volume = TS − (Sv + 10 log V)
```

(`eco` is the echo level.) For the BQQ-5 (0.5 s pulse, ψ = 0.011 sr) `Sv + 10 log V` is −13.8 dB at 1 km, −4.3 dB
at 3 km and +6.2 dB at 10 km: it grows by 20 dB per decade. The table gives `eco − RL_volume`, to be compared with the
8.45 dB threshold:

| Target | 1 km | 3 km | 10 km |
|---|---|---|---|
| Victor III beam-on (TS 19 dB) | 32.8 | 23.3 | 12.8 |
| Victor III bow-on (TS 2 dB), no radial motion | 15.8 | 6.3 | −4.2 |
| the same with more than 2.5 knots radial | 25.8 | 16.3 | 5.8 |

The values are in dB, from the formulas of §2.2-2.4; only volume counts. Surface and bottom, the noise and the actual
loss can only make them worse. A bow-on Victor III at 10 km does not come out of the volume reverberation even with
Doppler. Beam-on it does. Chapter C1 (§2.7) gives the full equation for the same case: SE +4.3 dB at 10 km.

### 2.7 The ping in the mission

The ping is an event, not a sonar mode: each ping is a single evaluation
(`Missione::impulso_sonar_enhanced`).

1. **The sensor.** The first active sensor in the unit's suite. If the scenario gives the unit a `sonar_speciale`
   (sheet I09, `docs/09_schema_missioni.md` §4), that one takes its place: SL, frequency (moved to the nearest band),
   duration, FM resolution, array size and type. With no active sensor nothing happens.
2. **The echo.** For every other live unit, `valuta` is computed with the environment between the two (weather,
   profile, bottom) and the loss fields from ray tracing (C2). The ping covers the whole horizon outside the baffles
   (§2.5): an echo returns from every unit that exceeds the threshold, not only from those ahead. Volume 1 (§3.8)
   speaks of units “in the beam”: this chapter governs. Aircraft return no echo.
3. **The contact.** With SE ≥ 0 the pinger gets a contact with a position:
   - true range with a Gaussian error of 1% (σ);
   - true bearing with a Gaussian error of 1° (σ);
   - target depth, exact;
   - track quality at least 800 (solid) and signal `500 + 25 · SE`.
4. **Counter-detection.** The same ping goes, one way only, to the passive sensors of everyone else (§2.8).

The echo does not fluctuate: the decision is clear-cut, SE ≥ 0. The ping also leaves a 33 s acoustic event (300 steps
of the original, `evento_acustico`): for that time the pinger's radiated noise rises by 10 dB
(`Missione::sorgente_acustica`, `transitorio_db`).

Who pings:
- **the player**, with the ping button at the Sonar station (`TipoOrdine::impulso_sonar`). In the Enhanced, like the
  AI, you cannot ping again before the echo is back: 10 s between pings (`INTERVALLO_PING_S`, the echo from about
  7.5 km; symmetry, the user's choice of October 31, 2026). A ping ordered earlier is refused with message 414, “Sonar:
  the last ping hasn't come back yet”; the Classic keeps no limit on ping rate. With the sonar out of action the order
  is refused with message 63; in the Enhanced the damaged boat's sonar counts (computer and bow sonar at least at
  30%);
- **mission scripts**, with `m688.impulso_sonar(u)`: the original missions (TORPEX, ships on the attack) and the
  library. In the behavior library (`missioni/src/scenario_missione.cpp`) a ship pings at each evaluation of a
  contact with probability 0.05, 0.2, 0.4 or 0.7 depending on alert level (`PING`, the editor's “paranoia”);
- **AI reactions** (`missioni/src/missione_reazioni.cpp`): the nearest ASW ship “holding down” a detected submarine
  in a crisis pings every 30 s (`PING_OGNI_S`); in peacetime, a ship trailing a submarine tries a ping once a minute
  with the alert-level probability (`PING_ALLERTA`, the same values as the library). The rest is in chapter E6;
- **special sonars** with `ogni_s` > 0, on their own at a fixed rate.

### 2.8 Counter-detection

The ping reaches the listener over the one-way path only (C1 §2.4):

```
SE_ping = SL_ping − TL − (NL + 10 log B − DI) − 5 log(d / max(B τ, 1))          B = 0.7 f
```

- In the pulse band the receiver keeps the greater of this SE and the SE of the pinger's radiated noise.
- `Missione::intercetta_impulso` tries all the listener's passive sensors (sphere, streamed array, intercept
  receivers) and keeps the best.
- A sensor hears the ping only if it has a band falling in the same model band. The 3500 Hz ping is heard by the
  WLR-9, the Soviet intercept receiver (Enisej), the passive SQS-53 and the bow sonar of Soviet ships. Submarine
  spheres (bands up to 1000 Hz) do not hear it. The 10 kHz ping of the Perry's SQS-56 is heard only by intercept
  receivers.
- The WLR-9 and the Enisej have wide-aperture hydrophones, with no array gain (`di_fisso_db = 0`).
- The resulting contact has **bearing only** (Gaussian error of 1°), quality at least 400, signal
  `500 + 25 · min(SE, 40)`. This holds for the player and the AI alike.

Then:
- the player gets message 312 and the `ping_subito` event in the log;
- an AI unit hostile to the pinger raises its alert level (`evento_allerta`, “ping”);
- a hostile AI submarine in peacetime, within 2 nm (3704 m), with probability 0.7 opens 10 km at no more than
  12 knots, for 10 minutes, once per pair; not in the original missions;
- a submerged AI submarine hostile to the pinger gets the evasion stimulus: “close ping” within 5 km, “distant ping”
  beyond (chapter E6).

### 2.9 The BQS-15

The AN/BQS-15 is the high-frequency sonar in the 688's sail. The model handles mines and, under the pack ice, ice
keels: every 5 s `spazzata_volta` measures the keels ahead for the boat's ice canopy (chapter E11 §2.2), with the
upward-looking sounder. Obstacles other than ice and mines, and the bottom ahead, it does not see. All the figures are
GAME ESTIMATES from dossier 06, because the real ones are classified.

- **The player's Alfa** has the Soviet mine-avoidance sonars: the MG-70 and, on the boats that carry it, the MG-24,
  with their own messages (493-495 for the MG-70, 496-498 for the MG-24: on, mine, off), their own ranges
  (`fattore_portata`) and their own emission. They work like the BQS-15: the same order (Ctrl+M), the same sweeps, the
  same detections.

- **Fitted to:** every class whose name starts with `los_angeles` (`Missione::ha_bqs15`), in the Enhanced only (it
  needs the Enhanced acoustics or the Enhanced torpedoes).
- **On and off:** order `bqs15` (Ctrl+M), function `m688.bqs15(u [, acceso])` for scripts. The first sweep starts at
  once.
- **The sweep:** every 8 s (`SPAZZATA_S`), the forward sector of ±60° in azimuth (`SETTORE_DEG`) and from −30° to
  +45° in elevation.
- **The range:** from the three-dimensional distance, with a factor for own speed:

  ```
  portata = P · f(v)        P = 1100 m for a moored mine, 450 m for a bottom mine
  f(v) = 1 up to 5 kn;  1 − 0.03 (v − 5) up to 15 kn;  0.7 − 0.06 (v − 15) up to 20 kn;  0.4 beyond
  ```

  (`portata`: detection range.) A mine is moored if it is more than 2 m above the bottom (`ORMEGGIO_MIN_M`). At 10
  knots a moored mine is seen at 935 m, at 15 knots at 770 m, at 25 knots at 440 m.
- **The measurement:** range with a 5 m error (σ), azimuth and elevation with 1° (σ). The estimated position and depth
  are updated at every sweep while the mine is in the sector. Mines that have already exploded or are running are not
  seen.
- **Who keeps the detections:** the player (`mine_scoperte()`) and, since October 30, 2026, the AI as well, for
  symmetry. An AI submarine with its BQS-15 on, or with the Soviet MG-70 and MG-24 mine-avoidance sonars, keeps its
  detected mines and the pilot steers around them at 300 m (`Missione::evita_mine`, chapter D4 §2.8).
- **Counter-detection:** each sweep is a 205 dB pulse at 25 kHz for 10 ms. It reaches every unit through
  `intercetta_impulso`: at full level if the unit is in the forward sector (azimuth only is checked), 25 dB down (the
  sidelobes, `LOBI_DB`) if it is outside. At 25 kHz only intercept receivers (WLR-9, Enisej) hear it. The same holds,
  since November 18, 2026, for the sweeps of the BQS-8 and the MG-70 under the pack and of the MG-70 and the MG-24 on
  the bottom (`Missione::spazzata_udibile`); before then they reached only the intercept receivers. Whoever hears it
  reacts as to a ping (§2.8): alert, peacetime withdrawal, evasion stimulus. Counter-detection exists only with the
  acoustics.

The range calculation in dossier 06 §1.1: SL 205 dB, NL 66 dB in the 500 Hz band at sea state 3, DI 20 dB, DT
10 dB; a moored mine with TS −15 dB is seen out to where 2 TL ≤ 134 dB, about 1.1 km. The game uses the fixed range,
not the sonar equation.

#### The Sturgeons' BQS-8

The Sturgeons do not have the BQS-15 but their own ice sonar, the AN/BQS-8 (dossier 34, by the disassembler
session). The BQS-14 was fitted only to the Lipscomb (SSN 685), the BQS-14A to the Parche.
- **What it looks at:** from the horizon upward, ±45° ahead, with half the BQS-15's range: the pack-ice keels out to
  about 1,250 m.
- **What it does not see:** mines and the bottom (ESTIMATE: no open source says it detected mines).
- **The player** with a Sturgeon turns it on and off with the BQS-15 key (Ctrl+M): messages 490 “BQS-8 on” and 491
  off. The keel warning is message 487 “Ice sonar: keel ahead!”.
- **The AI:** the Sturgeon keeps it on under the pack, except when it is running silent. Its sweep is a 205 dB pulse
  at 40 kHz and 5 ms that others hear like the BQS-15's: the intercept receivers and the passive sensors that reach
  the band (`missione_ghiaccio.cpp`, `spazzata_udibile`). The BQS-8 does not sound the
  bottom: the AI's bottom sweep (`missione_fondale_ia.cpp`) applies only to sonars that look below the horizon.
- Its row is in the table in chapter C1.

### 2.10 The intercept receiver and the torpedo warning (sonar block 2, E)

Enhanced only, with the acoustics. The pure module is `nucleo/intercettazione.hpp` (disassembler session). The hook
into the mission is `missioni/src/missione_intercettazione.cpp` (runtime session). The station page is
`app/pagina_intercettazione` (trailer-1, wired in by the main session). The design is in `docs/22_sonar_blocco2.md` §2,
the research in dossier 28 §1-§3.

The contact from the ping in §2.8 stays as it is. The intercept receiver adds what a real WLR-9 does on top:
- it **measures** every pulse;
- it **links** pulses into tracks by emitter;
- it **tells** what is emitting them;
- it **sets off** the torpedo warning.

**Who emits** (`Missione::emetti_impulso`):
- the hull-mounted active ping (`impulso_sonar_enhanced`), including the scenarios' special sonar with its own
  frequency;
- the BQS-15, at full level in the forward sector and 25 dB down outside it;
- active torpedo seekers, at each of their pings: the ping interval shortens as the seeker closes the target.

The emission catalog (`[emissioni.*]` in `acustica.toml`) gives each one a type, frequency, duration, CW or FM and
typical repetition interval. For example: SQS-53 3.3 kHz, 1.5 s, FM, every 25 s; BQQ-5 3.5 kHz, 0.5 s, CW, every
60 s; BQS-15 25 kHz, 10 ms, every 8 s, like the sweep (§2.9). The seekers come
from the library's `ping_testa_*` transients.

**The receivers** (`[intercettatori.*]`, all **ESTIMATE**; dossier 28 §1.3 and §2):

| Receiver | Classes | Bands (kHz) and bearing error | Threshold, resolution | Measures | False alarms |
|---|---|---|---|---|---|
| WLR-9 | Los Angeles, Sturgeon, Trafalgar | 1-6 ±12°, 6-15 ±6°, 15-45 ±6°, 45-100 ±8° | 10 dB, 100 Hz | duration | 0.1 per hour |
| Skat | Victor III, Akula, Oscar, Typhoon | 1.5-12 ±8°, 12-60 ±6° | 10 dB, 100 Hz | duration and CW/FM | 0.5 per hour |
| Rubikon | Kilo | 1.5-12 ±12°, 12-40 ±10° | 12 dB, 200 Hz | duration | 1 per hour |
| Rubin | Alfa, Charlie II, Foxtrot | 2-10 ±15°, 10-40 ±15° | 12 dB, 300 Hz | frequency and bearing only | 2 per hour |

The threshold is the signal-to-noise ratio in a 1 kHz channel, with the one-way pulse and the self-noise at the unit's
intercept sensor. False alarms are spurious intercepts from own ship: the Soviet “Skat-3” really had them
(Kazakov 2019).

**The measurements.** Each intercept has:
- the frequency, with one-way Doppler;
- the duration, if the receiver measures it;
- the level above threshold;
- the bearing, with the band's error;
- CW or FM, for the Skat only.

The errors come from the seed and the instant: the same game gives the same measurements.

**The tracks.** An intercept goes into the track in the same band with frequency within 400 Hz (or 3%) and bearing
within 15° (or three times the band's error), if that track's last intercept is recent (2 minutes, or four repetition
intervals). Otherwise it opens a new track. A track keeps the last 12 intercepts. From these the receiver estimates:
- the **repetition interval** (PRI), as the median of the intervals;
- the **bearing drift**, in degrees per minute over the last minute, with its error;
- the **level rise**, scaled to 10 s;
- the **Doppler**: + if the frequency lies above the nearest typical frequency in the band, − if below, beyond the
  resolution.

The history of the last 30 minutes is kept for the page's waterfall.

**The emitter class** (`valuta_traccia`):

| Class | Condition |
|---|---|
| weapon seeker | 15 kHz and up, pulse up to 50 ms, interval up to 3 s (or not yet known) |
| high-frequency search (like the BQS-15) | 15 kHz and up, but longer or slower |
| dipping sonar | 8.5-12 kHz, pulse up to 50 ms |
| active buoy | from 6 kHz, pulse of at least 80 ms, interval between 6 and 15 s |
| hull sonar | everything else |

The Rubin does not measure duration: to it everything from 15 kHz up is a weapon seeker, and everything else a hull
sonar.

**The warning** (from the USN patents in dossier 28 §3.3, **ESTIMATE**):
- **TORPEDO IN THE WATER:** a track of the weapon-seeker class with at least two intercepts;
- **TORPEDO ACQUIRING:** the same track shows all four signs at once:
  - a shrinking repetition interval, by more than 15% over the last intervals (up to 6) and with no increase; without
    duration this condition is skipped;
  - a rising level, at least 3 dB in 10 s;
  - a steady bearing, under 2° per minute, at less than twice its error;
  - a non-negative Doppler.

A seeker moving away gives TORPEDO IN THE WATER but never acquisition. **Example** (engine README): a Mk 48 at 45
knots against the WLR-9 gives TORPEDO IN THE WATER at 3.9 km and TORPEDO ACQUIRING at 1.2 km.

**In the mission** (`Missione::passo_intercettazione`), at every step, for every unit with a receiver of its class:
- **pulses:** it listens to the others', never its own, at the level toward it (the BQS-15 beam included);
- **the player:** when the warning goes up you get message 311 “Sonar: torpedo in the water!” or 475 “Sonar: TORPEDO
  IN ACQUISITION!”. It comes again only if the warning drops and rises again;
- **the AI:** an AI submarine that hears the warning go up evades as from a detected torpedo, from a point 3 km out
  on the track's bearing (from astern, if there is no track). With acquisition it is a close-torpedo stimulus. The
  sandbox's defense-off switch stops it. This is symmetry: the AI hears what you hear.

**At the station** (Volume 1, §3.8):
- **the warning plate:** with the warning on, a plate flashes at the top of every station, yellow for TORPEDO IN THE
  WATER and red and faster for TORPEDO ACQUIRING, with “CTRL+W”;
- **the sound:** three beeps at 900 Hz for TORPEDO IN THE WATER, alternating tones at 700 and 1100 Hz for two seconds
  for TORPEDO ACQUIRING. It sounds only when the warning goes up a level. It is a sound of the remake, not documented
  aboard the 688s (`InterfacciaMissione::suona_allarme`);
- **the page:** Ctrl+W opens or closes the intercept page, on the Sonar station, from any station; Esc also closes
  it. At the top
  are the warning lamps and the receiver's name. On the left, the bearing rose of the live tracks. On the right, the
  frequency-time waterfall from 1 to 100 kHz, with the bands labeled. At the bottom, the list of tracks: bearing,
  frequency, duration, interval, drift, level, CW/FM, Doppler, class and age. Whatever the receiver does not measure
  shows as “--”;
- **the page controls:** up and down arrow keys (or a click on the row) select the track; left and right arrow keys
  (or a click on the window buttons) change the waterfall window (2, 5, 10 or 30 minutes);
- **1989 mode:** phosphor waterfall with the station's persistence and green text.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| TS by aspect, sin³ φ and +4 dB lobe at ±7° | dossier 02 §1.4 (suggested form, p from 2 to 4) | medium (form); low (values) |
| Submarine TS, 10-15 bow-on and 25 beam-on | dossier 02 §1.4 [Urick] | medium |
| Anechoic −10 dB | dossier 02 §1.4 (10-20 dB) | low: the value is at the low end |
| Volume reverberation, Sv = −80 dB | dossier 02 §1.3 (−90 … −70) | medium |
| Surface, Chapman and Harris | dossier 02 §1.3 | high (form) |
| Ss ceiling −20 dB, Gaussian vertical lobe | — | **ESTIMATE**: they prevent excessive reverberation in strong wind and toward the surface |
| Bottom, Lambert −27 dB | dossier 02 §1.3 [Mackenzie 1961] | medium; does not change with bottom type |
| Doppler, 2.5 knots and 10 dB | dossier 02 §1.3 (CW Doppler separation) | **ESTIMATE** |
| Active DT, `10 log(d/2)` | dossier 02 §1.2 [Urick] | high (form); **ESTIMATE** d |
| SL and durations of the active sonars | dossier 02 §1.5 | low: the real levels are not published |
| Counter-detection, one way, 1.5-3 times the echo range | dossier 02 §5.3 | high (principle); medium (ratio) |
| BQS-15: 205 dB, 25 kHz, sector, 8 s, ranges | dossier 06 §1.1, §1.5 and §7.1 | **GAME ESTIMATE**: frequency and level classified |
| BQS-15: −30% at 15 kn, −60% beyond 20 | dossier 06 §1.1 | **GAME ESTIMATE** |
| BQS-15: sidelobes −25 dB | dossier 06 §1.5 (−20/−25) | **ESTIMATE** |
| Probabilities of AI pings by alert level | dossier 24 §8.1 | game **ESTIMATE** |

| Intercept receivers (bands, errors, threshold, resolution) | dossier 28 §1.3 (WLR-9) and §2 (Kazakov 2019) | **ESTIMATE**, no open figures |
| Torpedo warning: class, shrinking interval, level, steady bearing, Doppler | dossier 28 §3.3 (USN patents) | **ESTIMATE** |
| AI evasion from 3 km on the bearing | game choice | — |

## 4. Classic and Enhanced

In the Classic, active sonar is not a sensor but an **acoustic event** (`docs/originale/sensori_e_navigazione.md`
§4):
- the player's ping (command 2Dh) and the scripts' `PING` instruction put a 300-step, 33 s event into the event
  list;
- the only refusal is a broken targeting sonar (`docs/originale/numeri_eseguibile.md` §3.6): no limits on depth,
  speed or ping rate;
- **the pinger gives itself away:** for anyone evaluating it, E = 1000 is added in the detection formula, enough to
  cover 20 nm in every direction. The original meant 1000, 2000 or 5000 depending on the remaining duration, but it
  reads the wrong field and the value is almost always 1000;
- **the ping lights up the bow:** for the pinger, targets within ±72° of the bow get 2200 (±36°), 1400 (±52°) or
  800 (±72°) added. There is no echo, range or reverberation;
- the other units receive message 8 “active sonar”, at any range.

The BQS-15 does not exist in the Classic.

In the Enhanced with the acoustics the event remains (it always lasts 33 s and raises the pinger's noise by 10 dB),
but it no longer enters detection: echo and intercept come from the sonar equation. Message 8 is still sent by the
script function `m688.impulso_sonar`, unconditionally; pings from AI reactions and special sonars go only through
the intercept and message 312. Without the acoustic data the Enhanced falls back to the Classic detection.

## 5. How it shows in the game

- **Your own ping:** Sonar station, button 2 (Volume 1, §3.8; keys in Appendix A). The pinged contact becomes solid
  at once and goes on the chart with its position. In the forward compartments you hear the BQQ-5 ping
  (chapter C8).
- **Other units' pings:** message 312 “We're being pinged”, a bearing-only contact on the pinger. On the headphones
  distant pings sound like ticking (C8). Airborne ASW pings are in chapter E5 and in Volume
  1, §8.2.
- **The BQS-15:** Ctrl+M (Volume 1, §3.8; Appendix A). Messages 450 “BQS-15 transmitting: anyone listening can hear
  us”, 451 “BQS-15: mine ahead” at the first detection in a sweep, 452 “BQS-15 off”. On the chart, detected mines
  are a light red circle with a cross and the label “MINE MOORED” or “MINE BOTTOM” with the time of detection
  (`app/carta.cpp`; Volume 1, §5.1). Mines and minelaying are in chapter D4.
- **Intercept** (§2.10): the TORPEDO IN THE WATER or TORPEDO ACQUIRING plate at every station, Ctrl+W for the page;
  messages 311 and 475.
- **Log and debriefing** (chapter F1): `ping_attivo` for each of your own pings, `ping_subito` for each intercepted
  ping, `mina_scoperta` for each mine seen by the BQS-15. AI reactions write “holding down with active sonar” and
  “detected by ping, opening”.
- **Statistics and career:** “PINGS SENT” in the report (chapter F4); pings received count among exposures. Sweeps
  by the BQS-15, BQS-8, MG-70 and MG-24 count separately, by sensor: in the report “PINGS / SONAR SWEEPS”, in the
  sandbox the SONAR column (chapter F8). The
  third tier of the “Ghost” achievement requires zero own pings and zero transients (chapter F3).
- **Scripts:** `m688.ping_giocatore_entro(u, raggio_m [, ultimi_s])` tells whether the player has pinged near a
  unit; `m688.mine_scoperte()` how many mines the BQS-15 has seen.

## 6. Calibration and tests

- **BQQ-5 counter-detection** (dossier 02 §5.3): off the Faeroes in winter an Akula hears a 688's ping more than 1.5
  times farther out than the 688 hears the Akula's echo, and more than 10 times farther out than it hears the silent
  688.
- **BQS-15 against intercept receivers** (dossier 06 §1.5): in the beam between 7 and 12 km with both the WLR-9 and
  the Enisej; chapter C1 reports 9.4 km in the beam and 6.7 km outside. The test computes the off-beam case with
  sidelobes at −20 dB, while the mission uses −25 dB: in the game the off-beam range is somewhat shorter. Before a
  correction the pulse was overestimated by 32 dB.
- **BQS-15 in the mission:** two mines in the sector out of three (the CAPTOR behind stays outside), position within
  40 m and depth within 30 m of the true one; off the beam the pulse arrives 25 dB down, to a tenth of a dB.

Tests in `test/prove_acustica.cpp` (`acustica:`):
- “sonar equation, relative ranges, active and probability” (the beam-on echo exceeds the bow-on one by more than
  10 dB and falls off with range);
- “intercepting an active pulse (counter-detection)”;
- “the BQS-15 pulse at the intercept receivers (WLR-9, Enisej): ~10 km in the beam, ~6 outside”;
- “a mute source (the I10 wreck) is not heard on passive, but gives an echo on active”.

In `test/prove_acustica_missione.cpp` (`acustica:`):
- “at 30 km the silent Victor gives no track; its ping does, but only as a bearing”;
- “the scenario's special active sonar sees the echo farther out and pings on its own (sheet I09)”;
- “the special sonar's array is read and an unknown name is an error”.

In `test/prove_bqs15.cpp` (`BQS-15:`):
- “mines in the forward sector, the log event and who hears the pulses (S06)”;
- “range drops with speed and with the bottom; nothing without the Enhanced”;
- “outside the forward beam the pulse arrives on the sidelobes, 25 dB down”.

Other tests:
- `test/prove_acustica_asw.cpp` (`acustica asw:`): “the ping is heard 5-12 times farther out than the echo is
  detected (§8.3)” and “surface and bottom reverberation in active sensors”;
- `test/prove_scenario_missione.cpp` (`scenario:`): “photo, no-go zone, units to reach, initial damage and special
  sonar”;
- `test/prove_libreria_missioni.cpp` (`libreria`): “S05 ‘The Cable Guard’: the ping finds the intruder, who flees to
  the strait; losing the ship ends badly” and “S03 ‘Quarantine’: the Foxtrot, pinged relentlessly, is forced to
  surface (Enhanced); in the Classic after 2 and a half hours”;
- `test/prove_missioni.cpp` (`rapide v2:`): “player's ping near a unit, launch by a hostile unit”;
- `test/prove_registro.cpp` (`registro:`): “detections, counter-detection, exposure and mission objectives”;
- `test/prove_sonar_giocatore.cpp` (`sonar:`): “filter, active ping and ANALYZE”.

Intercept (§2.10):
- `test/prove_intercettazione.cpp` (`intercettazione:`): the catalog of receivers and emissions; a frigate's sonar
  at 20 km measured and classified, with no warning; an incoming seeker gives TORPEDO IN THE WATER from beyond 3 km
  and acquisition between 300 and 1600 m, an outgoing one does not; the Skat measures CW and FM, the Rubin does not
  and has false alarms; repeatable from the seed.
- `test/prove_intercettazione_missione.cpp`: the 688 intercepts the Victor's pings and the Victor the 688's; without
  the acoustics (the Classic) no intercept receivers.
- `test/prove_pagina_intercettazione.cpp`: the frigate on the waterfall in B1, the track row, the selection and the
  window; the seeker in acquisition lights the red lamp; the Rubin with its “--”, and with no receiver the page says
  so.

## 7. Known limits and planned work

- The echo does not fluctuate: with SE ≥ 0 there is always a contact, with SE < 0 never. Dossier 02 §1.6 suggests a
  10-60 s fluctuation for active sonar too. The same goes for the intercept.
- The active beam is the whole horizon outside the baffles: you cannot train it on a sector and there is no range
  scale. There is no round-trip time: the echo arrives in the same step.
- The ping contact (§2.8) has bearing only. The intercept page (§2.10) gives the emitter class, but it does not pass
  to the contact or the chart. Dossier 02 §5.3 asks for it in the contact.
- In the echo, Doppler is a step at 2.5 knots, and the waveform (CW or FM) exists only as the `risoluzione_s` of
  special sonars and buoys. The intercept, on the other hand, measures Doppler and, with the Skat, CW or FM.
- Airborne ASW active buoys and dipping sonars do not yet go through the intercept receiver: the catalog has their
  emissions, but the mission does not emit them. They are heard only as pings (§2.8, chapter E5).
- The receiver links and classifies, but the AI uses only the torpedo warning: it does not avoid the sonars it
  intercepts.
- Bottom reverberation does not change with bottom type (−27 dB even on mud, which the dossier puts at −35/−40 dB).
  There is no deep scattering layer, nor its migration between day and night.
- The same threshold applies against noise and against reverberation; dossier 02 §1.3 gives 10-15 dB against clutter.
- The BQS-15 uses fixed ranges, not the sonar equation: it does not feel the sea state, the bottom or the mine type.
  Its sweeps are not acoustic events: they do not raise the 688's noise and do not count as pings in the log, the
  statistics or the “Ghost” achievement.
- The AI's BQS-15 serves only the boat that lights it off: each AI submarine keeps its own detected mines and its pilot
  steers around them (§2.9), but does not pass them to other units.
- The fathometer and the BQS-15 returns from the bottom and the walls are there, in the player's bottom display
  (chapter C12 §2.11); the fathometer ping can be intercepted (emission `fathometer`). The upward-looking sounder and
  ice keels have been in since October 29, 2026 (chapter E11): the sounder's pings go to the intercept receivers like
  the fathometer's.
- **Ice keels in AI pings** (October 31, 2026, sensor symmetry, item 6): the active ping of an AI ship or submarine
  also picks up false echoes from ice keels (`echi_chiglie_ping`), like the player's.

## 8. References

- Code: `nucleo/acustica.hpp`, `nucleo/src/acustica.cpp` (`valuta`, `forza_bersaglio`, `forza_superficie_db`,
  `soglia`, `larghezza_fascio_deg`; constants `SV_VOLUME_DB`, `SB_FONDO_DB`, `SS_MASSIMA_DB`,
  `DOPPLER_RIVERBERAZIONE_KN`, `DOPPLER_GUADAGNO_DB`, `QUOTA_MIN_RIVERBERAZIONE_M`, `LOBO_VERTICALE_MAX_DB`);
  `missioni/src/missione.cpp` (`impulso_sonar_enhanced`, `intercetta_impulso`, `sensori_acustici`,
  `sorgente_acustica`, `evento_acustico`); `missioni/src/missione_bqs15.cpp`; `missioni/src/missione_reazioni.cpp`
  (`PING_OGNI_S`, `PING_ALLERTA`); `missioni/src/scenario_missione.cpp` (`PING`, `sonar_speciale`);
  `app/interfaccia.cpp` (ping button, `bqs15`, `intercettazione`, the warning plate); `app/carta.cpp`
  (detected mines).
- Intercept: `nucleo/intercettazione.hpp`, `nucleo/src/intercettazione.cpp`,
  `missioni/src/missione_intercettazione.cpp` (`emetti_impulso`, `passo_intercettazione`), `app/pagina_intercettazione`.
- Data: `data/motore/acustica.toml` `[sensori.*]`, `[firme.*]`, `[suite]` (from `tools/pipeline/acustica.py`);
  `[intercettatori.*]`, `[emissioni.*]`; `data/motore/tasti_predefiniti.toml` (`bqs15`); `data/motore/testi/messaggi_bordo.tsv`
  (8, 311, 312, 450-452, 475).
- Research: dossier 02 §1.2-1.6 and §5.3; dossier 06 §1.1, §1.5 and §7.1; dossier 24 §5.1 and §8.1; dossier 28 §1-§3.
- Design: `docs/22_sonar_blocco2.md` §2.
- Design: `docs/09_schema_missioni.md` §4 (`sonar_speciale`); `docs/08_fondali_e_navigazione.md`;
  `docs/17_libreria_missioni.md` (S06, I09); `docs/00_ROADMAP.md` item 26.
- Original: `docs/originale/sensori_e_navigazione.md` §4; `docs/originale/numeri_eseguibile.md` §3.6.
- Volume 1: `1_uso/03_sonar.md` §3.8; `1_uso/05_carta_e_tma.md` §5.1; `1_uso/08_nemico.md` §8.2 and §8.4.
