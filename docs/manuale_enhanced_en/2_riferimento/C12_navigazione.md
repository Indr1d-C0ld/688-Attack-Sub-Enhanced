# C12. Navigation

*Authors: kit session (chart and seabed); the uncertain-position module is by the disassembler session; the chart
tools and the TMA (chapter C13) are reviewed by the main session. Review of 29/10/2026 (GPS 1990+, fix quality, the
bathymetric fix on the chart, the AI's inertial navigator). Status: reviewed (editor: kit).*

## 1. What it is for

It says where the bottom, the coast and the boat are: the true seabed the boat touches, the period charts it navigates
by, which do not match the true seabed, and the position the boat believes it has. In 1989 a submarine never knew
exactly where it was, and its charts had gaps and errors: this chapter explains how the game renders that. With
realistic navigation the boat knows where it is only by estimate. The error grows with time, and fixes (satellite,
Omega, stars, coast, bottom) bring it back at a price: coming up, raising a mast, slowing down, emitting. The AI
navigates by the same rules. The bottom picture (§2.11) puts on the chart what the fathometer and the BQS-15 have
measured: where the chart is wrong, you find out only by measuring, and every ping can be heard.

## 2. The model

### 2.1 The true seabed

- **Source**: EMODnet for the six European theaters, ETOPO 2022 for the Kurils; a 16-bit heightmap in 200 m cells, in
  an azimuthal equidistant projection centered on the theater (`data/motore/teatri/<teatro>.fdl`, `GEO1` block with
  the center).
- **Lookup**: bilinear interpolation between cell centers; outside the grid there is no bottom.
- **Coordinates**: `Fondale::geografiche` and `proiettata` convert between the plane and WGS84 latitude and longitude
  with Vincenty's direct and inverse problems from the center: in the azimuthal equidistant projection on the
  ellipsoid, distance and azimuth from the center are those of the plane. Deviation from pyproj under 1 cm at 230 km.

### 2.2 The bottom and groundings

The same for all units (ships and submarines; aircraft excluded). Depth is keel depth; on the surface the draft
counts.

- **Grounding**: a step that would take the keel into a shallower bottom (and shallower than the one it is over) does
  not happen: the unit stops. You can always get off a shoal toward deeper water; the grounding ends 50 m from the
  point.
- **On the bottom**: the keel rests on it (`sul_fondo`).
- **Damage**, on first contact: `integrità × (v / 20 m/s)²` (`integrità`: integrity), with the true speed or the rate
  of descent. Below 1 m/s no damage; 30 knots into the coast takes 59%, a 5.5 m/s descent 8%. The original always took
  40 points.
- **Player**: message 30 (“we scraped bottom, hull damaged!”), or 9 (“smashed into the bottom captain”) with mission
  outcome 1, boat lost, as in the original (`Missione::urta_fondo`).
- **Weapons**: underwater they do not go below the bottom; on the coast the torpedo is lost.

### 2.3 The AI pilot

In the original, ships ignored the seabed and passed over land. The remake's pilot:

- **routes**: toward a destination, if the direct path runs into shallow water, an A* route over the connected cells,
  pruned by line of sight. Minimum water: draft + 0.5 m; between minimum and comfortable (draft + 3 m for ships, + 10 m
  for submarines) the cost is fourfold. A destination in unconnected water (a fjord closed by a shallow sill) leads to
  the nearest reachable point;
- **line-of-sight avoidance** of shoals when there is no destination, with 15° deflections;
- **maneuvering speed**: 5 knots while skirting a shoal or turning more than 45°;
- **clearance**: submarines keep the keel 25 feet (7.6 m) above the bottom, here and along the heading;
- **emergency stop**: engines stopped if the keel would touch within one and a half times the stopping distance (plus
  200 m);
- **placement**: units that start, or that scripts create, in less than comfortable water or in an enclosed pool
  (under 20 km²) are moved to the nearest comfortable water.

Verification (`strumenti/verifica_fondale.cpp`): 22 scenes × 5 seeds × 60 minutes, with and without seabed: no AI
collisions, no unit on land. Outcomes can differ: different routes around shoals change the engagements, and the tool
reports this without counting it as an error.

### 2.4 The period charts

Each side navigates on its own chart (`data/motore/teatri/<teatro>_carta_<nato|urss>.fdl`, from
`tools/pipeline/carta_epoca.py` with the parameters in `carte_epoca.yaml`, all **ESTIMATE**). It is the true seabed
degraded as the period surveys knew it, on the same grid. Generation is deterministic, with the seed from theater and
side:

1. **survey campaigns** in Voronoi blocks of 20-50 nm: year, agency, orientation of the lines, offset, and error of
   the sound speed used. Depending on coverage some stay unsurveyed; the enemy coastal strip (22 km) is never
   surveyed;
2. **sounding lines** at the theater's spacing (dense over sills, sparse in basins), sampled with a cone-beam echo
   sounder, plus scattered soundings in the unsurveyed zones;
3. **reconstruction** by triangles from the wrong positions, with the true coastline at zero depth;
4. **generalization** with a low-pass filter that preserves shoals;
5. depths in whole meters, land in 10 m steps;
6. **annotations** for real features that dropped off the chart: ED (existence doubtful), PA (position approximate),
   “reported shoaler depth”, “discolored water”.

A cell is “unsurveyed” if it is farther than 1.5 times the spacing from every line. The result, over the theater's
sea area:

| Theater | NATO: unsurveyed / mean error / annotations | USSR: unsurveyed / mean error / annotations |
|---|---|---|
| Baltic | 20% / 1.1 m / 0 | 0% / 1.1 m / 1 |
| Barents | 29% / 7.4 m / 15 | 0% / 4.2 m / 22 |
| Celtic | 0% / 77 m / 43 | 9% / 83 m / 25 |
| Faroe Islands | 3% / 16 m / 43 | 13% / 16 m / 45 |
| Gibraltar | 0% / 16 m / 32 | 11% / 18 m / 52 |
| Kunashir | 30% / 67 m / 58 | 0% / 43 m / 60 |
| Otranto | 17% / 21 m / 53 | 16% / 25 m / 41 |

In the deep theaters (Celtic Sea, Kurils) the mean error comes mostly from the wrong sound speed over bottoms deeper
than 2,000 m. **Simulation, AI pilot and groundings use only the true seabed**: the chart is only for whoever looks at
it.

### 2.5 The drawn chart

`grafica/carta_vga` (chapter E9 for the graphics): the seabed per pixel with Bayer dithering between depth bands, hill
shading from the northwest over seabed and land, a smooth coastline with the surf band, small islands always visible,
the main depth contours with their numbers (engraved on the NATO chart, stenciled on the Soviet one), unsurveyed areas
hatched, the safety contour, soundings only where the period chart “knows”. The chart furniture: border with minutes
(the step grows with scale: 1, 2, 5, 10, 15, 30, 60 minutes), compass rose with the 1990 magnetic declination
(ESTIMATE from the IGRF/WMM model for the theater center), scale in nautical miles, DMAHTC or GUNiO MO SSSR title block
with the edition; outside the border, the white margin of the sheet. The cache is shifted as long as the view moves
less than 48 pixels. The safety contour follows depth with a limit: while the boat changes depth it can lag by at most
10 m, and one mission second after depth has stopped changing it is exact. With the game paused it stays as it is
until play resumes; in the debriefing it is always exact.

For legibility, the hatching of unsurveyed areas is every 12 px, three bands lighter than the water beneath, so it is
not confused with the depth contours. Soundings avoid the contour numbers and the period notes (ED, PA), which have a
halo. On the VGA chart the rose around the boat is cyan, with haloed digits, to tell it apart from the soundings; it
moves with the boat, so it can still pass over them.

**Place names** (`disegna_toponimi`; data in `data/motore/teatri/<teatro>.toponimi.toml`, from
`tools/pipeline/toponimi.py`): seas, gulfs, straits, banks, islands, capes, towns and bases, from 7 names (Celtic Sea)
to 42 (Otranto) per theater.
- **Sources**: Natural Earth 1:10m (marine areas, physical regions, populated places; public domain), plus the
  additions by hand in `tools/pipeline/toponimi_aggiunte.yaml`: the period bases (Severomorsk, Gadzhiyevo, Zapadnaya
  Litsa, Rota, Taranto, Tivat…), the minor islands, the straits and banks of dossier 03 §A1-A7. No name later than
  1989.
- **The point** of a marine area is the water point farthest from shore inside the area, on the true seabed; the
  pipeline checks that water names fall at sea and the others on land.
- **By scale**: each name has a rank (1 seas, 3-4 major islands, straits and bases, 5-7 capes, banks and minor towns).
  Above 400 m per pixel names up to rank 4 are drawn, then one more rank for every twofold zoom, all of them below
  25 m per pixel.
- **No overlap**: in rank order, a name that would touch another name, the rose, the scale or the title block is not
  drawn; towns and bases try right, left, above and below their symbol (a dot for a town, an open square for a base).
- **Style**: waters in blue, slanted like the italics of nautical charts, major seas in spaced capitals; land in
  upright black; white halo. The contour font has capitals only: letters it lacks lose their accent (Møn becomes MON).
- The chart's `toponimi` layer, on by default, lets you turn them off.

### 2.6 The uncertain position

The module is `nucleo/navigazione.hpp` (`nucleo/src/navigazione.cpp`; data in `data/motore/navigazione.toml` from
`tools/pipeline/navigazione.py`, dossier 06 §2, §6 and §7.3). It is the same for the player and for the AI, pure and
deterministic from the seed. The mission hooks it up in `missioni/src/missione_navigazione.cpp`.

**How it is turned on.**
- The **realistic navigation** option: N on mission selection, `--navigazione perfetta|realistica` on the command
  line, the “NAVIGATION” row of the sandbox settings (chapter F8). It is a bit in the game code (chapter A1 §2.7). Off
  by default: without it, the position is exact.
- The **GPS “1990+”** option, the user's choice: N cycles through three settings, NAVIGATION: PERFECT, REALISTIC and
  REALISTIC, GPS 1990+; on the command line `--gps` together with `--navigazione realistica`. It adds GPS to the fixes
  (`Missione::usa_gps`) and has its own bit in the game code. Without realistic navigation it has no effect.
- It applies only under the simulation rule (Enhanced): `Missione::usa_navigazione`, before the first step.
- With the option on, the mission can give the key `navigazione = { sigma_iniziale_nm, inerziale_guasto, gps }`: how
  good the starting position is (0.1 nm per axis if absent), the inertial failed from the start, GPS (§2.7). Today it
  is used by the test scene `PROVA_M2_TLAM` (1.5 nm).

**The navigator** (`NavigazioneStimata`):
- a four-state Kalman filter: position error and velocity error per axis (x east, y north). The velocity error is a
  Gauss-Markov process, with the system's correlation time (`correlazione_h`: 72 hours with the inertial, 12 hours on
  dead reckoning);
