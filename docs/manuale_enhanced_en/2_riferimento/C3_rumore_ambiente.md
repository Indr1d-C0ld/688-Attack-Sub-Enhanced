# C3. Ambient noise

*Author: disassembler session. Review of 27/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

The sea is never silent. Wind on the waves, distant ships, rain, shrimp, ice and whales make a background against
which every signal must stand out: the `NL` term of the sonar equation (chapter C1). With a calm sea and far from the
shipping lanes you hear far; with strong wind, under a downpour or in a strait full of merchantmen the ranges shrink.
On top of that there is the noise of the listening boat, which grows with speed, and the natural and civilian sources
of the **soundscape**: they do not just mask the target, they create false contacts that must be recognized.

## 2. The model

The code is in `nucleo/acustica.hpp` and `nucleo/src/acustica.cpp` (`rumore_ambiente`, `componenti_rumore_ambiente`,
`rumore_proprio`, `rumore_mare_proprio_db`) and in `nucleo/src/paesaggio_sonoro.cpp`. All levels are spectral, in dB
re 1 µPa²/Hz.

### 2.1 The Wenz curves

The background is the power sum of four parts (Coates forms, after Stojanovic: `turbolenza` turbulence, `traffico`
shipping, `vento` wind, `termico` thermal), with `f` in kHz:

```
turbolenza = 17 − 30 log f
traffico   = 40 + 20 (s − 0.5) + 26 log f − 60 log(f + 0.03)
vento      = 50 + 7.5 sqrt(w) + 20 log f − 40 log(f + 0.4)
termico    = −15 + 20 log f
```

- `s`: the theater's shipping, between 0 and 1 (`traffico` in `teatri/<teatro>.suono.toml`): 0.3 in the Barents,
  0.4 off the Faeroes and the Kurils, 0.7 in the Celtic Sea, 0.8 in the Baltic and at Otranto, 1 at Gibraltar.
- `w`: the wind in m/s, capped at 15 m/s (beyond that the noise saturates), and reduced by ice cover:
  `w · (1 − ghiaccio)` (`ghiaccio`, ice).
- Shipping dominates below 200 Hz, wind between 500 Hz and 20 kHz, thermal noise above 100 kHz.

![The Wenz curves of the model](../figure/acustica/c3_wenz.svg)

### 2.2 Rain, shrimp, ice

They are added to the curves:
- **rain** (`pioggia_mm_h`): `50 + 10 log(mm/h)` between 5 and 25 kHz, −10 dB per decade below 5 kHz and above 25 kHz;
  with drizzle (below 2 mm/h) a +5 dB peak at 15 kHz (the resonating droplets);
- **snapping shrimp** (`gamberi`, shallow warm water): 68 dB between 2 and 20 kHz, −20 dB per decade outside;
- **ice** (`ghiaccio`, the cover between 0 and 1): `vento(0) − 5 + 60 g (1 − g)`. Compact pack ice is quiet (5 dB
  below a calm sea); the ice edge, at half cover, makes up to 15 dB more.

Examples from the engine, at 100 Hz / 1 kHz / 10 kHz (`tools/manuale/esempi_acustica.cpp`):

| Condition | 100 Hz | 1 kHz | 10 kHz |
|---|---|---|---|
| calm, shipping 0.5 | 67.2 | 45.4 | 29.4 |
| wind 5 m/s | 67.8 | 61.0 | 46.1 |
| wind 10 m/s | 69.6 | 67.9 | 53.0 |
| wind 15 m/s | 72.6 | 73.2 | 58.4 |
| shipping 1 (Gibraltar), wind 5 | 77.2 | 61.2 | 46.1 |
| rain 10 mm/h, wind 5 | 67.8 | 61.6 | 60.2 |
| shrimp, wind 5 | 67.8 | 64.5 | 68.0 |
| ice edge (50%), wind 5 | 67.5 | 58.2 | 43.4 |
| pack ice (100%), wind 5 | 67.2 | 46.3 | 30.5 |

