# E11. Under the Ice

*Author: disassembler (the field, the canopy, the acoustics of the pack, the false echoes); the runtime for the
shipboard rules, the collision, the AI and the missions. Review of 03/11/2026. Status: reviewed by the authors (editor:
kit).*

## 1. What it is for

Under the ice pack the submarine is better hidden and blinder:
- **above** it has a roof: no periscope or antennas, radio arrives only on ELF, and it can come up only where the ice is
  open or thin;
- **the roof has keels**, ridges of ice that reach down to 20 m (50 in multiyear pack) and that the sail can
  strike;
- **the sonar** hears a different sea, with the ice creaking and the ridges pressing together, and active sonar takes
  the keels for targets.

This chapter tells how the game builds the ice, how the boat measures it and how it hears it. Missions I16 “The White
Bastion” and I17 “The Yekaterina Sill”, in the Sea of Okhotsk in March, are the ones that use it most.

## 2. The model

### 2.1 The ice field

`nucleo/campo_ghiaccio` (`CampoGhiaccio`) is procedural and deterministic from the mission seed, on the coverage the
weather gives point by point (`StatoMeteo::ghiaccio`, from 0 to 1; chapter E7). The sea is divided into 200 m cells:

- **level ice thickness:** 1 m in first-year ice, 3 m in multiyear pack beyond 80° latitude (Sharpe 1988), with ±30%
  between cells (ESTIMATE);
- **the keels:** with a probability from the ridges per km of track (4 per km, ESTIMATE) a cell has a keel. The draft
  is lognormal, with the mean and the 99th percentile of Ervik 2023 for first-year ice in the southwestern Barents: mean
  3.8 m, 99th percentile 9.4 m, maximum 20 m. In multiyear pack the ridges reach 50 m;
- **open water:** polynyas and leads in 1.5 km blocks. At full coverage they are 10% of the sea (CNR08); half of those
  blocks is closed again by thin new ice, nilas, between 5 and 15 cm. Nilas is what a 688 can break through when
  surfacing;
- **the drift:** the pack moves rigidly, at under a knot (0.1 and 0.05 m/s, ESTIMATE). `in(p, t)` looks at the point p
  minus the drift over time: a polynya from an hour ago is no longer where it was.

For every point the field tells whether there is ice, whether it is open water or nilas, the thickness and the
**draft**: the keel, if there is one, otherwise 0.9 of the thickness. `pescaggio_max(a, b, t)` gives the deepest along a
leg, for the sail collision and for the warnings.

The fine shape of a ridge, long and narrow, is a simplification: here a keel is the maximum draft of its cell.

**Moving ice** (God's-eye slide, D4; docs/28 §3.3; only in the slide, chapter F8):
- **piecewise drift:** `cambia_deriva(t, v)` changes the speed of the pack from that instant. The field does not jump:
  `spostamento(t)` is the sum of the pieces. The edge of the pack follows the changed drift, not the normal one;
- **forced zones:** `forza_zona` is a circle fixed in the world.
  - **Open:** a polynya that opens from the center over `transizione_s`, open water;
  - **close:** where there is open water nilas forms, thickening from 5 to 15 cm during the transition, then level
    ice; the ice that was there stays. Whoever has surfaced is not trapped instantly: they get the warning, and at the
    end the under-ice block applies (§2.5). No damage.
  - With a duration, afterward it goes back in the same time;
- **a single coverage:** `CampoGhiaccio::copertura_in(p, t)` takes into account the changed drift and the zones.
  `Missione::copertura_ghiaccio(p)` uses it only if the field has been changed, otherwise it is the weather, bit for
  bit. It is read by the acoustics (`ambiente_acustico`, hence §2.3) and by the shipboard rules: under an open polynya
  the open sea returns, with its noise and its surface;
- **who sees what:**
  - the periscope view (`app/vista_ghiaccio.hpp`) takes the coverage from `copertura_ghiaccio` and the displacement
    from `spostamento(t)`: floes and ridges stay attached to the field after a change of drift, and above a polynya the
    sea is no longer calmed by the pack. With no changes it is the weather and the drift over time, bit for bit;
  - the player's chart remains the climate (`disegna_meteo_carta`): polynyas and changed drift are not on it. The boat
    knows them only from the canopy it measures (§2.2): under an open polynya the sounder and the sonar keep measuring
    even if the coverage is 0, and the open-water message arrives;
  - the spectator's chart draws them from the X records alone (`polynye_a` in `app/segni_ambiente.hpp`, with the phase
    of the field), hence also in the replay from file: chapter 12. The surrounding pack comes from a climate grid in the
    trace metadata (`missioni/griglia_ghiaccio.hpp`, 10 km spacing, ESTIMATE), written only in the slide of a theater
    with ice; `campo_spettatore` rebuilds the field from it with the drift and the zones of the records. At Kunashir in
    February, on the real edge and with two overlapping drifts, the maximum difference from the field is 0.03 of
    coverage, and the 0.5 edge changes in 0.9% of the check points;
  - a `meteo` intervention with realistic weather freezes the sea and the weather over the whole theater, but not the
    pack: the coverage remains that of the point (`Meteo::fissa_sopra`). With an author's fixed weather or with the
    simplified one the ice stays uniform, as it was.