- the true error is simulated with the same model, from the seed. The filter does not know it: it sees it only through
  fixes. The estimated position is the true one plus the error;
- with the inertial, the intensity of the velocity error is such that after one day the 1σ radial error equals the
  system's drift (table below). On dead reckoning, the rms radial velocity of the error is the theater's unknown
  current (§2.8);
- on top of the drift is the Schuler oscillation: 84.4 minutes, 0.15 nm, in a random direction. The filter does not
  track it, but the ellipse accounts for it;
- above 80° latitude the drift and the oscillation double (`latitudine_polare`, `fattore_polare`), with the inertial
  only;
- with the inertial failed the navigator switches to dead reckoning: the velocity error restarts with the uncertainty
  of the new mode and the estimated drift is zeroed. If the inertial comes back, it returns to the inertial.

The class's system (`CatalogoNavigazione::sistema_di`): first the full name, then stripping suffixes
(`los_angeles_flight3` → `los_angeles`), otherwise the default, dead reckoning with log and gyrocompass.

<!-- generato: sistemi_navigazione -->
| Class | System | Drift (nm per day, 1σ) | Source | Confidence |
|---|---|---|---|---|
| Los Angeles (SSN-688, Flight I) | AN/WSN-1 DMINS | 1.50 | 06 §2.1: GAME ESTIMATE (drift not published) | low |
| Los Angeles (Flight II) | AN/WSN-3 ESGN | 0.50 | 06 §2.1: electrostatic gyro of the Tomahawk-capable 688s, ESTIMATE | low |
| Los Angeles (688I) | AN/WSN-3 ESGN | 0.50 | 06 §2.1: electrostatic gyro of the Tomahawk-capable 688s, ESTIMATE | low |
| Sturgeon (SSN-637) | AN/WSN-1 DMINS | 1.50 | 06 §2.1: GAME ESTIMATE (drift not published) | low |
| Trafalgar (Royal Navy) | SINS Mk 2 | 1.00 | 06 §2.1 [RNSINS]: 1 nm/day class | medium |
| Victor III (Project 671RTM) | Medvedica | 1.75 | 06 §6: ESTIMATE 1.5-2 nm/day | low |
| Akula I (Project 971) | Medvedica | 1.75 | 06 §6: ESTIMATE 1.5-2 nm/day | low |
| Oscar II (Project 949A) | Medvedica | 1.75 | 06 §6: ESTIMATE 1.5-2 nm/day | low |
| Typhoon (Project 941) | Medvedica | 1.75 | 06 §6: ESTIMATE 1.5-2 nm/day | low |
| Alfa (Project 705) | Soz | 3.00 | 06 §6: ESTIMATE 3 nm/day (Alfa) | low |
| Charlie II (Project 670M) | Sigma | 3.00 | 06 §6: ESTIMATE 3 nm/day (Victor I/II, Charlie) | low |
| Kilo (Project 877) | Log and gyrocompass | the unknown current | 06 §2.1: dead reckoning accumulates the unknown current | medium |
| Foxtrot (Project 641) | Log and gyrocompass | the unknown current | 06 §2.1: dead reckoning accumulates the unknown current | medium |
<!-- fine: sistemi_navigazione -->