With ice the wind no longer moves the water: the edge is noisy compared with the pack, but less so than open sea with
the same wind.


**Under the ice pack**, ice noise is joined by pressure ridges working against each other (a level of their own around
100 Hz) and by thermal cracking in cold air (up to 18 dB around 2 kHz), from the actual ice field: chapter E11 §2.3.
### 2.3 The noise of the listening boat

Self-noise (formula in chapter C1, 2.1) is the larger of the two:
- **machinery**: constant, a property of the sensor (`nl_macchina_db`: TB-16 35 dB, far from the hull; BQQ-5 sphere
  45 dB);
- **flow**: `NL_flusso + 60 log(V / V₀)`, which grows quickly with speed.

At 300 Hz:

| Speed | TB-16 | BQQ-5 sphere |
|---|---|---|
| 3-5 kn | 45.5 | 55.5 |
| 8 kn | 45.5 | 60.5 |
| 12 kn | 55.5 | 71.0 |
| 16 kn | 63.0 | 78.5 |

Above the sensor's maximum speed 30 dB are added: the sensor is deaf. Bottomed, the boat has no flow noise.

**Sea state on the sensors** (`rumore_mare_proprio_db`): from sea state 5, pitching, bubbles over the dome and the
array moving with the swell raise self-noise near the surface:
- hull sonars: up to +10 dB at zero depth, nothing below 100 m;
- towed arrays: up to +6 dB, nothing below 150 m;
- at sea state 5 it is worth 60%, from sea state 6 the full amount.
It applies to everyone the same way: the platforms make the difference. Sonobuoys and dipping sonars have no hull
moving with the swell: their sensor has `mare_proprio_db = 0` in `acustica.toml`, and the sea affects them only
through ambient noise (§2.1).

### 2.4 The soundscape

The sources in the library (`[sorgenti.*]` in `acustica.toml`, 32 entries) are not a background: they are real
contacts, with position, bearing and signature. Each entry states:
- where and when it occurs: the theaters, the months, the hours (day, twilight, night), the density in instances per
  1,000 nm²;
- depth and speed, and the extent (a chorus or a pod occupies a wide sector);
- the level (rms, at 1 m) and the **components**: tones, harmonic families, bands, sweeps (the downsweep calls),
  pulses;
- the **rhythm**: continuous, periodic, Poisson, in trains (series of minutes and pauses, doublets and triplets);
- the clues for recognizing it and what it can be confused with.

`popola_sorgenti(catalogo, teatro, mese, ora, centro, raggio, seme)` creates the instances: for each entry a Poisson
number from the density and the area, and for each instance a position in the disc, depth, course and speed from the
seed. The instances move along their course, which changes every 10 minutes (`muovi_sorgente`).

In the mission (`missione.cpp`, constants `RAGGIO_PAESAGGIO_M`, `SPOSTAMENTO_PAESAGGIO_M`, `ASCOLTO_PAESAGGIO_S`):
- the disc is 100 km around the player, with the mission's month (that of the date, or the theater's default);
- it is repopulated when the player moves more than 50 km, keeping the instances still inside;
- the instances are listened to every 2 s with propagation level A and give contacts with ids from 100000, without
  position, which go at most to “classified” (alert 346 for biologics).

