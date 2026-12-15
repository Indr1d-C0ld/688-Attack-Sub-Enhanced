# C4. Acoustic signatures

*Author: disassembler session. Review of 28/10/2026 (civilian ships, shaft-locked lines). Status: reviewed (editor: kit).*

## 1. What it is for

Every boat and every ship makes a noise of its own: the **signature**. The level says from how far away it can be
heard (the `SL` term of the sonar equation, chapter C1); the shape says who it is. Broadband noise grows with speed
and jumps when the propeller cavitates. On top of the continuum are the **lines**: the ship's electrical grid, the
pumps, the turbines, the reduction gears, the propeller blades. The LOFAR sees them and the sonar operator compares
them with the library; the DEMON reads the shaft rate and the number of blades. Then there are the **transients**: a
hatch, a torpedo launch, an explosion, a hull imploding. With variations on, two boats of the same class are never
identical.

## 2. The model

The signatures are in `data/motore/acustica.toml` `[firme.<classe>]` (from `tools/pipeline/acustica.py`), the
transients in `[transitori.*]`. The code is in `nucleo/src/acustica.cpp` (`livello_banda_larga`, `livello_sorgente`,
`frequenza_pala_hz`, `livello_pala_db`, `aspetto_db`, `sorgente_acustica`) and in `nucleo/src/analisi_acustica.cpp`
(`righe_emesse`, `demon`).

### 2.1 Broadband

The 5-200 Hz broadband level, in dB re 1 µPa at 1 m, comes from a table by speed (`punti`, knots-dB pairs),
interpolated in log of speed; below the first point it stays constant.

```
SL_bl(v) = interpolation in log v of the points
         + 40 log(max(v, v_cav) / v_cav)      if cavitating (not ships)
         + snorkel_db                         snorkeling (Foxtrot and Kilo: +22.5)
         − 10                                 bottomed
         + variations (2.6) + transient
```

The **spectrum** per Hz:

```
SL(f) = SL_bl − 20 − 20 log(max(f, 200) / 1000)   [+ 10 above 100 Hz if cavitating]
```

that is, 20 dB below the broadband level at 1 kHz, flat below 200 Hz, −20 dB per decade above. With cavitation the
spectrum above 100 Hz rises by 10 dB: as a step if the cavitation comes from the dynamics (chapter B1), over 2 knots
if it comes from the signature.

Civilian ships (`nazionalita = "civile"`: the four signatures and the generated traffic) have a spectrum 17 dB lower
(`SPETTRO_CIVILI_SOTTO_DB`). Their `punti` are the measured band (McKenna 2012, Veirs 2016), and integrating the
spectrum over 5-200 Hz would give 17 dB more. Not so for warships and submarines: their ranges are calibrated on this
spectrum.

### 2.2 Cavitation

![The signature of a Victor III on the BQQ-5 sphere](../figure/acustica/c4_firma_victor3.png)

*The signature of a Victor III passing abeam of the BQQ-5 sphere, as in the Museum (`grafica/cascata_firma`). On the
left the BTR, bearing over time; on the right the LOFAR, from 10 to 410 Hz. At the bottom, the older half, the boat is
going slow: the machinery lines show. Then it accelerates to 18 knots: the cavitation continuum covers the lines and
lights up the trace.*

The propeller cavitates above a speed that grows with depth:

```
v_cav(z) = v_cav,0 · sqrt((10.33 + z) / 10.33)
```

`v_cav,0` is the signature's inception speed at the surface (`v_cavitazione_kn`, the same table as the dynamics). A
688 that cavitates at 5 knots on the surface cavitates at 150 m only above about 20 knots. A damaged propeller
cavitates earlier, at up to 40% less speed, and louder (+8-15 dB at inception). Ships have no cavitation term: their
noise is already in the table points.

### 2.3 Lines

Each signature has the **tonal** (normally the strongest line, `tonale_hz`, `tonale_db`; in civilian ships with
slow-speed diesels the strongest are the diesel lines, at +12, +10, +8 over the tonal) and a list of **lines** relative to
it: `[Hz, dB relativi, tipo, da nodi, a nodi]` (Hz, relative dB, type, from knots, to knots).
- **grid**: the harmonics of the ship's electrical grid, Western 60 Hz (120, 180, 300) and Soviet 50 Hz (250). The
  fifth harmonic is the tonal: 300 Hz for Western boats, 250 for Soviet ones (game choice);
- **pump**: the primary coolant pumps, slow up to a given speed and fast above it (the 688 at 42.3 Hz up to 15 knots,
  84.6 above);
- **turbine**, **reduction gear**, **auxiliary**, **diesel** (snorkeling only), and for the library sources
  **biological**, **geophysical**, **industrial**.

**Civilian ship tonals** follow the spectrum: merchant 138 dB, cargo ship 140, tanker 143, fishing boat 135, and in
the generated traffic the tonal is 35 dB below the band (it was 18). With the 250-300 Hz line higher, the LOFAR would
have held contact at 100 km even with the lowered spectrum. The diesel lines, at 7-28 Hz, help the analyzer tell the
classes apart, and they sit in the sea noise: they do not lengthen range.

**Shaft-locked lines** (sonar block 2, decided by the user on October 28, 2026; `docs/22` §3, dossier 28): nuclear
submarines also have three weak turbine and reduction-gear lines, −12 to −21 dB relative to the tonal, which are
multiples of the shaft frequency (`RigaFirma::multiplo_asse`, the sixth field of the line). They rise and fall with
shaft rpm: in the table the frequency is the one at 10 knots. On the LOFAR you see them move together with the shaft
line, on your own boat and on others (chapter C5 §2.9).

The **blade** lines come from shaft rpm (`asse`: shaft; `pala`: blade; `giri_per_nodo`: rpm per knot; `pale`: number
of blades):

```
f_asse = giri_per_nodo · v / 60        f_pala = pale · f_asse
L_pala = SL(100 Hz) at 10 kn + 15 + 60 log(v / 10)   [+10 if cavitating] [−10 bottomed]
```

The shaft line (−6 dB), the blade line and twice the blade rate (−6 dB) are emitted. Below 0.5 knots there are none.