![Position error without fixes, by navigator](../figure/riferimento/c12_errore.svg)

### 2.7 Fixes

`valuta_punto_nave(definizione, condizioni)` says whether a fix can be taken. If not, it returns the first missing
condition (`MotivoPuntoNave`), in this order: navy, year, option, coverage, depth, speed, mast, wire, sky, night,
coast. If so, it returns the accuracy, the exposure time, whether it emits and whether it needs the mast up. The navy
`nato` covers all the Western navies, `vmf` the Soviet one.

Accuracy at 1σ per axis:

```
σ = σ_min + q · (σ_max − σ_min) + k · σ_v
```

- `σ_min`, `σ_max`: the range in the table (nautical miles);
- `q`: fix quality, from 0 (best) to 1 (worst). In the game sea state and speed degrade it:
  `q = 0.2 + 0.08 · mare + 0.01 · nodi` (`mare`: sea state; `nodi`: knots), between 0 and 1 (**ESTIMATE**). At sea
  state 3 and 5 knots it is 0.49; at sea state 6 and 15 knots 0.83;
- `k`: the extra miles per knot of own-speed uncertainty (`per_kn`, 0.2 for Transit and Parus);
- `σ_v`: the own-speed uncertainty the filter declares (`sigma_velocita_kn`).

An example: a Transit fix with 0.5 knots of speed uncertainty is worth 0.075 + 0.2 × 0.5 = 0.175 nm.

<!-- generato: punti_nave -->
| Fix | Accuracy (nm, 1σ) | Duration (s) | Conditions | Navy, since | Confidence |
|---|---|---|---|---|---|
| Transit (NAVSAT) | 0.05-0.10 + 0.20 per knot of uncertainty | 120 | within 18 m; below 8 kn; mast raised | NATO, 1964 | high |
| GPS | 0.01 | 60 | within 18 m; mast raised; option “gps” | NATO, 1990 | high |
| Loran-C | 0.10-0.25 | 180 | within 18 m; mast raised; theaters: Faroe Islands and the GIUK gap, Strait of Otranto, Kurils and Sea of Okhotsk, Barents Sea, Baltic Sea, Celtic Sea | NATO, 1958 | medium |
| Cajka | 0.10-0.30 | 180 | within 18 m; mast raised; theaters: Barents Sea, Baltic Sea, Kurils and Sea of Okhotsk | VMF, 1970 | low |
| Omega | 2.00-4.00 | 300 | within 60 m; floating wire | NATO, 1971 | high |
| RSDN-20 “Alfa” | 1.35-3.80 | 300 | within 60 m; floating wire | VMF, 1970 | medium |
| Parus (Ciklon-B) | 0.05-0.15 + 0.20 per knot of uncertainty | 120 | within 18 m; below 8 kn; mast raised | VMF, 1974 | low |
| Celestial, by periscope | 1.00-3.00 | 450 | within 18 m; mast raised; clear sky; night or twilight | all, always | medium |
| Radar on the coastline | 0.05-0.20 | 60 | within 18 m; mast raised; transmitting; chart; within 37 km of the coast | all, always | medium |
| Visual on conspicuous landmarks | 0.05-0.10 | 60 | within 18 m; mast raised; chart; within 20 km of the coast | all, always | medium |
| Lighthouse bearings | 0.10-0.30 | 120 | within 18 m; mast raised; night or twilight; chart | all, always | low |
| Bathymetric (contours) | 0.25 of the depth contour spacing | 900 | transmitting; chart | all, always | high |
<!-- fine: punti_nave -->

Special cases:
- **Transit and Parus**: time is divided into windows 100, 60 and 40 minutes long for Transit (110, 70 and 45 for
  Parus) at 40°, 60° and 70° latitude, interpolated between these values. In each window a satellite passes at a random
  instant, and a quarter of the passes are unusable (`scartati` (discarded) = 0.25). The first usable pass is given by
  `prossimo_passaggio_s`, deterministic from the seed;