<!-- generato: sorgenti_ambiente -->
| Source | Category | Level (dB, rms) | Theaters | Months | Density (per 1,000 nm²) | Reference | Confidence |
|---|---|---|---|---|---|---|---|
| Atlantic herring (Clupea harengus): school | biological, fish | 140 | Faroe Islands and the GIUK gap, Barents Sea | all year | 0.50 | 09 §5.3: Wilson 2004; level ESTIMATE | medium |
| Blue whale (Balaenoptera musculus) | biological, baleen whale | 189 | Faroe Islands and the GIUK gap | 9, 10, 11, 12, 1, 2 | 0.05 | 09 §5.3: DOSITS | high |
| Fin whale (Balaenoptera physalus) | biological, baleen whale | 185 | Faroe Islands and the GIUK gap, Celtic Sea, Strait of Gibraltar, Strait of Otranto | 10, 11, 12, 1, 2, 3 | 0.50 | 09 §5.3: DOSITS, Watkins 1987, Miksis-Olds 2019 | high |
| Minke whale (Balaenoptera acutorostrata) | biological, baleen whale | 165 | Faroe Islands and the GIUK gap, Celtic Sea, Strait of Gibraltar, Barents Sea | 9, 10, 11, 12, 1, 2, 3, 4, 5 | 0.30 | 09 §5.3: Minke 2014; level ESTIMATE | low |
| North Pacific minke whale (Balaenoptera acutorostrata) | biological, baleen whale | 150 | Kurils and Sea of Okhotsk | 10, 11, 12, 1, 2, 3 | 0.20 | M, 29_note: band and duration measured on the SWFSC recording (Rankin and Barlow 2005); cadence and level ESTIMATE | low |
| Dolphin pod (common dolphin, pilot whales) | biological, toothed whale | 160 | Celtic Sea, Strait of Gibraltar, Faroe Islands and the GIUK gap, Strait of Otranto | all year | 1.00 | 09 §5.3: ADA037620; whistle level ESTIMATE | medium |
| Sperm whale (Physeter macrocephalus) | biological, toothed whale | 230 | Faroe Islands and the GIUK gap, Strait of Gibraltar, Strait of Otranto, Kurils and Sea of Okhotsk | all year | 0.10 | 09 §5.3: DOSITS; 02 §4.5 | high |
| Fish chorus (sciaenids) | biological, fish | 110 | Strait of Otranto, Strait of Gibraltar | 5, 6, 7, 8, 9 | 1.00 | 09 §5.3: Hild09, Chorus | high |
| Haddock (Melanogrammus aeglefinus): chorus | biological, fish | 115 | Barents Sea, Faroe Islands and the GIUK gap, Celtic Sea | 2, 3, 4, 5 | 0.50 | 09 §5.3: Haddock; level ESTIMATE | medium |
| Bearded seal (Erignathus barbatus) | biological, pinniped | 170 | Barents Sea, Kurils and Sea of Okhotsk | 3, 4, 5, 6 | 0.30 | 09 §5.3: Frouin 2016; level ESTIMATE | medium |
| Snapping shrimp (Alpheidae): colony | biological, crustacean | 160 | Strait of Otranto, Strait of Gibraltar | all year | 0.50 | 09 §5.3: Hild09 (183-189 dB pp per snap); colony ESTIMATE | medium |
| Humpback whale (Megaptera novaeangliae) | biological, baleen whale | 137 | Faroe Islands and the GIUK gap, Barents Sea | 5, 6, 7, 8, 9 | 0.30 | 09 §5.3: DOSITS, Fournet 2018 | medium |
| Atlantic cod (Gadus morhua), spawning | biological, fish | 123 | Barents Sea, Faroe Islands and the GIUK gap | 2, 3, 4 | 1.00 | 09 §5.3: Cod 2011 | high |
| Killer whale (Orcinus orca) | biological, toothed whale | 155 | Faroe Islands and the GIUK gap, Kurils and Sea of Okhotsk, Barents Sea | all year | 0.10 | 09 §5.3: Holt 2011 (135-176 dB) | medium |
| Walrus (Odobenus rosmarus) | biological, pinniped | 170 | Barents Sea | 1, 2, 3, 4 | 0.10 | M, 29_note: band and cadence measured on the AFSC recording; level and season ESTIMATE | low |
| Multibeam echo sounder of a research ship | civilian, echo sounder | 230 | all | all year | 0.05 | 09 §5.2: Hild09 (245 dB, beam toward the bottom) | high |
| Outboard motorboat | civilian, recreational | 165 | Strait of Otranto, Strait of Gibraltar, Baltic Sea | 5, 6, 7, 8, 9 | 0.50 | 09 §5.2: Hild09 | high |
| Trawler at work | civilian, fishing | 160 | Celtic Sea, Strait of Otranto, Kurils and Sea of Okhotsk, Faroe Islands and the GIUK gap, Barents Sea | all year | 1.00 | 09 §5.2: Hild09, RN-aural; levels ESTIMATE | low |
| Small fishing boat under way | civilian, fishing | 150 | all | all year | 1.50 | 09 §5.2: Hild09, Suisan95 | medium |
| Sub-bottom profiler | civilian, echo sounder | 220 | all | all year | 0.05 | 09 §5.2: Hild09 (230 dB) | high |
| Trawl dragged along the bottom | civilian, fishing | 152 | all | all year | 0.00 | 09 §5.2: Hild09, RN-aural (bottom gear); levels and rhythm ESTIMATE | low |
| Iceberg calving | geophysical, ice | 220 | Barents Sea | 5, 6, 7, 8, 9 | 0.20 | 09 §5.4: PMEL-ice, Podolskiy22 | high |
| Ice cracking | geophysical, ice | 150 | Barents Sea, Kurils and Sea of Okhotsk, Baltic Sea | 12, 1, 2, 3, 4 | 1.00 | 09 §5.4; 02 §4.6 | medium |
| Melting glacial ice | geophysical, ice | 140 | Barents Sea | 5, 6, 7, 8, 9 | 0.30 | 09 §5.4: IGF; level ESTIMATE | medium |
| Iceberg grounding | geophysical, ice | 175 | Barents Sea | 5, 6, 7, 8, 9 | 0.10 | 09 §5.4: PMEL-ice; level ESTIMATE | high |
| Earthquake T-phase | geophysical, seismic | 185 | Faroe Islands and the GIUK gap, Kurils and Sea of Okhotsk, Strait of Otranto, Strait of Gibraltar | all year | 0.20 | 09 §5.4: Fox, Volc99; level at game range ESTIMATE | low |
| Volcanic T-phase | geophysical, volcano | 180 | Kurils and Sea of Okhotsk, Strait of Otranto | all year | 0.10 | 09 §5.4: Volc99, Monowai16 | low |
| Iceberg harmonic tremor | geophysical, ice | 180 | Barents Sea | 4, 5, 6, 7, 8, 9, 10 | 0.20 | 09 §5.4: PMEL-ice; level ESTIMATE | high |
| Active submarine volcano | geophysical, volcano | 170 | Kurils and Sea of Okhotsk | all year | 0.05 | 09 §5.4: Barcena | medium |
| Pile driving (harbor works or platform) | industrial, construction | 220 | Baltic Sea, Celtic Sea, Strait of Otranto | all year | 0.05 | 09 §5.6: Hild09 (205.9 + 10.2 log kJ) | high |
| Exercise explosion | industrial, explosive | 280 | all | all year | 0.02 | 09 §5.1: SL = 269 + 7.53 log lb (Hild09) | high |
| Seismic survey ship with air guns | industrial, seismic | 250 | Faroe Islands and the GIUK gap, Celtic Sea | 4, 5, 6, 7, 8, 9, 10 | 0.05 | 09 §5.6: Hild09 (260 dB equivalent; ESTIMATE 250 rms) | high |
| Fixed drilling platform | industrial, oil | 184 | Faroe Islands and the GIUK gap, Celtic Sea | all year | 0.02 | 09 §5.2: Hild09 | high |
| Surf and breakers on coasts and shoals | weather, coast | 165 | all | all year | 0.20 | 09 §5.5; level ESTIMATE | low |
<!-- fine: sorgenti_ambiente -->