### 2.2 The canopy and the upward-looking sounder

![A section of the ice canopy: keels, polynya and nilas above the 688 with the sounder and the BQS-15](../figure/schemi/e11_volta.svg)

`nucleo/volta_ghiaccio` is what the boat knows of the ice, from measurements alone (like the seabed picture for the
bottom, chapter C12 §2.12):

- **the upward-looking sounder:** a 12° cone, up to 1,000 m, one measurement every 2 s in the mission. It measures the
  deepest draft in the cone, so a nearby keel is seen before the boat is under it. The error is 0.5 m plus 1%
  (ESTIMATE). **Smooth ice** under 1 m looks like open water 4 times out of 10 (ESTIMATE, from the 1962 experience:
  “it does not distinguish 3 feet of smooth ice well from open water”);
- **the keel sweep ahead:** every 5 s the active BQS-15 of the Los Angeles class, the Soviets' MG-70 and the BQS-8 of
  the Sturgeons (chapter C7 §2.9) look for keels ahead of the bow. Those that reach down to within 10 m above the top of
  the sail become an obstacle;
- **the canopy picture:** per cell the deepest draft measured and how many times the cell has looked open. The
  candidate polynyas are the cells seen open, with their age: the pack drifts, and the picture does not correct for it.
  It is saved and reloaded with the mission; the field is rebuilt from the seed;
- **the crew's warnings**, from measurements alone:

| Message | When |
|---|---|
| 486 | the canopy less than 15 m above the top of the sail, or coming down over two recent soundings |
| 487 | a keel ahead that reaches the boat's depth within the reaction time |
| 488 | open water overhead |
| 489 | the masts blocked by the ice |
| 484 | too fast for the range seen since the last sweep (the same warning as for the bottom) |

The measurements arrive at the estimated position, as for the bottom. Under the ice pack there is no fix requiring an
antenna, so the picture is not corrected.

### 2.3 The acoustics of the pack

Under the canopy the sea sounds and propagates differently (dossier 06 §5.1; `nucleo/src/acustica.cpp`). The character
of the pack is read in 5 km cells, every 10 minutes (`Missione::carattere_ghiaccio`):

- **ridges pressing together** (`ghiaccio_creste`, the fraction of points with a keel relative to a “full” pack at
  30%): a noise of its own around 100 Hz, 72 dB plus 10 log of the fraction, falling by 12 dB for every 0.6 decades;
- **thermal cracking** with cold air (`ghiaccio_fessure`: from −10 °C to −30 °C, from 0 to 1): up to 18 dB more around
  2 kHz;
- **the wind** makes no noise where there is ice: its contribution is weighted by the open water;
- **the surface** is the canopy: in place of the waves its roughness, 1 m in first-year ice and 2.5 m in multiyear. Each
  bounce loses 0.5 dB in the ice (ESTIMATE), and the surface reverberation of active sonar is that of rough ice (−30 dB
  at 10° grazing plus 10 log of the roughness, at most −15 dB).

The cracks and the grinding floes also have their real samples (AWI, “Polar Sounds”, CC BY 4.0) in the sonar
headphones (chapter C8).

![Ambient noise under the pack, with and without the cold, against the open sea](../figure/acustica/e11_rumore_pack.svg)

### 2.4 The false echoes of the keels

A keel is a rough reflector as large as a hull. Its target strength grows with draft: 0 dB at 10 m, +6 dB for each
doubling, between −15 and +10 dB (ESTIMATE; `forza_bersaglio_chiglia_db`).

- **Torpedo seekers:** an active seeker near the canopy (within ±20° of elevation and within its acquisition) sees the
  ridges as stationary targets, like decoys (`echi_chiglie_siluro`). A keel below the seeker's ceiling fools it
  sometimes; above the ceiling (15 m by default) it does not. Wake-homers do not see them.