<!-- generato: righe_firme -->
| Signature | Lines: Hz (dB relative to the tonal, origin, speed) |
|---|---|
| Los Angeles (SSN-688, Flight I) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 42.3 (-3, pump, up to 15 kn); 84.6 (-2, pump, from 15 kn); 97.5 (-4, turbine); 168.0 (-8, reduction gear); 23.0 at 10 kn (-18, turbine, 23 times shaft rate); 78.0 at 10 kn (-15, reduction gear, 78 times shaft rate); 375.0 at 10 kn (-20, reduction gear, 375 times shaft rate) |
| Sturgeon (SSN-637) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 38.1 (-3, pump, up to 12 kn); 76.2 (-2, pump, from 12 kn); 112.0 (-4, turbine); 150.0 (-7, reduction gear); 24.5 at 10 kn (-17, turbine, 21 times shaft rate); 84.0 at 10 kn (-14, reduction gear, 72 times shaft rate); 385.0 at 10 kn (-20, reduction gear, 330 times shaft rate) |
| Trafalgar (Royal Navy) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 47.0 (-3, pump, up to 14 kn); 94.0 (-2, pump, from 14 kn); 104.0 (-4, turbine); 140.0 (-8, reduction gear); 27.1 at 10 kn (-19, turbine, 25 times shaft rate); 87.8 at 10 kn (-16, reduction gear, 81 times shaft rate); 433.3 at 10 kn (-21, reduction gear, 400 times shaft rate) |
| Victor III (Project 671RTM) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 36.0 (-2, pump); 88.0 (-4, turbine); 132.0 (-6, reduction gear); 185.0 (-9, auxiliary); 25.3 at 10 kn (-15, turbine, 19 times shaft rate); 88.0 at 10 kn (-13, reduction gear, 66 times shaft rate); 386.7 at 10 kn (-19, reduction gear, 290 times shaft rate) |
| Alfa (Project 705) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 400.0 (-3, auxiliary); 29.0 (0, pump); 120.0 (-4, turbine); 210.0 (-7, reduction gear); 20.2 at 10 kn (-14, turbine, 27 times shaft rate); 66.0 at 10 kn (-12, reduction gear, 88 times shaft rate); 315.0 at 10 kn (-18, reduction gear, 420 times shaft rate) |
| Akula I (Project 971) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 44.0 (-3, pump, up to 12 kn); 88.5 (-2, pump, from 12 kn); 93.0 (-4, turbine); 155.0 (-8, reduction gear); 22.0 at 10 kn (-17, turbine, 22 times shaft rate); 74.0 at 10 kn (-15, reduction gear, 74 times shaft rate); 350.0 at 10 kn (-20, reduction gear, 350 times shaft rate) |
| Oscar II (Project 949A) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 33.0 (-3, pump, up to 14 kn); 66.0 (-2, pump, from 14 kn); 79.0 (-4, turbine); 142.0 (-8, reduction gear); 16.7 at 10 kn (-16, turbine, 20 times shaft rate); 58.3 at 10 kn (-14, reduction gear, 70 times shaft rate); 258.3 at 10 kn (-19, reduction gear, 310 times shaft rate) |
| Charlie II (Project 670M) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 31.0 (-1, pump); 72.0 (-3, turbine); 118.0 (-6, reduction gear); 196.0 (-9, auxiliary); 24.0 at 10 kn (-14, turbine, 18 times shaft rate); 85.3 at 10 kn (-12, reduction gear, 64 times shaft rate); 373.3 at 10 kn (-18, reduction gear, 280 times shaft rate) |
| Typhoon (Project 941) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 27.0 (-3, pump, up to 12 kn); 54.0 (-2, pump, from 12 kn); 69.0 (-4, turbine); 126.0 (-7, reduction gear); 11.3 at 10 kn (-17, turbine, 17 times shaft rate); 40.0 at 10 kn (-15, reduction gear, 60 times shaft rate); 180.0 at 10 kn (-20, reduction gear, 270 times shaft rate) |
| Foxtrot (Project 641) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 68.0 (-4, auxiliary); 11.0 (0, diesel); 22.0 (-3, diesel); 33.0 (-6, diesel) |
| Kilo (Project 877) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 75.0 (-4, auxiliary); 12.5 (0, diesel); 25.0 (-3, diesel); 37.5 (-6, diesel) |
| Victor I (Project 671) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 34.0 (0, pump); 68.0 (-2, pump); 83.0 (-3, turbine); 124.0 (-5, reduction gear); 176.0 (-8, auxiliary); 25.5 at 10 kn (-13, turbine, 18 times shaft rate); 87.8 at 10 kn (-11, reduction gear, 62 times shaft rate); 382.5 at 10 kn (-17, reduction gear, 270 times shaft rate) |
| Delta III (Project 667BDR) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 29.0 (-2, pump, up to 12 kn); 58.0 (-1, pump, from 12 kn); 74.0 (-3, turbine); 137.0 (-6, reduction gear); 205.0 (-9, auxiliary); 18.4 at 10 kn (-15, turbine, 17 times shaft rate); 65.0 at 10 kn (-13, reduction gear, 60 times shaft rate); 287.1 at 10 kn (-19, reduction gear, 265 times shaft rate) |
| Sierra I (Project 945) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 41.0 (-3, pump, up to 12 kn); 82.0 (-2, pump, from 12 kn); 97.0 (-4, turbine); 161.0 (-8, reduction gear); 21.0 at 10 kn (-17, turbine, 21 times shaft rate); 72.0 at 10 kn (-15, reduction gear, 72 times shaft rate); 340.0 at 10 kn (-20, reduction gear, 340 times shaft rate) |
| Ohio (SSBN-726) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 31.0 (-6, pump, from 10 kn); 62.0 (-5, pump, from 18 kn); 88.0 (-6, turbine); 132.0 (-10, reduction gear); 18.0 at 10 kn (-20, turbine, 24 times shaft rate); 60.0 at 10 kn (-17, reduction gear, 80 times shaft rate); 285.0 at 10 kn (-22, reduction gear, 380 times shaft rate) |
| Type 206 (U 13-30) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 70.0 (-4, auxiliary); 16.5 (0, diesel); 33.0 (-3, diesel); 49.5 (-6, diesel) |
| Nacken (A14) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 65.0 (-4, auxiliary); 25.0 (0, diesel); 12.5 (-3, diesel); 75.0 (-6, diesel) |
| Oliver Hazard Perry (FFG-7) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 115.0 (-2, turbine); 230.0 (-6, reduction gear) |
| Kidd (DDG-993) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 118.0 (-2, turbine); 236.0 (-6, reduction gear) |
| Spruance (DD-963) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 118.0 (-2, turbine); 177.0 (-6, reduction gear) |
| Krivak II (Project 1135M) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 105.0 (-2, turbine); 210.0 (-6, reduction gear) |
| Kara (Project 1134B) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 110.0 (-2, turbine); 165.0 (-6, reduction gear) |
| Slava (Project 1164) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 98.0 (-2, turbine); 196.0 (-6, reduction gear) |
| Koni (Project 1159) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 14.0 (-2, diesel); 28.0 (-5, diesel); 125.0 (-4, turbine) |
| Nanuchka I (Project 1234) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 17.0 (-2, diesel); 34.0 (-5, diesel) |
| Oslo (F300) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 98.0 (-2, turbine); 196.0 (-6, reduction gear); 29.0 (-4, pump) |
| Stockholm (K11) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 31.7 (-2, diesel); 63.3 (-5, diesel); 140.0 (-4, turbine) |
| Kitty Hawk (CV-63) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 80.0 (-2, turbine); 160.0 (-6, reduction gear); 32.0 (-3, pump); 48.0 (-5, auxiliary) |
| Hauk (Norwegian fast attack craft) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 30.0 (-2, diesel); 150.0 (-4, diesel) |
| Kirov (Project 1144) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 92.0 (-2, turbine); 46.0 (-4, pump); 138.0 (-6, reduction gear) |
| Iowa (BB-61) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 85.0 (-2, turbine); 160.0 (-6, reduction gear) |
| Nimitz (CVN-68) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 82.0 (-2, turbine); 41.0 (-4, pump); 164.0 (-6, reduction gear) |
| Sacramento (AOE-1) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 78.0 (-2, turbine); 156.0 (-6, reduction gear) |
| Merchant ship (Ravenstvo, Leninskiy Komsomol type) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 8.3 (12, diesel); 16.7 (10, diesel); 25.0 (8, diesel) |
| Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 9.5 (12, diesel); 19.0 (10, diesel); 28.5 (8, diesel) |
| Ugra (Project 1886) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 12.5 (-1, diesel); 25.0 (-3, diesel); 37.5 (-5, diesel); 60.0 (-6, auxiliary) |
| Tanker (Sea Isle City, 1981) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 7.2 (12, diesel); 14.4 (10, diesel); 21.6 (8, diesel) |
| Ticonderoga (CG-47) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 121.0 (-2, turbine); 181.5 (-6, reduction gear) |
| Knox (FF-1052) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 93.0 (-2, turbine); 186.0 (-6, reduction gear); 28.0 (-4, pump) |
| Type 22 Broadsword (Batch 1) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 108.0 (-2, turbine); 22.5 (-1, diesel); 45.0 (-4, diesel) |
| Type 22 Boxer (Batch 2) | 60.0 (-6, grid); 120.0 (-9, grid); 180.0 (-12, grid); 300.0 (0, grid); 108.0 (-2, turbine); 22.5 (-1, diesel); 45.0 (-4, diesel) |
| Udaloy (Project 1155) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 102.0 (-2, turbine); 204.0 (-6, reduction gear) |
| Grisha III (Project 1124M) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 21.0 (-2, diesel); 42.0 (-5, diesel); 130.0 (-4, turbine) |
| Okean-class AGI (LINZA) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 25.0 (-2, diesel); 8.3 (-6, diesel); 15.3 (0, diesel, from 1 kn); 30.6 (-3, diesel, from 1 kn); 3.8 (-8, diesel, from 1 kn) |
| Distant-water trawler (Atlantic Peace, 1987) | 50.0 (-6, grid); 100.0 (-9, grid); 150.0 (-12, grid); 250.0 (0, grid); 75.0 (0, diesel); 112.5 (-5, diesel); 37.5 (-6, diesel); 12.5 (-5, diesel); 10.7 (-2, propeller); 21.3 (-6, propeller); 32.0 (-9, propeller); 14.0 (-6, auxiliary, 2-6 kn); 28.0 (-10, auxiliary, 2-6 kn); 42.0 (-14, auxiliary, 2-6 kn); 225.0 (-8, auxiliary, 2-6 kn) |
| biological | 20.0 (0, biological); 40.0 (-8, biological) |
| Mk 48 torpedo | 660.0 (2, propeller, up to 47 kn); 1320.0 (-4, propeller, up to 47 kn); 132.0 (-4, reduction gear, up to 47 kn); 1188.0 (-4, reduction gear, up to 47 kn); 264.0 (-4, turbine, up to 47 kn); 907.5 (12, propeller, from 47 kn); 1815.0 (6, propeller, from 47 kn); 181.5 (6, reduction gear, from 47 kn); 1633.5 (6, reduction gear, from 47 kn); 363.0 (6, turbine, from 47 kn) |
| Mk 48 ADCAP torpedo | 660.0 (-1, propeller, up to 47 kn); 1320.0 (-7, propeller, up to 47 kn); 264.0 (-10, turbine, up to 47 kn); 907.5 (9, propeller, from 47 kn); 1815.0 (3, propeller, from 47 kn); 363.0 (0, turbine, from 47 kn) |
| USET-80 torpedo | 154.0 (-12, propeller, up to 40 kn); 308.0 (-16, propeller, up to 40 kn); 385.0 (-14, turbine, up to 40 kn); 198.0 (-2, propeller, from 40 kn); 396.0 (-6, propeller, from 40 kn); 495.0 (-4, turbine, from 40 kn) |
| TEST-71M torpedo | 105.6 (-12, propeller, up to 32 kn); 211.0 (-16, propeller, up to 32 kn); 264.0 (-14, turbine, up to 32 kn); 176.0 (0, propeller, from 32 kn); 352.0 (-4, propeller, from 32 kn); 440.0 (-2, turbine, from 32 kn) |
| 53-65K torpedo | 180.0 (-2, propeller); 360.0 (-6, propeller); 5000.0 (0, turbine) |
| Mk 46 torpedo | 157.0 (-10, propeller, up to 36 kn); 235.0 (-10, propeller, up to 36 kn); 392.0 (-16, propeller, up to 36 kn); 252.0 (2, propeller, from 36 kn); 378.0 (2, propeller, from 36 kn); 630.0 (-4, propeller, from 36 kn) |
| AT-1 torpedo | 140.0 (-10, propeller); 280.0 (-14, propeller); 350.0 (-12, turbine) |
<!-- fine: righe_firme -->