- **Omega**: the receiver counts lanes (8 nm) from the estimate. If the estimate is off by more than half a lane, the
  fix falls in the wrong lane and the filter believes it;
- **bathymetric**: in the module the accuracy is a quarter of the contour spacing (never below 0.05 nm), three times
  worse along the contour (the ellipse stretches), plus the error of the period chart, which the filter does not know:
  the estimate goes where the chart says. In the game the mission reads its own side's chart at the point where the
  boat believes it is (`condizioni_punto_nave`):
  - the slope over ±1 km gives the contour spacing: one contour every 20 m on the shelf (shallower than 200 m), every
    100 m beyond (**ESTIMATE**), at most 20 nm on a flat bottom;
  - the weak direction is along the contour, perpendicular to the slope;
  - with the period chart the error is the offset of the survey campaign at that point, 1 nm where the chart is
    unsurveyed (**ESTIMATE**). The chart-based fixes, radar and visual, carry it too;
- **GPS**: with the game's “1990+” option or with the mission key `navigazione.gps`. With either one the year counts as
  at least 1990, and in the fix menu GPS follows its own conditions (for example “NEEDS THE MAST UP”); without, it stays
  gray with “1990+ OPTION ONLY”;
- **radar and visual**: the coast within 37 km (20 nm) for radar, within 20 km for visual. The mission measures the
  distance to the first land point of the true seabed, along 16 directions in 2 km steps, out to 60 km;
- **two spaced fixes** also estimate the drift: the correction also updates the estimated velocity error, which the
  navigator then subtracts.

### 2.8 The current, the ellipse and the numbers

**The unknown current.** Without an inertial, or with the inertial failed, the estimate accumulates the current the
navigator does not know: from 0.2 knots in the Baltic to 1 knot at Gibraltar, stronger in straits.

<!-- generato: teatri_navigazione -->
| Theater | Latitude | Unknown current (kn) |
|---|---|---|
| Faroe Islands and the GIUK gap | 62.0° N | 0.4 |
| Barents Sea | 72.0° N | 0.4 |
| Kurils and Sea of Okhotsk | 44.5° N | 0.8 |
| Celtic Sea | 50.0° N | 0.4 |
| Strait of Otranto | 40.5° N | 0.3 |
| Baltic Sea | 56.0° N | 0.2 |
| Strait of Gibraltar | 36.0° N | 1.0 |
<!-- fine: teatri_navigazione -->

**The ellipse** (`NavigazioneStimata::ellisse`) comes from the filter's position covariance, plus the variance of the
Schuler oscillation (A²/2 along its direction) when navigating on the inertial. On the chart it is the 95% region: the
1σ semi-axes multiplied by 2.4477 (`ELLISSE_95`, chi-square with two degrees of freedom). The **declared sigma**
(`sigma_m`) is the expected radial error: the square root of the sum of the squares of the two 1σ semi-axes.
`Missione::ellisse_navigazione` gives it for the player only; `Missione::sigma_navigazione_m` also for AI units with a
navigator (chapter E6 §2.14).

**What it delivers, in numbers** (from the `navigazione:` tests, rerun on October 28, 2026; rms errors over many seeds,
declared sigma in parentheses):

| Case | Result |
|---|---|
| one day without fixes, DMINS in the Faroe Islands | 1.47 nm of true error (1.50) |
| one day without fixes, WSN-3 in the Faroe Islands | 0.50 nm (0.51) |
| one day without fixes, the Alfa's Soz in the Barents Sea | 2.93 nm (3.00) |
| 6 hours on dead reckoning at Kunashir / in the Baltic | 4.45 nm (4.43) / 1.11 nm |
| right after a Transit fix | 0.11 nm rms |
| two Parus fixes 12 hours apart | speed uncertainty from 0.13 to 0.045 knots |
| bathymetric on a chart that is off by 1 nm | error 1.01 nm, declared 0.30 |
| Omega after 3 hours on dead reckoning in the Baltic | wrong lane in 0% of cases |
| Omega after 18 hours on dead reckoning at Gibraltar | wrong lane in 88% of cases |

### 2.9 In the game

`Missione::passo_navigazione`, at every step:
- the player's navigator advances at the boat's latitude. The inertial holds as long as the `inerziale` damage system
  is up (`LimitiBattello::inerziale`: efficiency ≥ 0.5; it also stops with water above 20% of the control room;
  chapter B3) and the mission key does not set it failed. When it is down, the boat navigates by dead reckoning with
  message 474, only for classes that have an inertial; the message comes back if the inertial restarts and then drops
  out again;
- the fix in progress advances (below).

**The `punto_nave` order** (the text is the fix id; `Missione::avvia_punto_nave`):
1. evaluation against the true conditions (`condizioni_punto_nave`): depth, speed, mast up (with the periscope model
   the periscope head or the antenna; without, the mast bits), floating wire streamed (chapter C11), clear sky (cloud
   up to 3 oktas, chapter E7), night or twilight (sunlight below 0.2, chapter E8), distance from the coast;
2. if it cannot be done, message 472. A satellite fix, however, can be ordered even without the mast, too deep or too
   fast: what counts is the moment of the pass. If the pass is far off, message 471;
3. during the exposure (for a satellite, from the pass) the conditions must hold. If one fails, message 473 and the
   fix is lost;
4. at the end, the filter correction and message 470.

Emissions: the radar fix on the coast turns on the boat's radar for the exposure, if the class has one, and turns it
off again if it was off (chapter C10). The bathymetric fix is an acoustic event as long as the exposure (15 minutes),
which the AI can hear. Every attempt, successful or not, goes into the list `Missione::punti_nave`: type, outcome,
reason, shift of the estimate, sigma before and after.

| Message | Text |
|---|---|
| 470 | Navigator: fix taken, dead reckoning corrected, {COMANDANTE}. |
| 471 | Navigator: waiting for the satellite pass. |
| 472 | Navigator: no fix possible now. |
| 473 | Navigator: fix interrupted. |
| 474 | Navigator: inertial down, navigating by dead reckoning. |