- **Active sonar:** a ping under the pack, the player's or the AI's (symmetry, since 31/10/2026), gives the false echoes
  of the ridges deeper than 6 m, out to 8 km, the nearest one every 5° (`echi_chiglie_ping`). They do not become
  contacts: the sonar cannot tell them from a stationary target. To recognize them you need the canopy of the seabed
  page and patience: an echo that does not move, where the canopy comes down, is a keel. Inside an open polynya the ping
  hears the keels beyond the edge. The environment is taken from the keel's side, because the path runs under the pack;
  otherwise the whole path would count as open sea. In the Barents, ping from 40 m: 7 false echoes in the pack, between
  1.6 and 2.8 km; from the center of a polynya of 1 km radius still 7, of 2 km 2, of 4 km 1, of 6 km 0.

### 2.5 The shipboard rules

Under the ice pack, that is with ice above and not open water (`sotto_banchisa`), nothing reaches the surface:
- **masts and periscope:** they do not go up; the order does not apply and the crew warns (489, “masts blocked by the
  ice”);
- **the radio:** ELF only. The floating wire and the buoy do not reach the air, so no VLF or HF, and no reports or
  acknowledgments;
- **surfacing:** only in open water or in nilas. The canopy picture marks them (488, “open water overhead”); coming up under
  real ice is a collision from below (§2.6);
- **the fix:** none with the antenna or the periscope (satellites, Loran, radar, visual, lighthouses). The bathymetric
  fix remains, where the bottom has useful isobaths; otherwise you navigate by dead reckoning (chapter C12);
- **the tallies:** time under the ice pack, surfacings in the ice and collisions count toward the achievements and the
  statistics (chapter F3); with at least 10 minutes under the ice pack a Quick Missions or editor mission counts as
  Arctic for the career.

### 2.6 The sail striking the ice

- **When:** the top of the sail touches a keel or the canopy. Moving ahead the collision is bow-on; rising under the
  canopy it is from below, on the center of the sail.
- **With what:** a fixed obstacle with the mass of the keel, draft² × 60 m of porous ice (density 0.9, porosity 0.7;
  ESTIMATE). The collision is evaluated by the collision model (chapter E3), with the same contract as collisions
  between units.
- **Damage:** DanniSottomarini applies it: sail, masts, periscopes and, beyond a certain energy, the hull.
- **After:** the boat stays 2 m below the keel, at one fifth of its speed, until it moves away. One collision per keel:
  the next one counts only after 20 s.
- **In the water:** the collision puts its transients into the water, like a collision, and whoever is listening hears
  them. In depth changes beyond 100 m deep the hull creaks, as everywhere (the hull transients, docs/18).

### 2.7 The AI under the ice pack

- **The AI's canopy:** every AI submarine has its own canopy picture, from the upward-looking sounder, except when
  silent. Those that have one make sweeps with the ice sonar: the Soviets' MG-70, the 688s' BQS-15, the Sturgeons'
  BQS-8, every 5 s. Every sweep is a pulse that the others can intercept.
- **Depth:** it keeps the top of the sail 25 m below the keels measured up to 2 km ahead, never deeper than 300 m (the
  bottom is watched by the bottom sounding), and at least 4 knots for steerageway. It does not avoid the keels it has
  not measured.
- **The refuge:** a diesel boat under the pack goes deep on the battery toward its refuge, that is the most recent
  polynya in its picture, and searches for it again every 10 minutes because the pack drifts. There it comes up and
  stays slow (1.5 knots).
- **The fix:** as for the player, none under the ice pack; its navigator stays on dead reckoning.
- **Air ASW:** sonobuoys and dipping sonar only in open water (chapter E5); the datum under the pack stays without
  sonobuoys.
- **Pings:** an AI ping under the pack has the false echoes of the keels (§2.4).

## 3. Sources and confidence

| What | Source | Confidence |
|---|---|---|
| First-year keels (mean 3.8 m, 99th percentile 9.4 m) | Ervik 2023, southwestern Barents (dossier 06 §5) | high for the numbers; the per-cell distribution an **ESTIMATE** |
| Multiyear pack (3 m, ridges down to 50 m) | Sharpe 1988 (dossier 06 §5) | medium |
| Open water at 10% | CNR08 (dossier 06 §5) | medium |
| The upward-looking sounder and smooth ice mistaken for water | dossier 06 §1.1, the 1962 experience | low; the numbers an **ESTIMATE** |
| The noise of ridges and cracks, the roughness of the canopy | dossier 06 §5.1 | medium for the shape; the levels an **ESTIMATE** |
| The target strength of keels | dossier 06 §5.1 | **ESTIMATE** |

## 4. Classic and Enhanced

Ice exists only in the Enhanced, with the weather and the acoustics. In the Classic the sea has no ice.

## 5. How it shows in the game

- **The seabed page** (Ctrl+H): under the ice it becomes the canopy page, with the profile measured above the boat,
  the keels ahead and the blue ticks of open water (chapter C12 §2.12).