### 2.4 DEMON

The DEMON (`demon` in `analisi_acustica.cpp`) listens to the envelope of the cavitation noise between 2 and 8 kHz. If
the source is cavitating and can be heard at high frequency, it gives the lines:
- the shaft (−6 dB) and its double (−10 dB);
- the blade rate and two harmonics (0, −4, −8 dB);
as strong as the S/N at 3.5 kHz plus 10 dB, between 0 and 40 dB. `leggi_demon` derives the shaft rate and the number
of blades from them (threshold 6 dB). A source that is not cavitating gives a flat DEMON.

### 2.5 Target strength

For active sonar (chapter C1): the signature's `ts_prua_db` and `ts_traverso_db`. Boats with an anechoic coating
(Victor III, Alfa, Akula) have 10 dB less.

### 2.6 Variations (dossier 18)

With variations on (`UnitaAcustica::variazioni`, standard in the Enhanced; they are turned off with the realism
option) actual ships and submarines get, from the unit's seed:
- **the individual**:
  - broadband ± σ 2.4 dB (at most ±5);
  - rpm lines (turbines, reduction gears, shaft, blade) shifted by σ 1.5% (at most 3%), pumps, auxiliaries and
    diesels by 0.25% (at most 0.5%), the grid identical across the whole class;
  - a fingerprint of ±2.5 dB per line;
  - a “singing” propeller in one out of twenty: a line between 100 and 1000 Hz in a speed window;