**Who uses the estimate.** `Missione::posizione_stimata` gives the estimate for the player and for AI submarines with a
navigator; for the other units, the true position.
- The chart of the Navigation station (§5).
- The autopilot: it steers toward the waypoint where the player believes it is, so the true destination is offset by
  the error (`Missione::prossimo_punto`).
- Missiles: the launch position of TLAMs and its validity (chapter D3).
- The AI commander of the player's boat in the sandbox (chapter F8): it navigates on the estimate; with the declared
  sigma over 1 nm it comes up to periscope depth at 4 knots, raises the antenna, orders the most accurate fix among
  those that do not emit, and then returns to cruising depth.
- The replay trace: for each unit the estimated position, and for the player the ellipse.

### 2.10 The AI with dead reckoning

`Missione::passo_navigazione_ia`, only with the option on (AI symmetry, `docs/18`):
- each AI submarine has the navigator of its class, with its own seed and the same initial sigma as the player. Ships
  and aircraft do not: their position is exact;
- the navigator advances every 10 s. The AI's inertial fails from damage, by the same rule as the player's
  (`DanniSottomarini`, `Missione::inerziale_ia`): from then on the submarine navigates by dead reckoning;
- when exposed (periscope or antenna up, or no deeper than 18 m), the submarine takes the most accurate fix available
  to its navy, theater and year. Only those that do not emit and do not use the chart: no radar, visual or
  bathymetric. A satellite only if it passes in those 10 s. The fix is immediate, without exposure; only if it is more
  accurate than the current estimate, and at most one every 30 minutes;
- the error enters the contact reports the submarine passes to its side (chapter E6): the reported position and the
  origin shift with its estimate;
- it enters the zones of its script (`in_rettangolo`, `in_cerchio`, `x_maggiore`; `Missione::posizione_per_script`) and
  the destinations of `vai_a` (`Missione::meta_per_navigazione`): the boat goes where it believes the point is, and
  arrives offset by its error.

These stay true, so that an original mission does not become impossible:
- zones and destinations inside the **outcome handlers**: the script functions that produce an outcome (messages
  100-999, 25 and 29) and those that call them (`leggi_gestori_esito`);
- the destination of a `vai_a` whose arrival produces an outcome, and destinations that chase a unit;
- everything, if the script cannot be read.

### 2.11 The bottom picture

Enhanced only, for the player's boat (it needs the acoustics). The boat knows about the bottom what its chart says and
what it has measured, nothing more: the displays and the warnings never read the true seabed. The modules are by the
disassembler session (`nucleo/ecoscandaglio`, `nucleo/ritorni_fondo`, `nucleo/quadro_fondale`), the hookup is
`missioni/src/missione_fondale.cpp`, the displays are `app/vista_fondale`. Almost all values are **GAME ESTIMATE**:
the characteristics of the 688s' fathometer are not public.

**The fathometer** (`[ecoscandagli.fathometer]` in `data/motore/acustica.toml`, by analogy with the surface-ship
AN/UQN-4):
- a 12 kHz ping straight down, in a 30° cone. The echo comes from the nearest bottom point in the cone, and the
  instrument reads it as vertical: the flanks of features are rounded off, narrow peaks show up before you are over
  them, or lower than they really are;
- the error is a sound-speed scale error, fixed for the set (σ 1%, drawn once per boat), plus a noise of 0.2% of the
  range per ping;
- false bottoms: 2% of pings, an echo 5-50 m below the keel (bubbles, fish, a salinity layer). By day (6-18 local
  time), if the deep scattering layer (300-500 m below the surface) lies between the boat and the bottom, it is the
  false bottom. Above 20 knots the wake raises false echoes to 10% of pings, still at 5-50 m. The operator does not
  recognize them;
- two power settings: **full**, to 6,000 m below the keel, 210 dB, heard at 15-20 km; **low**, to 2,000 m, 190 dB,
  5-8 km. With no echo within range the ping reports “no echo”;
- every ping is a pulse for intercept receivers (chapter C7 §2.10; the `fathometer` emission, 10 ms): anyone off to
  the side hears the sidelobe, at −20 dB;
- the program: on command (one ping) or periodic every 1, 2, 5, 10, 15 or 30 minutes (`ProgrammaEcoscandaglio`).

**The BQS-15 on the bottom** (`[bqs15_fondo.*]`): the same sweep that hunts for mines (chapter C7), seen from the
terrain side. With the BQS-15 on, every sweep also returns echoes from the bottom and from walls:
- the bow channel: ±60° in azimuth, from −30° to +45° in elevation, one ray every 7.5°. On each ray the echo is the
  nearest terrain point in the fan;
- range depends on what is illuminated: a wall, or a feature rising toward the boat with a slope over 0.3, is seen at
  3.2 km; grazing bottom at 1.5 km. Self-noise cuts it by 30% at 15 knots and by 60% above 20;
- a ray with no echo reports “nothing out to X”, and clears cells with lower confidence;
- the error is 1° and 5 m. An echo higher than the keel minus 30 m is an **obstacle**;
- the Soviets use the same model with reduced ranges: MG-70 (Victor III, Akula) at 70%, MG-24 (Alfa) at 60%.

**The picture** (`QuadroFondale`) merges chart and measurements on the chart grid (200 m):
- for each cell the chart gives the depth and how far to trust it: 2% of the depth where there is a survey, plus the
  relief that falls between two lines (0.15 × slope × spacing); 25% in the unsurveyed zones (§2.4);
- measurements are merged on top with a scalar Kalman filter. A sounding measures the center of the footprint; over
  the rest of the footprint only “the bottom is at least this deep” holds (the minimum constraint). Along the track a
  ribbon of known cells forms;
- a measurement ages: its σ grows by 20 m per hour, because the boat's position degrades, and the cell slowly returns
  toward the chart;
- the mosaic slides: every measurement is stored with the estimated position at that moment (§2.6). At a fix the
  correction is spread linearly over the measurements taken since the last fix, and the cells are rebuilt (a
  simplified SLAM);
- with perfect navigation the picture sits on the true seabed, and the chart is exact.

**Crew warnings** come only from measurements, every 2 s; each is called once when it becomes true, and again after it
has gone false:

| Message | When |
|---|---|
| 480 “Fathometer: less than a hundred meters under the keel.” | the last sounding gives less than 100 m |
| 481 “… less than thirty meters under the keel, {COMANDANTE}!” | less than 30 m |
| 482 “Fathometer: the bottom is shoaling.” | two recent soundings show the bottom rising |
| 483 “BQS-15: obstacle ahead!” | a BQS-15 obstacle within the reaction time (180 s) at the current speed |
| 484 “BQS-15: too fast for what we can see ahead, Captain.” | speed exceeds the safe speed: the range seen by the BQS-15 covered in 180 s |
| 485 “Fathometer: no bottom echo.” | the ping does not find the bottom; once per stretch |

The picture is saved and reloaded with the game. The Classic does not have it.

### 2.12 The ice canopy on the page and on the chart

Under the ice the boat also measures the canopy above it (`QuadroVolta` in `nucleo/volta_ghiaccio`, by the
disassembler session):
- the upward-looking sounder: a 12° cone, one measurement every 2 s in the mission; smooth ice under 1 m sometimes
  looks like open water;
- the BQS-15 on the keels ahead, out to about 2.5 km;
- a picture in 200 m cells: per cell the deepest draft measured and how many times the cell has looked open; the
  candidate polynyas are the cells seen open, with their age (the pack drifts).

The displays are in `app/vista_fondale` (`disegna_pagina_volta`, `disegna_volta_carta`), in the style of the
repeaters. They draw only the measurements, never the true ice. The user's choice of October 29, 2026: the ice on the
page's three screens, in two bands.

**The bottom page under the ice** (Ctrl+H; it replaces the three bottom screens when the canopy picture has
measurements):
- **the canopy ahead**, in plan view, from 1 km astern to 2.6 km ahead:
  - the BQS-15 sector (±45°, rings at 1 and 2 km, the range at 2.5 km);
  - the measured cells, fuller where thicker;
  - keel returns from the last 5 minutes as ticks, with the draft from 15 m up (one number per area);
  - in red the keels that reach down to the top of the sail minus 10 m;
  - the candidate polynyas of the last hour in a cyan box, with their age and open measurements over those taken (the
    three most recent are labeled);
  - at the top, the picture's warnings (low canopy, canopy descending, keel ahead, safe speed);