### 2.5 Lightning

A flash that strikes the sea gives from 1 to a few strokes (`transitori_lampo` in `nucleo/audio_meteo.hpp`):
`fulmine_mare` transients of 195 dB, pulses between 40 Hz and 5 kHz. The first stroke arrives at the instant of the
flash; the following ones at lognormal intervals with a median of 57 ms (20-180 ms at 90%), 6 ± 3 dB below the first.
They are too short for a track, but the headphones play them and the sonar sees them as transients (chapter C4).

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Wenz curves in the Coates forms | dossier 02 §4.1 [Wenz 1962] [Coates] [Stojanovic] | high |
| Shipping per theater | dossier 02 §4.3 | **ESTIMATE** (shipping lanes 0.8-1, open ocean 0.3-0.5) |
| Wind saturated at 15 m/s | dossier 02 §4.2 | medium |
| Rain | dossier 02 §4.4 | **ESTIMATE** on the shape |
| Snapping shrimp, +20-30 dB in 2-20 kHz | dossier 02 §4.5 | medium |
| Ice: pack −5 dB, edge +10-20 dB | dossier 02 §4.6 | **ESTIMATE** |
| Machinery and flow self-noise | dossier 02 §2.5 | **ESTIMATE** |
| Sea state on the sensors | dossier 24 §7.4, 21 §6.1, 02 §8 | **ESTIMATE** |
| Source library | dossier 09 §5 and §6.2 (source per entry: DOSITS, Watkins, Miksis-Olds…) | per entry, in the table |
| Lightning | dossier 21, note “e_audio_meteo” §5.1 | **ESTIMATE** on spread and amplitude |