- **the pump regime**: automatic (by speed), off, slow or fast. Fast sits `40 log(f_veloce /
  f_lenta)` above slow (Ross's law; `f_veloce`, `f_lenta`: fast and slow frequency). Auxiliaries are on 70% of the
  time, in 20-minute shifts;
- **the moment**:
  - aspect, after Trevorrow:
    `10 log((|cos(θ − 97°)|^1.95 + 0.08) / 1.08) + 3 max(0, −cos θ)`, with θ from the bow, never above zero. On ships
    the bow is −10 dB and the stern −7; on submarines 30% of this. Below 100 Hz it is 30%, rising to 100% at
    300 Hz;
  - turning: +1.65 dB per degree per second, up to 12 dB on submarines and 18 on ships;
  - wear: up to +5 dB;
- **damage**: to the propeller, earlier cavitation and sidebands at ±1 times the shaft rate; to the machinery,
  +6-20 dB on their lines.

With variations off, the source is the class one, bit for bit.

### 2.7 From unit to source

`sorgente_acustica(catalogo, unità)` chooses the signature:
1. a launched decoy (weapon with flag 80h): `adc_mk2`; a false target that is not a weapon: `biologico`;
2. the class; `type53` uses `uset80`;
3. otherwise the category's generic signature: `nave_generica`, `siluro_generico`, `biologico`,
   `sottomarino_generico`;
4. aircraft have no signature (airborne ASW hears them, chapter E5).

Torpedo seekers use the same source on their own scale: `sorgente_per_siluri` gives the broadband level plus 18 dB (a
quiet 688 at 130 dB, as in the seeker model, chapter D1).

### 2.8 Transients

Transients are short sources from the `[transitori.*]` library (62 entries), with the same components as the
soundscape (chapter C3). Events produce them:
- **launch** (`transitori_lancio`): tube flooding 35 s before, equalization 10 s before, muzzle door 5 s before, the
  water-ram shot with its return 3-8 s after, torpedo start-up 0.5-2 s after; for the Harpoon the capsule caps
  20-60 s after, for the Tomahawk the booster;
- **explosion** (`transitori_esplosione`): the shock, then the bubble pulses. The period is
  `T₁ = 2.11 W^⅓ / (d + 10.1)^⅚` (W in kg of TNT, d in m), T₂ = 0.74 T₁ and T₃ = 0.63 T₁, at 14, 20 and 26 dB below
  the shock. Near the surface the bubble vents and does not pulse;
- **implosion** (`transitori_implosione`) of a hull at crush depth: TNT equivalent `(2-3) p V / 4.184
  MJ`, with the dry volume `0.29 L B²` (between 300 and 15,000 m³). The Scorpion (76.7 × 9.6 m) gives about 2050 m³
  and 6 t at 470 m; a 688 about 3200 m³. Then 10-20 minor collapses over 200 s;
- **sinking** of a ship (`transitori_affondamento`): flooding, air, 5-10 minutes of breakup noises, the impact on
  the bottom;
- **active seeker pings**: one ping every `1.2 · 2R / c` with R the range to the target, that is 5.8 s at 3.6 km and
  0.16 s at 100 m.

<!-- generato: transitori_acustici -->
| Transient | Category | Level (dB) | Duration (s) | Cues | Source | Confidence |
|---|---|---|---|---|---|---|
| Torpedo tube flooding | weapon, launch | 128 | 25.0 | gurgling for 20-30 s: a tube is being readied | r7 §1.2 and §6.2; level ESTIMATE | ESTIMATE |
| Torpedo motor start | weapon, launch | 155 | 2.0 | short, sharp bang, then the rising whine: torpedo in the water | r7 §2.5 and §6.2; ESTIMATE | ESTIMATE |
| Tomahawk booster ignition in the water | weapon, launch | 200 | 2.5 | 2 s broadband roar: submarine-launched missile | r7 §1.3: 195-210 dB, very uncertain (ESTIMATE) | ESTIMATE |
| Harpoon capsule: caps blowing off | weapon, launch | 178 | 1.0 | pyrotechnic pop at the surface, 20-60 s after launch | r7 §1.3; ESTIMATE | ESTIMATE |
| Naval gun firing report | weapon, gunnery | 180 | 1.0 | dull, rhythmic thud at the gun's rate of fire: the ship is firing; arrives before the shell | 22 §7.3: 165-180 dB at 1 m equivalent, peak at ~70 Hz [NOSC732]; the maximum is used because with the model's loss (source at 3 m) it is heard within 5-10 km, as in the US Navy sources | ESTIMATE |
| Tube equalization | weapon, launch | 125 | 10.0 | hiss, then a sharp bang | r7 §6.2; ESTIMATE | ESTIMATE |
| Underwater explosion: shock wave (1 kg of TNT) | weapon, explosion | 256 | 3.0 | violent bang, then the bubble pulses | r7 §3.1 (Cole, Willis, dossier 07 §1); calibration ESTIMATE | ESTIMATE |
| Underwater explosion: bubble pulse | weapon, explosion | 242 | 1.0 |  | r7 §3.2: the first bubble ~14 dB below the shock | ESTIMATE |
| Launch: water ram stroke | weapon, launch | 172 | 1.5 | loud, low thump with the tube resonance (~55 Hz): launch | r7 §1.2 and §6.2 (c/4L resonance with L ~7 m); ESTIMATE, audible at 10-40 km | ESTIMATE |
| Launch: ram return | weapon, launch | 155 | 1.0 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| AT-1 active seeker ping | weapon, ping | 200 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Mk 46 active seeker ping | weapon, ping | 205 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Mk 48 active seeker ping | weapon, ping | 210 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Mk 48 ADCAP active seeker ping (FM) | weapon, ping | 210 | 0.5 | broadband FM ping | r7 §6.3; ESTIMATE | ESTIMATE |
| SET-65 / TEST-71 active seeker ping | weapon, ping | 205 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Sting Ray active seeker ping | weapon, ping | 205 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Tp 42 active seeker ping | weapon, ping | 200 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| USET-80 active seeker ping | weapon, ping | 210 | 0.5 | high-pitched ping that speeds up as the torpedo closes | r7 §2.4 and §6.3; ESTIMATE | ESTIMATE |
| Tube muzzle door | weapon, launch | 145 | 5.0 | metallic clunk and hydraulic hum: the door is opening or closing | r7 §6.2; ESTIMATE | ESTIMATE |
| VLS tube hatch | weapon, launch | 145 | 3.0 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Shell bursting on the water (5", 3.5 kg) | weapon, gunnery | 244 | 1.0 | short, dry crack, no bubble: surface explosion; at a regular rate: gunfire (0.75 s Mk 75, 3 s Mk 45, AK-130 and AK-726 doublets) | 22 §7.1 and §10 (Cole, Lloyd mirror); calibration on the model [CALC] | medium-low |
| Proximity-fuzed shell bursting in the air | weapon, gunnery | 224 | 1.0 | like the gun report, but weaker: the sound enters the water only beneath the burst (Snell's window) | 22 §3.5 and §7.1; 20 dB below the burst on the water (ESTIMATE) | ESTIMATE |
| Inert or ricocheting shell entering the water | weapon, gunnery | 204 | 1.0 | short splash with no explosion: practice round or ricochet | 22 §7.2: 30-50 dB below the burst of the same caliber (ESTIMATE; EIS not downloadable) | ESTIMATE |
| Burst from a rotary-barrel gun (AK-630): half a second | weapon, gunnery | 240 | 0.5 | buzz of micro-bursts for 1-3 s: AK-630 | 22 §7.1 (30 mm, 48.5 g: 5 dB below the 5"); 75 rounds per second (4,500/min); ESTIMATE | ESTIMATE |
| Be-12 overflight | asw, aircraft | 155 | — | ~70 Hz and harmonics | 17 §8.3 [CALC]; level ESTIMATE | medium |
| Helicopter in hover: rotor and spray | asw, helicopter | 136 | — | localized surface noise within 0.5-1 nm | 17 §8.3 (listening rule [GIOCO]); level ESTIMATE: the 688's sphere hears it within ~1 nm | ESTIMATE |
| MGAB explosive charge | asw, explosive charge | 215 | 3.0 | single bang at 25, 150 or 400 m; 2-3 at the same spot, 3-4 min apart | 17 §4.2 [ART-Tu142]; level ESTIMATE (100-800 g) | medium |
| Hkp 4 (Vertol 107) in flight | asw, helicopter | 150 | — | ~13 Hz, the two 3-blade tandem rotors | 35: Vertol 107, 264 rpm (ESTIMATE); level like the Sea King | ESTIMATE |
| Il-38 overflight | asw, aircraft | 158 | — | ~70 Hz and harmonics | 17 §8.3 [CALC]; level ESTIMATE | medium |
| Ka-25 in flight | asw, helicopter | 150 | — | 11.9 Hz, coaxial rotors | 17 §8.3; level ESTIMATE | ESTIMATE |
| Ka-27 in flight | asw, helicopter | 152 | — | ~13-14 Hz with the beating of the coaxial rotors | 17 §8.3; rpm and level ESTIMATE | ESTIMATE |
| Lynx HAS.3 in flight | asw, helicopter | 145 | — | ~21 Hz from the 4-blade main rotor; about 100 Hz from the tail rotor | 38: 4-blade rotor; rpm and level ESTIMATE, a little below the larger SH-2F | ESTIMATE |
| P-3C Orion overflight | asw, aircraft | 158 | — | 68 Hz (4 blades x 17 Hz) and harmonics up to ~1 kHz; a few seconds, Doppler +-5 Hz | 17 §8.3 [AT-FERG19] [FMARS22]; level ESTIMATE | high for the tones |
| AQS-13B dipping sonar ping | asw, ping | 211 | 2.0 | ~10 kHz, every 6-10 s, 3-6 pings then silence | 17 §6.4 and §8.3 [MILAQS13B] | high |
| AQS-13F dipping sonar ping | asw, ping | 215 | 2.0 | ~10 kHz, every 6-10 s | 17 §8.3 (215 dB in the asymmetry table) | medium |
| HS-73 dipping sonar ping | asw, ping | 205 | 2.0 | ~10 kHz, every 6-10 s: the Swedish Hkp 4 | 35; frequency and level ESTIMATE | ESTIMATE |
| VGS-2 dipping sonar ping | asw, ping | 200 | 2.0 | Ka-25: rare | 17 §8.3; frequency and level ESTIMATE | ESTIMATE |
| VGS-3 dipping sonar ping | asw, ping | 205 | 2.0 | rare: a contact or a suspicion | 17 §6.5 and §8.3; frequency and level ESTIMATE | ESTIMATE |
| DICASS buoy ping (SSQ-62B) | asw, ping | 200 | 2.0 | 6.5-9.5 kHz, CW or FM, on command | 17 §4.1 and §8.3 [FASSSQ62]; duration ESTIMATE | high |
| RGB-55A buoy ping | asw, ping | 200 | 2.0 | 4 frequencies, on command | 17 §4.2 [ART-Tu142]; frequency and level ESTIMATE | ESTIMATE |
| SSQ-47B buoy ping | asw, ping | 195 | 1800.0 | 13-19 kHz every 10 s: unmistakable | 17 §4.1 and §8.3 [HOLLER]; level and duration ESTIMATE | high for the cadence |
| S-3 Viking overflight | asw, aircraft | 145 | — | turbofan: no propeller tonal, broad hiss | 17 §8.3 [CALC]; level ESTIMATE | medium |
| SH-2F Seasprite in flight | asw, helicopter | 148 | — | ~20 Hz from the 4-blade main rotor; about 95 Hz from the tail rotor | 17 §8.3 like the SH-60; rpm and level ESTIMATE (the Knox, 30/10/2026) | ESTIMATE |
| SH-3 Sea King in flight | asw, helicopter | 150 | — | ~17 Hz from the main rotor | 17 §8.3; rpm and level ESTIMATE | ESTIMATE |
| SH-60 in flight | asw, helicopter | 150 | — | ~17 Hz from the main rotor; 80 Hz from the tail rotor | 17 §8.3; rpm and level ESTIMATE | ESTIMATE |
| SUS Mk 84 | asw, signal | 170 | 80.0 | tones at ~3 kHz for 45-120 s: simulated attack or order code | 17 §4.3 [PRC68SUS]; level ESTIMATE | medium |
| MGAB SZ spiral: train of bangs | asw, explosive charge | 210 | 8.0 | train of bangs at 4 Hz | 17 §4.2 [ART-Tu142]; level and duration ESTIMATE | medium |
| Dipping sonar transducer splash | asw, splash | 150 | 5.0 | splash, then 1-3 min of silence and the pings | 17 §8.3; level ESTIMATE | ESTIMATE |
| Air-dropped torpedo splash | asw, splash | 175 | 5.0 | loud splash, after 5-10 s the motor and the seeker: torpedo in the water | 17 §8.3 [GIOCO] | medium |
| Sonobuoy splash | asw, splash | 160 | 5.0 | sharp crack at the surface; at regular intervals: a sonobuoy barrier | 17 §8.3 [ART-Be12] (2.8 km to Soviet sonars) and [GIOCO] | medium |
| Tu-142 overflight | asw, aircraft | 162 | — | ~49 and 98 Hz (contra-rotating propellers) | 17 §8.3 [CALC]; level ESTIMATE | medium |
| Lightning striking the sea | weather, lightning | 195 | 3.0 | sharp, low bang from any bearing, often 3-5 bangs within half a second; no track: too short; with a thunderstorm nearby, more bangs from different directions | 21e §1 and §5.2: [ABA84] (audible at 30-40 km), [INPEX09] (+15 dB at 5-10 km), [HIL85] via [DOL09]; level and shape ESTIMATE calibrated on the model | medium for existence, ESTIMATE for the levels |
| Hull flooding | hull, sinking | 150 | 1800.0 | rushing noise with many narrow lines: resonances of the flooding hull | r7 §4.3 ([Bry18]: over 100 lines on the LOFAR); frequencies and levels ESTIMATE | ESTIMATE |
| Air escaping from the hull | hull, sinking | 140 | 60.0 |  | r7 §6.2 (Minnaert bubbles); ESTIMATE | ESTIMATE |
| Dropped tool | hull, hull | 138 | 0.5 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Trim or drain pump starting | hull, hull | 135 | 3.0 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Compartment collapsing during the descent | hull, sinking | 185 | 1.0 | dull crashes one after another, ever deeper | r7 §4.1-4.2 (Scorpion: 17 events in 200 s); ESTIMATE | ESTIMATE |
| Collision: propeller blades striking | hull, collision | 150 | 3.0 | rapid bangs that slow down: a propeller has hit something | 16 §2.3 and §2.6; 20 dB below the impact (ESTIMATE) | ESTIMATE |
| Collision: hull against hull | hull, collision | 170 | 2.0 | loud, dull metallic bang, then the hull ringing: two hulls have touched; after the impact both know, whichever was the quieter | 16 §2.6 (180-190 dB for a hard impact); ESTIMATE | ESTIMATE |
| Collision: one hull scraping along the other | hull, collision | 160 | 1.0 | continuous metallic screech after the bang (K-407 and Grayling, 1993) | 16 §2.6 [WP-Kola93]; level and spectrum ESTIMATE | ESTIMATE |
| Collision: sail, rudders or appendages | hull, collision | 170 | 2.0 | ringing crash of plating: a sail, a rudder or a mast struck | 16 §2.6 and §2.3 (blade-like parts); spectrum ESTIMATE | ESTIMATE |
| Diving planes clunk | hull, hull | 128 | 1.5 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Trash disposal (TDU) | hull, hull | 148 | 1.5 | water slug and bubbles, often at the change of the watch | r7 §6.2; ESTIMATE | ESTIMATE |
| Ship breaking up and sinking | hull, sinking | 160 | 450.0 | tearing, bangs and plating for 5-10 minutes | r7 §4.3 (MOL Comfort, CTBTO); levels ESTIMATE | ESTIMATE |
| Slamming hatch | hull, hull | 142 | 0.5 | isolated metallic bang: poor discipline aboard | r7 §5 and §6.2; ESTIMATE | ESTIMATE |
| Hull creaking on a depth change | hull, hull | 128 | 15.0 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Hull striking the bottom | hull, sinking | 190 | 20.0 |  | r7 §6.2; ESTIMATE | ESTIMATE |
| Emergency ballast tank blow | hull, hull | 175 | 30.0 | 30 s roar with large bubbles: emergency surfacing | r7 §4.1 (Thresher at ~30 nmi) and §6.2; ESTIMATE | ESTIMATE |
<!-- fine: transitori_acustici -->

### 2.9 Class signatures

<!-- generato: firme_acustiche -->
| Signature | Broadband at 5 / 10 / 20 / 30 kn (dB) | Cavitation at the surface (kn) | Tonal (Hz, dB) | Propeller: blades, shafts, rpm per knot | TS bow / beam (dB) | Source |
|---|---|---|---|---|---|---|
| Los Angeles (SSN-688, Flight I) | 113 / 120 / 134 / 142 | 5.0 | 300.0, 110 | 7, 1, 6.0 | 12 / 25 | 01 §3.2: 688 Flight I, 60 Hz |
| Sturgeon (SSN-637) | 118 / 127 / 140 / — | 4.5 | 300.0, 114 | 5, 1, 7.0 | 12 / 25 | 01 §3.2 |
| Trafalgar (Royal Navy) | 111 / 118 / 131 / 139 | 5.5 | 300.0, 107 | — | 12 / 25 | 01 §3.2: pump-jet |
| Victor III (Project 671RTM) | 123 / 132 / 144 / 150 | 4.5 | 250.0, 118 | 4, 1, 8.0 | 2 / 15 | 01 §3.2; anechoic (02 §1.4) |
| Alfa (Project 705) | 129 / 139 / 149 / 156 | 4.0 | 250.0, 125 | 7, 1, 4.5 | 2 / 15 | 01 §3.2: Pb-Bi pumps; anechoic |
| Akula I (Project 971) | 113 / 122 / 135 / 143 | 5.5 | 250.0, 108 | 7, 1, 6.0 | 2 / 15 | 01 §3.2 (Miasnikov 110); anechoic |
| Oscar II (Project 949A) | 121 / 130 / 143 / 149 | 4.0 | 250.0, 112 | 7, 2, 5.0 | 15 / 30 | 01 §3.2: large hull, 2 shafts |
| Charlie II (Project 670M) | 134 / 142 / 152 / — | 3.5 | 250.0, 135 | 5, 1, 8.0 | 12 / 25 | 01 §3.2: 2nd generation, 50 Hz |
| Typhoon (Project 941) | 125 / 131 / 145 / — | 4.0 | 250.0, 114 | 7, 2, 4.0 | 15 / 30 | 01 §3.2 (Miasnikov 125) |
| Foxtrot (Project 641) | 124 / 132 / — / — | 3.0 | 250.0, 110 | 6, 3, 14.0 | 12 / 25 | 01 §3.2: on battery; snorkel +20-25 |
| Kilo (Project 877) | 116 / 124 / 138 / — | 3.5 | 250.0, 100 | 6, 1, 12.0 | 12 / 25 | 01 §3.2 (Miasnikov); snorkel +20-25 |
| Victor I (Project 671) | 136 / 145 / 154 / 159 | 3.0 | 250.0, 138 | 5, 1, 8.5 | 10 / 22 | 31 §1: 1st generation, “the noisiest” (Conway), above the Charlie II; no rafting |
| Delta III (Project 667BDR) | 128 / 136 / 149 / — | 3.5 | 250.0, 120 | 5, 2, 6.5 | 15 / 30 | 31 §2: Miasnikov 125-130 dB at 4 kn; 2 shafts, 5-blade propellers |
| Sierra I (Project 945) | 118 / 126 / 139 / 145 | 5.0 | 250.0, 112 | 7, 1, 6.0 | 2 / 15 | 31 §3: between Delta III and Akula; rafting and anechoic coating; “like the early Los Angeles boats” |
| Ohio (SSBN-726) | 106 / 111 / 123 / — | 6.0 | 300.0, 100 | 7, 1, 4.5 | 15 / 32 | 32 §1: the quietest of the US boats, S8G natural circulation, 7 blades |
| Type 206 (U 13-30) | 111 / 120 / — / — | 3.5 | 300.0, 98 | 5, 1, 12.0 | 8 / 18 | 32 §5: 48 m SSK, nonmagnetic; snorkel +20-25 like Kilo and Foxtrot |
| Nacken (A14) | 109 / 118 / 132 / — | 3.5 | 300.0, 96 | 5, 1, 11.0 | 9 / 20 | 35: Swedish SSK like the 206 but larger (ESTIMATE); snorkel +22.5 like the other diesel boats |
| generic submarine | 121 / 130 / 143 / 150 | 4.5 | 300.0, 112 | — | 12 / 25 | class with no signature: medium SSN |
| Oliver Hazard Perry (FFG-7) | 135 / 144 / 157 / — | — | 300.0, 130 | 5, 1, 6.0 | 20 / 32 | 01 §3.2 frigates 150-170, Prairie-Masker -10 |
| Kidd (DDG-993) | 138 / 147 / 158 / 166 | — | 300.0, 132 | 5, 2, 5.5 | 20 / 34 | 01 §3.2, gas turbines, Prairie-Masker |
| Spruance (DD-963) | 138 / 147 / 158 / 166 | — | 300.0, 132 | 5, 2, 5.5 | 20 / 34 | 01 §3.2, gas turbines, Prairie-Masker |
| Krivak II (Project 1135M) | 145 / 154 / 165 / 171 | — | 250.0, 140 | 5, 2, 6.0 | 20 / 32 | 01 §3.2 frigates without Masker |
| Kara (Project 1134B) | 145 / 154 / 165 / 171 | — | 250.0, 140 | 5, 2, 5.5 | 22 / 35 | 01 §3.2 |
| Slava (Project 1164) | 145 / 154 / 165 / 171 | — | 250.0, 140 | 5, 2, 5.5 | 22 / 35 | 01 §3.2 |
| Koni (Project 1159) | 145 / 154 / 165 / — | — | 250.0, 140 | 4, 3, 7.0 | 18 / 30 | 01 §3.2 |
| Nanuchka I (Project 1234) | 145 / 154 / 164 / 171 | — | 250.0, 140 | 4, 3, 9.0 | 15 / 28 | 01 §3.2 (small) |
| Oslo (F300) | 140 / 149 / 161 / — | — | 300.0, 134 | 5, 1, 7.0 | 18 / 30 | 35: Norwegian frigate (modified Dealey), 1,760 t, steam turbine on 1 shaft, 20,000 shp, 25 knots |
| Stockholm (K11) | 135 / 144 / 155 / 162 | — | 300.0, 130 | 4, 3, 12.0 | 10 / 20 | 35: Swedish corvette, 372 t, CODAG on 3 shafts (2 MTU 16V396 and one Allison 570), 32 knots |
| Kitty Hawk (CV-63) | 158 / 167 / 177 / 182 | — | 300.0, 153 | 5, 4, 6.0 | 25 / 40 | 35: steam carrier, 8 boilers and 4 shafts, 280,000 shp, 32 knots; above the Nimitz (boilers, blowers, pumps) |
| Hauk (Norwegian fast attack craft) | 130 / 140 / 150 / 160 | — | 300.0, 125 | 3, 2, 30.0 | 8 / 16 | ESTIMATE: Norwegian Hauk fast attack craft, 36.5 m and 148 t, two high-speed diesels on 2 shafts, 34 knots (kit, extracted/navi/hauk) |
| Kirov (Project 1144) | 150 / 159 / 170 / 176 | — | 250.0, 145 | 5, 2, 5.0 | 25 / 40 | 01 §3.2 carriers/BB 170-180 (nuclear cruiser) |
| Iowa (BB-61) | 155 / 164 / 174 / 179 | — | 300.0, 150 | 4, 4, 6.0 | 25 / 40 | 01 §3.2 carriers/BB 170-180 |
| Nimitz (CVN-68) | 155 / 164 / 174 / 180 | — | 300.0, 150 | 5, 4, 6.0 | 25 / 40 | 01 §3.2 carriers/BB 170-180 |
| Sacramento (AOE-1) | 150 / 161 / 173 / — | — | 300.0, 145 | 5, 2, 6.0 | 25 / 38 | 01 §3.2 |
| Merchant ship (Ravenstvo, Leninskiy Komsomol type) | 160 / 172 / — / — | — | 250.0, 138 | 4, 1, 6.0 | 25 / 38 | 01 §3.2 merchant ships 175-185 |
| Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk) | 162 / 174 / — / — | — | 300.0, 140 | 6, 1, 5.5 | 25 / 40 | 01 §3.2 merchant ships 175-185 |
| Ugra (Project 1886) | 148 / 158 / — / — | — | 250.0, 143 | 4, 2, 8.0 | 24 / 38 | ESTIMATE: Project 1886 submarine tender, 141 m and 9,650 t, two diesels on 2 shafts, 17 knots (kit, extracted/navi/ugra); between the diesel combatants and the merchant ships |
| Tanker (Sea Isle City, 1981) | 165 / 177 / — / — | — | 250.0, 143 | 5, 1, 6.0 | 25 / 40 | 01 §3.2 tankers 180-190 |
| Ticonderoga (CG-47) | 138 / 147 / 158 / 167 | — | 300.0, 132 | 5, 2, 5.5 | 22 / 36 | 32 §2: Spruance hull and machinery, Prairie-Masker |
| Knox (FF-1052) | 142 / 151 / 162 / — | — | 300.0, 136 | 5, 1, 6.5 | 20 / 33 | 32 §3: steam on one shaft, Prairie-Masker not confirmed |
| Type 22 Broadsword (Batch 1) | 140 / 149 / 161 / 169 | — | 300.0, 135 | 5, 2, 6.0 | 20 / 33 | 32 §4: COGOG, Agouti; generator diesels not rafted |
| Type 22 Boxer (Batch 2) | 140 / 149 / 161 / 169 | — | 300.0, 135 | 5, 2, 6.0 | 20 / 34 | 32 §4: the Batch 2, hull lengthened by 15 m for the 2031Z; the same machinery and the unrafted diesels (ESTIMATE) |
| Udaloy (Project 1155) | 145 / 154 / 165 / 172 | — | 250.0, 140 | 5, 2, 5.5 | 22 / 36 | 31 §4: COGAG on 2 shafts, no known air curtain (like Kara) |
| Grisha III (Project 1124M) | 143 / 152 / 163 / 170 | — | 250.0, 138 | 4, 3, 7.5 | 15 / 27 | 31 §5: CODAG on 3 shafts, small (like Koni) |
| generic ship | 145 / 154 / 165 / 172 | — | 300.0, 140 | — | 20 / 32 | class with no signature: frigate without Masker |
| Okean-class AGI (LINZA) | 150 / 160 / — / — | — | 250.0, 132 | 4, 1, 26.0 | 15 / 28 | ESTIMATE: Okean AGI, 540 hp diesel; when drifting only the generator (kit, extracted/navi/agi) |
| Distant-water trawler (Atlantic Peace, 1987) | 167 / 167 / — / — | — | 250.0, 135 | — | 18 / 32 | ESTIMATE: stern trawler, 4,000 hp diesel, controllable-pitch propeller; at work at 2-5.5 kn (kit, extracted/navi/peschereccio) |
| biological | 140 / 140 / — / — | — | 300.0, 150 | — | 0 / 10 | 02 §4.5: baleen whales 180-190 dB at 10-40 Hz (pulses); ESTIMATE in band |
| ADC Mk 2 decoy | 150 / 150 / — / — | — | 300.0, 140 | — | 10 / 10 | 05 §5.1: ADC Mk 2 decoy, 150 dB, point echo (C6b) |
| Mk 48 torpedo | 140 / 140 / 140 / 142 | — | 300.0, 140 | — | -25 / -20 | ESTIMATE: heavyweight torpedo, 150-160 dB at 45 kn |
| Mk 48 ADCAP torpedo | 138 / 138 / 138 / 140 | — | 300.0, 138 | — | -25 / -20 | ESTIMATE: ADCAP quieter |
| Tigerfish torpedo | 138 / 138 / 138 / 144 | — | 300.0, 138 | — | -25 / -20 | ESTIMATE |
| Spearfish torpedo | 140 / 140 / 140 / 140 | — | 300.0, 140 | — | -25 / -20 | ESTIMATE |
| USET-80 torpedo | 145 / 145 / 145 / 145 | — | 300.0, 145 | — | -25 / -20 | ESTIMATE; also the missions' type53 |
| TEST-71M torpedo | 140 / 140 / 140 / 145 | — | 300.0, 140 | — | -25 / -20 | ESTIMATE |
| 53-65K torpedo | 158 / 158 / 158 / 158 | — | 300.0, 150 | — | -25 / -20 | ESTIMATE: steam-gas wake homer, noisy |
| Mk 46 torpedo | 140 / 140 / 140 / 140 | — | 300.0, 140 | — | -28 / -23 | ESTIMATE: lightweight |
| AT-1 torpedo | 145 / 145 / 145 / — | — | 300.0, 140 | — | -28 / -23 | ESTIMATE |
| generic torpedo | 140 / 140 / 140 / 142 | — | 300.0, 140 | — | -25 / -20 | weapon with no signature |
<!-- fine: firme_acustiche -->

### 2.10 Generated civilian ships (sonar block 1)

Traffic (chapter E10) does not use class signatures. Each ship is an individual generated from its seed
(`nucleo/navi_civili.hpp`, `genera_nave_civile`), from the 13 types of `[civili.*]` in `acustica.toml`:
- **cargo:** general cargo ship, container ship, bulk carrier;
- **tankers:** turbine tanker, coastal tanker;
- **ferries and services:** ferry, tug, diesel-electric icebreaker, research ship;
- **fishing:** stern trawler, Soviet BMRT, coastal fishing boat, purse seiner.

A type gives the ranges for the individual: length, draft, service speed, cavitation inception, shafts, blades, rpm,
engines, cylinders, generators, 50 or 60 Hz grid.

<!-- generato: tipi_civili -->
| Type | Length (m) | Service speed (kn) | Cavitation (kn) | Propulsion | Shafts, blades | Shaft rpm | Ships with 60 Hz grid | Source | Confidence |
|---|---|---|---|---|---|---|---|---|---|
| General cargo ship | 90-180 | 13-17 | 8-11 | slow-speed diesel, direct drive | 1, 4 | 110-160 | 50% | 26 §3 general cargo; ECHO Bulker (V_C 13.9 kn) | medium |
| Container ship | 150-290 | 18-23 | 9-12 | slow-speed diesel, direct drive | 1, 5-6 | 80-110 | 60% | 26 §3 container ships (Econship 7RLB90 at 98 rpm); ECHO Containership | medium |
| Bulk carrier | 150-300 | 13-15 | 7-10 | slow-speed diesel, direct drive | 1, 4-5 | 80-140 | 60% | 26 §2.1 Overseas Harriette, §3 bulk carriers; ECHO Bulker | medium |
| Large tanker (turbine VLCC) | 230-370 | 14-16 | 7-10 | turbine | 1, 5-6 | 75-90 | 60% | 26 §3 VLCC (Mobil Hawk, GE turbine, propeller at 90 rpm); ECHO Tanker | medium |
| Coastal tanker and chemical tanker | 60-180 | 12-15 | 8-11 | medium-speed diesel, reduction gear | 1, 4 | 150-250 | 40% | 26 §3 product and chemical tankers; McKenna 2012 chemical tankers; ECHO Tanker | low |
| Ro-ro passenger ferry | 100-200 | 17-23 | 8-12 | medium-speed diesel, reduction gear, controllable pitch | 2, 4 | 130-250 | 30% | 26 §3 ferries (Herald of Free Enterprise, Silja Serenade); ECHO Passenger | low |
| Ocean-going tug | 30-70 | 11-15 | 4-7 | medium-speed diesel, reduction gear | 2, 4 | 150-300 | 50% | 26 §3 tugs (EMD 645, Falk reduction gear); ECHO Tug; Veirs 2016 170 ± 5 dB | low |
| Diesel-electric icebreaker | 120-140 | 14-19 | 8-11 | diesel-electric | 3, 4 | 120-180 | 0% | 26 §3 icebreakers (Krasin, Kapitan Khlebnikov); ECHO Government; DOSITS +10 dB in ice | low |
| Oceanographic research ship | 50-100 | 10-14 | 8-11 | medium-speed diesel, reduction gear, controllable pitch | 1-2, 4-5 | 150-250 | 50% | 26 §3 oceanographic ships (Johan Hjort, Revelle); ECHO Government/Research | low |
| Stern trawler | 40-70 | 11-14 | 3-5 | medium-speed diesel, reduction gear, controllable pitch | 1, 4 | 150-250 | 40% | 26 §3 Western stern trawler; ECHO Fishing; Veirs 2016 164 ± 9 dB | low |
| Soviet large freezer trawler (BMRT) | 84-105 | 12-16 | 3-5 | medium-speed diesel, reduction gear, controllable pitch | 1, 4 | 140-200 | 0% | 26 §3 BMRT Pulkovskiy Meridian (2 x 520 rpm, CPP at 146 rpm); ECHO Fishing | medium |
| Coastal fishing boat (longliner, gillnetter) | 15-45 | 9-12 | 4-7 | high-speed diesel | 1, 3-4 | 300-600 | 50% | 26 §3 longliners and gillnetters; ECHO Fishing | low |
| Purse seiner | 30-70 | 12-15 | 4-6 | medium-speed diesel, reduction gear, controllable pitch | 1, 4 | 200-350 | 50% | 26 §3 purse seiners; ECHO Fishing | low |
<!-- fine: tipi_civili -->

**Level.** The JOMOPANS-ECHO model (MacGillivray and de Jong 2021) for the type's ECHO class:

```
L(f) = K − 20 log f1 − 10 log((1 − f/f1)² + D²) + 20 log(l / 91.44 m)      K = 191, D = 3, f1 = 480 / V_C
```

- The cargo classes also have the peak below 100 Hz.
- The level is integrated over 5-200 Hz like the broadband level of §2.1, and at the class speed V_C it is the ship's
  service level.
- Around service speed it rises and falls with `40 log V` (ESTIMATE: ECHO and RANDI give 60 log V over the fleet,
  Veirs 2016 about 1 dB/kn per ship).
- Below cavitation inception it is 6 dB lower, never more than 30 dB below the service level.
- Each individual has a deviation of σ 4 dB, and each type a period correction from −3 to +13 dB that brings the mean
  onto the measurements (the tug +13: ECHO measures it at 3.7 kn in port).

**Lines:**
- the propeller: shaft and blade, like the other signatures;
- the **slow-speed diesel**, two-stroke, direct drive: the firing lines at `cilindri × asse` (cylinders × shaft;
  `RigaFirma::multiplo_asse`), which follow shaft rpm. The ratio to the blade rate, `cilindri / pale`, is fixed at
  every speed;
- the **medium-speed diesels**, four-stroke with reduction gear: firing at `cilindri × giri / 120` (`giri`: rpm) and the
  engine rotation. Several engines on the same gear beat against each other. With the **controllable-pitch
  propeller** (`FirmaRumore::giri_costanti`: ferries, fishing boats, research ships) the shaft turns at constant rpm,
  and shaft, blade and engines do not give away the speed;
- the **diesel-electric**: the diesel generators at fixed rpm;
- the **turbine**: the rotor and the reduction-gear wheel locked to the shaft, the turbogenerator fixed;
- the ship's service **generators**: at synchronous rpm (`120 f / poli`, with `poli` the poles), with their 50 or
  60 Hz grid, the harmonics and the pumps. The strongest line, the tonal, is the firing of the first generator.

**DEMON.** Generated civilian ships have it above cavitation inception. Other ships do not: for them cavitation is in
the table (`v_cavitazione_kn = 0`), as before.

**In the catalog** there is the typical signature of each civilian type among the signatures, from the id's seed: it
serves the library and the missions that place a ship of that type. Merchant, cargo ship, tanker and fishing boat
remain the usual hand-made signatures. In the library the civilian types have the name, the subcategory “civilian”
and the clues:
- “every ship is different”;
- the shaft-locked diesel lines;
- the controllable pitch.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Broadband by speed, by class | dossier 01 §3.2 | medium (open reconstructions); **ESTIMATE** for classes without data |
| Spectrum shape, −20 dB at 1 kHz and −20 dB/decade | dossier 01 §3.1 | medium |
| Cavitation inception with depth | dossier 02 §2.3 | high (form) |
| Cavitation step and slope (10 dB, 40 dB/decade) | dossier 02 §2.3 | **ESTIMATE** |
| Machinery lines, absolute levels | dossier 02 §2.6, §2.7; dossier 01 §3.2 | medium on frequencies, **ESTIMATE** on levels |
| Blade lines after Ross, +15 dB at 10 kn | dossier 02 §2.2 [Ross] | **ESTIMATE** |
| DEMON, 2-8 kHz, +10 dB | dossier 02 §2.7; dossier 09 | **ESTIMATE** |
| Target strength, −10 dB anechoic | dossier 02 §1.4 | medium |
| Snorkel +22.5 dB | dossier 01 §3.3 | medium |
| Variations: Sponagle (2.4 dB), Trevorrow (aspect, turning), Ross (pumps), Shin (damage) | dossier 18 §3 | medium; **ESTIMATE** the 30% on submarines |
| Weapon and hull transients | dossier 18 §8, note “transitori_armi_r7”; dossier 07 §1 [Cole] [Willis] | medium; **ESTIMATE** the implosion volume calibrated on the Scorpion |

Dossier 02 §2.6 gives higher broadband levels, but in a different band (100 Hz-10 kHz): we followed dossier
01, which has the points by speed.

## 4. Classic and Enhanced

In the Classic each unit has a single noise number (`+3A`) that is multiplied by speed
(`docs/originale/sensori_e_navigazione.md` §3.3), and the acoustic events (§4: launch, ping, explosion…) are added to
the range. Signatures, lines, DEMON, cavitation with depth and variations are Enhanced only. Under the simulation
rule, the Enhanced's transients replace the Classic's acoustic events.

## 5. How it shows in the game

- **LOFAR and waterfalls** (Volume 1, §3.4): the lines, which shift with speed for the pumps and the propeller; the
  ship's grid, which tells the nationality.
- **DEMON** (Volume 1, §3.4): shaft rate and blades of a cavitating target.
- **Messages**: 313 we are cavitating, 344 contact is cavitating, 345 transient, 347 new LOFAR line.
- **Headphones** (chapter C8): you hear the signature, with the transients.
- **Silence**: going slow and deep avoids cavitation; slow pumps lower the lines.

## 6. Calibration and tests

- Beam ranges at the Faeroes in winter, TB-16 at 5 knots (chapter C1): 688 at 5 knots 6.4 km, Victor III 13.6 km,
  Alfa at 20 knots 161 km.
- Scorpion implosion: about 6 t of TNT equivalent at 470 m, as in Rule.

Tests:
- `test/prove_acustica.cpp`: “radiated noise with speed, cavitation and snorkel; self-noise and directivity”,
  “signature and sensor catalog consistent with the classes”, “sources from the units”, “cavitation from the
  signature or from the dynamics, bottomed”;
- `test/prove_variazioni_acustiche.cpp` (`variazioni:`);
- `test/prove_analisi_acustica.cpp` (LOFAR, DEMON, signature analyzer);
- `test/prove_transitori_armi.cpp` (launches, explosions, implosions, sinkings, seeker pings);
- `test/prove_navi_civili.cpp` (`navi civili:`): the types in the catalog and the classes; the same seed gives the
  same ship within the ranges; the service levels within the measurements (mean over 200 ships: container ship
  188 dB, bulk carrier 187, tanker 182, merchant 179, ferry 174, tug 169, research ship 166, fishing boat 162;
  McKenna 2012 and Veirs 2016); the slow-speed diesel lines follow rpm and the controllable-pitch ones do not;
  individuals of the same type can be told apart.

## 7. Known limits and planned work

- The signatures are reconstructions from open sources: the real signatures are classified.
- The grid tonal is a game choice (the fifth harmonic) to give each class a strong line.
- There is no aspect effect without variations, nor for weapons, decoys and library sources.
- Transients have no propagation delay: they arrive at the instant of the event.
- Civilian ships: the line levels are ESTIMATES, because open sources give them for only one ship (Overseas
  Harriette). The spectrum shape is the common one of §2.1, not that of the ECHO class. The fathometers of research
  ships and fishing boats are not there yet.

## 8. References

- Code: `nucleo/acustica.hpp`, `nucleo/src/acustica.cpp`, `nucleo/analisi_acustica.hpp`,
  `nucleo/src/analisi_acustica.cpp`, `nucleo/transitori_armi.hpp`.
- Data: `data/motore/acustica.toml` `[firme.*]` and `[transitori.*]` (from `tools/pipeline/acustica.py` and
  `tools/pipeline/sorgenti_libreria.py`).
- Research: dossier 01 §3; dossier 02 §1.4, §2; dossier 07 §1; dossier 09; dossier 18 §3 and §8; dossier 26 (civilian
  ships: `tools/pipeline/civili.py`, `nucleo/navi_civili.hpp`).