- **the thermal-paper trace** of the last 30 minutes (the sounder's history):
  - above, the ice, with blue ticks for open water;
  - below, the bottom from the BQN-17;
  - in green, the keel depth;
- **the bow section**, from 2 km astern to 8 km ahead, along the course:
  - astern, the draft measured by the sounder, filled;
  - ahead, the BQS-15 keels, as ticks, red if they reach the sail minus the margin;
  - dotted where nothing is known;
  - the yellow line of the sail minus 10 m, the depth and the boat with its sail;
  - the bottom as in the existing section.

**The two bands:**
- the ice band, magnified, runs from the surface to the deepest ice or to the sail-minus-margin line, plus 5 m, at
  least 20 m, in steps of 5;
- below it, from the end of the band to the bottom, the scale in multiples of 50 m;
- a dotted line separates the two bands.

**On the chart** the canopy is always visible, under the ice pack, because it is safety information (the main
session's choice of October 29, 2026). Shown:
- the measured cells: thin ice white (under 3.5 m), thick ice gray (under 9 m), keels black, open water cyan;
- the keels below the sail with a red cross and the draft, one per ridge;
- the candidate polynyas of the last hour with a cyan circle and their age;
- the legend, like the weather bulletin's.

**False keel echoes.** Under the ice pack every active ping by the player also returns from the keels of the pack
(`Missione::echi_chiglie_ping` in `missioni/src/missione_ghiaccio.cpp`, by the runtime session):
- the keels deeper than the minimum draft, in the sonar's sector outside the baffles, within range;
- each one is a stationary, silent target with the keel's target strength, evaluated with the sonar equation;
- those with positive excess remain, one per cell (the strongest), with one degree of error in bearing and 1% in
  range;
- the list (`echi_falsi_attivo()`) is rebuilt at every ping.

The displays show them for 10 s after the ping (`SonarEnhanced::echi_falsi`, `disegna_echi_carta` in
`app/vista_fondale`):
- on the chart, at the measured bearing and range: a small black square with a yellow center for the first 5 s, then
  a black dot, measured from the boat's current position;
- on the BTR, a tick at the top of the bearing column; on the Alfa's Enisej, a dot on the edge.

They are real ice echoes: the sonar cannot tell them from a stationary target. To recognize them you need the canopy
page (above) and the chart, where they fall on the measured keels.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Seabed | EMODnet, ETOPO 2022 | high |
| Georeferencing | Vincenty, checked against pyproj | high |
| Grounding damage | game estimate | **ESTIMATE** |
| Period charts: survey campaigns, spacings, errors | dossier 06 §5, `carte_epoca.yaml` | **ESTIMATE** |
| Magnetic declination 1990 | IGRF/WMM at the theater center | **ESTIMATE** (to be checked against WMM 1990) |
| Inertial drifts | dossier 06 §2.1 and §6 | low, almost all ESTIMATE |
| Schuler oscillation (84.4 min, 0.15 nm), doubling above 80° | dossier 06 §2.1 and §7.3 | low, game **ESTIMATE** |
| Velocity-error correlation (72 h on inertial, 12 h on dead reckoning) | `navigazione.toml` | game **ESTIMATE** |
| Fixes | dossier 06 §2.2-2.6, §6 and §7.3 | see table |
| Satellite passes (40-110 min, a quarter unusable) | dossier 06 §2.2 and §6 | **ESTIMATE** (the Transit waits and all of Parus) |
| Unknown current per theater, 0.2-1 knots | dossier 06 §7.3 | **ESTIMATE** |
| Fix quality from sea state and speed (0.2 + 0.08 · mare + 0.01 · nodi) | game choice | **ESTIMATE** |
| Contours every 20 m on the shelf and 100 m beyond; 1 nm of error where the chart is unsurveyed | game choices | **ESTIMATE** |
| AI: one fix every 30 min, AI commander threshold at 1 nm | game choices (code) | — |
| Fathometer: 30° cone, 12 kHz, ranges 6,000/2,000 m, scale 1%, false bottoms 2% | dossier 06 §1.2 and §7.1, AN/UQN-4 by analogy; Bowditch §2608 for the cone | game **ESTIMATE** |
| BQS-15 on the bottom: ranges 3.2/1.5 km, error 1° and 5 m, MG-70 and MG-24 reduced | dossier 06 §1.1 (f 25 kHz, SL 205 dB) and §7.1 | **ESTIMATE** |
| Picture: chart σ 2%/25%, aging 20 m/h, warning thresholds 100/30 m, reaction 180 s | `docs/24` §2.3, `docs/08` §7 | game **ESTIMATE** |

## 4. Classic and Enhanced

The **seabed** and groundings apply in both, with the same damage proportional to the impact (not the original's fixed
40 points) and the original's messages 30 and 9 (`app/partita.cpp` loads the seabed in every game). The **period
chart** and the VGA chart are Enhanced; in the Classic the chart is the 1989 one. The **uncertain position** is
Enhanced only, with the realistic navigation option: in the Classic, and in Enhanced without the option, the boat
always knows where it is, and so does the AI.

## 5. How it shows in the game

Volume 1, chapter 5: the chart, the styles, period chart or true seabed (`[` `]` on mission selection), the unsurveyed
zones, groundings; §5.2 for realistic navigation, the ellipse and fixes.

With realistic navigation, on the chart of the Navigation station (F6; `app/carta.cpp`):
- the chart sits where the player believes he is. Boat, contacts, wakes, bearing lines, splashes and sighted mines
  shift by the error; seabed, waypoints, zones, intelligence and overlay marks stay put;
- around the boat, the 95% ellipse, dashed, in the boat's green;
- in the header “POSITION +-x NM”, with the 95% semi-major axis, and the fix in progress: “TRANSIT IN 34 MIN” while
  waiting for the satellite, then the seconds of exposure left;
- the cursor cross measures bearing and range from the estimated position; the overlay event (E) and the pen of the
  Alfa's Sož plotter sit on the estimated position. On the 960×540 Sozh console the DRIFT lamp comes on when the semi-major axis of
  the 95% ellipse exceeds one mile (Volume 1, §5.1).

**The fix menu** (Ctrl+O, `punto_nave` in `tasti_predefiniti.toml`;
`InterfacciaMissione::disegna_menu_punto_nave`):
- it opens only at the chart; from another station the crew answers with message 262 (“updating image first.”).
  Without realistic navigation the key does nothing;
- it shows your own navy's fixes, at most nine, with the accuracy (“+-0.18 NM”), the duration and “EMITS”;
- in white those possible, in yellow those that emit, in gray those impossible with the reason: “NOT YET IN SERVICE”,
  “1990+ OPTION ONLY”, “OUT OF COVERAGE”, “TOO DEEP”, “TOO FAST”, “NEEDS THE MAST UP”, “NEEDS WIRE”,
  “OVERCAST”, “NEEDS TWILIGHT OR NIGHT”, “COAST TOO FAR”;
- the digit orders the fix and closes the menu; on an impossible fix the menu stays open. Esc closes it.

**After the game.** The debriefing shows the true position. The replay, in the “truth” view, shows the position the
player believed he had, with a line to the true one and the 95% ellipse (chapter F5). The sandbox statistics report
per unit the mean and maximum error of the estimate and the fixes taken and missed (chapter F8).

**The bottom picture** (Ctrl+H, `quadro_fondale`; `InterfacciaMissione::disegna_pagina_fondale`): a page of the
Navigation station, from any station; Ctrl+H or Esc closes it. Everything is from the estimated position and the true
keel:
- top left, the returns-only perspective for 8 km, heir to the original's display: the merged grid ahead of the boat,
  solid where measured and dashed “from chart”, with the BQS-15 returns of the last 5 minutes;
- top right, the BQN-17 strip: depth under the keel over the last 30 minutes, as on a thermal-paper recorder, with
  the false bottoms as the operator sees them, the program, the power and the last reading;
- bottom, the bow section for 10 km: the chart dashed, the measured estimate with its uncertainty band, the returns,
  the keel depth in green and the 30 m margin in yellow dashes;
- the keys: 1 a ping; 2 the next period (on command, 1, 2, 5, 10, 15, 30 minutes, back to on command); 3 full or low
  power; 4 measurements on the chart;
- the panel line: “FATHOMETER”, the period, the power, the last reading under the keel or “NO ECHO”, “CHART SOUNDINGS
  ON/OFF”.

**Measurements on the chart** (4; `disegna_misure_carta`, over the Navigation chart even with the page closed):
- measured cells take the color of the measured depth in the contour ramp, blended toward the chart according to
  confidence: where the measurement agrees with the chart nothing shows, where the chart is wrong it does;
- unmeasured water is stippled in pencil (“from chart”), a different mark from the hatching of the period chart's
  unsurveyed zones;
- the ribbon of soundings in magenta, obstacles as red crosses.

## 6. Calibration and tests

- `test/prove_nucleo.cpp`: “seabed: azimuthal equidistant georeferencing on the WGS84 ellipsoid” (against pyproj);
  “exported theater seabeds”; “theater period charts: same grid, survey mask and quality per side”; “period charts: a
  narrow feature between the lines disappears, fields read from the file”.
- `test/prove_carta_vga.cpp`: chart drawing, the cache, the chart furniture, “VGA chart: soundings in water, on the
  period chart only in the surveyed zones”, “VGA chart: theater place names, by scale, without overlaps or outside the
  area”.
- `test/prove_navigazione.cpp` (`navigazione:`), the module: the catalog and the systems per class; the fix
  conditions; the satellite passes; the drift per system after one day; with the inertial failed, the theater's
  current; a fix brings the estimate and the ellipse back in line (the filter is consistent: the true error stays
  within the declared sigma); two fixes also estimate the drift; the bathymetric fix stretches the ellipse and the
  degraded chart misleads; Omega picks the wrong lane if the estimate is too far off; deterministic from the seed, and
  the mode change. The numbers are in §2.8.
- `test/prove_navigazione_missione.cpp` (`navigazione:`), the mission: “off by default, own position is exact”; “with
  the inertial failed the estimate drifts; GPS brings it back”; “without the option there is no GPS in 1989, and an
  impossible fix has its reason”; “the inertial out of service in the damage model makes the boat navigate by dead
  reckoning, with message 474”; “AI submarines too know where they are only by estimate, and correct it when exposed”
  (a Victor: 477 m of error after 12 hours submerged, 310 m after 3 hours on the surface); “the outcome handlers of the
  originals”; “the AI submarine arrives offset by its error, the objectives stay true”.
- `strumenti/verifica_fondale.cpp` (`verifica_fondale [secondi] [semi]`, by default 3600 s and 5 seeds): the 110
  games without AI collisions.
- The bottom picture: `prove_ecoscandaglio.cpp` (“on a flat bottom it measures within 1%, the sigma says so”, “a
  pinnacle in the footprint shows up before you are over it, rounded off”, “false bottoms, 2% and more in the wake;
  the scattering layer by day”, the ranges of the two power settings and the pulse, the program, the data),
  `prove_ritorni_fondo.cpp` (“a wall at 2.1 km is seen at 10 kn and not at 25”, the grazing bottom, the obstacle and
  the safe speed), `prove_quadro_fondale.cpp` (the ribbon along the track, the fix that slides the mosaic, “warnings
  only from measurements; the San Francisco scenario”, saving), `prove_fondale_missione.cpp` (“the ping on command
  measures the bottom, goes into the picture and the Victor intercepts it”, “warnings come from measurements, not from
  the true bottom”, “no fathometer in the Classic”), `prove_vista_fondale.cpp`.

## 7. Known limits and planned work

- The bottom type exists per theater and per depth band (shelf, slope, deep: `ClimaTeatro::fondo`, **ESTIMATE**), and
  it is used by the acoustics (chapter C2) and by the risks of bottoming. **Planned**: the bottom type from geological
  rasters, point by point.
- Names are in Italian on both charts; the Soviet one does not yet have names transliterated from Russian.
- The magnetic declination is one per theater; it does not vary within the theater.
- Fix quality responds to sea state and speed, not to the distance from the station or the altitude of the stars.
- The GPS “1990+” option applies to the player: the AI navigator has GPS only with the mission key `navigazione.gps`.
- The AI navigator takes its fix without exposure and only among the fixes that do not emit. AI ships and aircraft
  always know where they are. The replay shows only the player's ellipse.
- The Schuler oscillation has a fixed direction per boat, chosen from the seed.
- The bottom picture is the player's only: the AI pilot and the AI commander read depth from the true seabed (§2.3),
  and AI submarines do not use the fathometer. The upward-looking sounder and the ice canopy are there (§2.12, and
  chapter E11 for the true ice field); under the canopy the AI goes deeper than the keels measured ahead. Under the ice
  pack no fix that needs an antenna (radio, satellite, Loran) can be taken; those that need none remain, such as the
  comparison with the bottom (`batimetrico`).

## 8. References

- Code: `nucleo/fondale.hpp`, `nucleo/rotte.hpp`, `grafica/carta_vga.hpp`, `app/carta.cpp`,
  `missioni/src/missione.cpp` (pilot, groundings, `prossimo_punto`, `posizione_per_script` in the script functions),
  `strumenti/verifica_fondale.cpp`.
- Bottom picture: `nucleo/ecoscandaglio.hpp`, `nucleo/ritorni_fondo.hpp`, `nucleo/quadro_fondale.hpp` (and the
  `.cpp` files), `missioni/src/missione_fondale.cpp`, `app/vista_fondale.{hpp,cpp}`, `app/interfaccia.cpp`
  (`disegna_pagina_fondale`); the data in `data/motore/acustica.toml` (`tools/pipeline/acustica.py`); `docs/24` §2-4,
  `docs/08` §3-4 and §7, dossier `docs/ricerca/06` §1.1-1.2 and §7.1-7.2.
- Uncertain position: `nucleo/navigazione.hpp` and `nucleo/src/navigazione.cpp` (`CatalogoNavigazione`,
  `valuta_punto_nave`, `prossimo_passaggio_s`, `NavigazioneStimata`); `missioni/src/missione_navigazione.cpp`
  (`navigazione_enhanced`, `passo_navigazione`, `passo_navigazione_ia`, `avvia_punto_nave`, `condizioni_punto_nave`,
  `leggi_gestori_esito`, `meta_per_navigazione`); `missioni/src/missione_forze.cpp` (the contact reports);
  `missioni/src/comandante_ia.cpp`; `missioni/src/danni_sottomarini.cpp` (`inerziale_giocatore`,
  `inerziale_ia`); `app/interfaccia.cpp` (the fix menu), `app/replay.cpp`, `app/main.cpp` (`--navigazione`,
  `--gps`), `app/scelta_missione.cpp` (N).
- Data: `data/motore/teatri/` (also `<teatro>.toponimi.toml`), `data/motore/navigazione.toml`,
  `data/motore/testi/messaggi_bordo.tsv` (470-474), `data/motore/tasti_predefiniti.toml`; generators
  `tools/pipeline/carta_epoca.py`, `navigazione.py`, `toponimi.py` (with `toponimi_aggiunte.yaml` and the raw Natural
  Earth data in `tools/toponimi/grezzi`).
- Project: `docs/08_fondali_e_navigazione.md` (§6 for navigation), `engine/README.md` (“Navigazione e posizione
  propria incerta”), `docs/18_interazioni_ia.md` (AI symmetry).
- Research: dossier 06 (seabeds and navigation), dossier 03 (theaters).
- Volume 1: `1_uso/05_carta_e_tma.md` §5.2. Volume 2: chapters B3, C2, C10, C11, C13, D3, E6, E7, E8, F5, F8.