- **The chart:** the candidate polynyas of the picture.
- **Messages** 484 and 486-489.
- **The sonar headphones:** the creaking pack.
- **The sweeps of the ice sonar** (BQS-15, BQS-8, MG-70): the intercept receiver and the passive sensors hear them, and
  the warning “We're being pinged” reaches the player at most once a minute for sweeps (19/11/2026). The statistics
  count them separately (chapters F4 and F8).
- **Slide S9 “The Sturgeon under the pack”** (sandbox, Okhotsk in March, theater weather): an AI Sturgeon with the
  BQS-8 on under the canopy, a Victor III and the commander's Alfa hunting it. The sandbox commander, under the ice
  pack, does not come up for the radio (19/11/2026: before, the Alfa struck the canopy). In one hour, seed 1, the Alfa
  receives 34 “We're being pinged” warnings.

## 6. Calibration and tests

- `test/prove_campo_ghiaccio.cpp`: Ervik's keels, the 10% open water, nilas, the coverage; deterministic from the
  seed, the rigid drift, the maximum draft along a leg; piecewise drift without jumps, the edge following it, the
  polynya that opens and returns, the one that closes into nilas.
- `test/prove_modifica_profilo.cpp`: the coverage in the mission, the polynya closing over a boat, two identical
  games.
- `test/prove_vetrino_ghiaccio.cpp`: the periscope view attached to the field, bit for bit with no changes; the
  spectator's polynya following the same path as the field, going out and coming back, and the previous chart once the
  return is over; the player's chart identical with and without the polynya, with the sounder measuring it; the grid
  only in the slide with ice, traces without a grid or corrupted opening as before; the spectator's pack against the
  real one at Kunashir; the edge following the drift; the spectator's profile against `Missione::profilo_in`, in one
  zone and in the whole theater, in the transition and on the return; the rows, also in polar waters; the metadata only
  in the slide; identical screen without the month or with a corrupted month; frozen weather leaving the pack where it
  is (grid identical cell by cell); the false echoes inside the polynya against the keels beyond the edge; the camera
  only on the Alfa.
- `test/prove_volta_ghiaccio.cpp`: the sounder and the mistaken smooth ice; keels ahead and obstacles; range and
  warnings; the picture saved and reloaded; in transit at 15 m the warning before the keel; the sounder's history; the
  false echoes for the seeker near the canopy and not at depth.
- `test/prove_ghiaccio_missione.cpp` (the runtime's): the pack from the weather; the canopy of the 688 with the BQS-15
  and of the Victor with the MG-70; the sail collision; the Victor going down under the keels; nothing without ice and
  in the Classic; VLF and ELF; antenna and periscope blocked; the seeker fooled; the false echoes of the ping of the 688
  and of the AI; the Sturgeon with the BQS-8; the PMR-2 bypassed; the BQS-8 sweep that is heard and goes into the
  statistics, and the player's in the report.
- `test/prove_libreria_missioni.cpp`: I17, the Sturgeon with the BQS-8 under the pack that does not see the PMR-2 and
  goes through the gap.
- `test/prove_comandante_ia.cpp`: the sandbox commander under the pack does not come up for the radio and does not
  strike the canopy (scene S9).
- `test/prove_scafo.cpp` (the runtime's): the hull creaking when going down beyond 100 m, heard by a ship at 2 km; the
  emergency blow that is heard far away.

## 7. Known limits and planned work

- **The keels are cells**, not long ridges: a real ridge cuts across the path for hundreds of meters, here it is a
  200 m cell.
- **The pack does not move in pieces:** it drifts rigidly, with no opening and closing of leads during the mission. In
  the God's-eye slide the drift changes piecewise and polynyas open and close (§2.1), but always with a rigid field.
- **There is only one spectator grid,** taken before the first step. The fine cells of the field, natural polynyas
  included, are not on the chart.
- **Propagation** under the ice does not have the surface duct typical of the Arctic (the profile with a positive
  gradient from the surface): it uses the climate profile of the theater.

## 8. References

- Dossier `docs/ricerca/06` §1.1 and §5; the plan `sotto-ghiaccio-piano.md` (option A, approved on 29/10/2026).
- Code: `nucleo/campo_ghiaccio`, `nucleo/volta_ghiaccio`, `nucleo/src/acustica.cpp` (noise and surface),
  `missioni/src/missione_ghiaccio.cpp` (the runtime's).
- Chapters: C2 and C3 (propagation and noise), C7 (BQS-15), C8 (audio), C12 §2.12 (the canopy page), E3 (collisions),
  E5 (air ASW), E7 (weather).