## 4. Classic and Enhanced

In the Classic there is no ambient noise: range depends on the target's noise and on the observer's speed (the
`40 − velocità propria` (own speed) term of the formula, `docs/originale/sensori_e_navigazione.md` §3.3). Weather,
shipping and biologics do not count. This whole chapter is Enhanced only.

## 5. How it shows in the game

- **Waterfalls and LOFAR** (Volume 1, §3.3 and §3.4): the background is the base color of the waterfalls; it rises
  with the wind.
- **Headphones** (Volume 1, §3.7): wind and rain are heard with their recorded textures; biologics with the samples
  (chapter C8).
- **Biological contacts**: they appear as contacts without position, alert 346 when the sonar operator recognizes them.
  A recruit sonar operator can call a biologic a “possible submarine” (chapter C5).
- **Weather** (chapter E7): the wind and rain at the listener's position.

## 6. Calibration and tests

- Coates with shipping 0.5: 61 dB at 1 kHz with 5 m/s of wind, 67 dB at 100 Hz in calm (dossier 02 §4.1).
- Tests in `test/prove_acustica.cpp`:
  - “basic formulas (sound speed, absorption, ambient noise, sea state)”: Coates, rain, shrimp, ice edge;
  - “heavy seas on sensors near the surface, the same for everyone (24 §7.4)”.
- `test/prove_paesaggio_sonoro.cpp`: the population by theater, month and hour, the motion, the rhythms and the levels
  of the entries.
- `test/prove_audio_meteo.cpp`: the lightning strokes.

## 7. Known limits and planned work

- Ambient noise is the same in all directions: shipping noise does not come from the shipping lanes, nor ice-edge noise
  from the edge.
- Shipping is one number per theater; it does not change with the hour or with the war.
- Shrimp switch on with `gamberi_attivi(fondale, temperatura)`: bottom shallower than 60 m and surface water at 18 °C
  or warmer (ESTIMATE), at the listener's position. In the game's theaters this means the coasts at Otranto from May
  to October and at Gibraltar from June to November.
- The soundscape exists only in the disc around the player. AI listeners inside the disc (ships and submarines) hear
  the instances within 30 km every 10 s, only for their sonar operator: so the AI too has its false contacts, but not
  far from the player.

## 8. References

- Code: `nucleo/acustica.hpp`, `nucleo/src/acustica.cpp`, `nucleo/src/paesaggio_sonoro.cpp`,
  `nucleo/audio_meteo.hpp`; `missioni/src/missione.cpp` (soundscape).
- Data: `data/motore/acustica.toml` `[sorgenti.*]` (from `tools/pipeline/sorgenti_libreria.py`),
  `data/motore/teatri/<teatro>.suono.toml` (`traffico`).
- Examples: `tools/manuale/esempi_acustica.cpp`.
- Research: dossier 02 §2.5 and §4; dossier 09 §5 and §6.2; dossier 21; dossier 24 §7.4.
