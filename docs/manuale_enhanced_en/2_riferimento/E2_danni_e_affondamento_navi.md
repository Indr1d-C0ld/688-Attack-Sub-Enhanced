# E2. Ship Damage and Sinking

*Author: kit. Review of 28/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

It decides what happens to a ship that has been hit: how much water comes in and where it goes, how she lists and trims
by the bow, whether the hull girder holds, whether she catches fire and whether the fire reaches the magazines, whether
the crew saves her or abandons her. Out of this physics come the manner and the time of the sinking, the image in the
periscope (the ship drawn in the computed attitude) and the ship's behavior in the mission (she slows down, withdraws,
calls for help). A single physics for mechanics, image and sound.

## 2. The model

The code is in `nucleo/danni.hpp` and `nucleo/src/danni.cpp` (`DanniNave`); the adapter for the missions is
`missioni/src/danni_missione.cpp` (`DanniMissione`). The hull comes from `data/motore/scafi/<classe>.toml`. Time steps:
dynamics 0.1 s, water levels 0.5 s; fires, damage control, bulkheads and girder 1 s.

### 2.1 The hull

- **Sections**: 60 stations along the hull, with the true section of the kit's 3D model including the underwater body
  (`tools/navi/compartimenti.py`), the half-breadth every 0.25 m of height. The displacement used by the physics is that
  of the model's underwater hull, which is within 2% of the published figure.
- **Watertight cells**: from the subdivision of the class (collision bulkhead, compartments, side tanks, machinery
  spaces, magazines, holds or cargo tanks), each with permeability, use, combustible load and, for the magazines, the
  type of ammunition, the explosive (kg of TNT), the propellant and the protection (0-1: armor, bulkheads, sprinklers).
  The tank cells also carry their fuel (fuel oil, diesel, JP-5, avgas, the liquid cargo) in tons. The data per class are
  in `tools/navi/danni_critici.py` (37 classes).
- **Openings**: the bulkheads between adjacent cells, with their leakage (0.002 m² on warships with the watertight doors
  closed, 0.02 on merchant ships) and their failure threshold; the deck openings (0.15 m² on warships, 0.4 on merchant
  ships, none on submarines), which flood when the deck goes under water.
- **Center of gravity**: its height comes from the intact GM of the class.
- **Masses**: per station, 75% in proportion to the immersed volume and 25% spread in equal parts over a stretch
  symmetric about the center of buoyancy.

<!-- generato: scafi_navi -->
| Class | Type | Displacement (t) | Length × beam (m) | GM (m) | Damage control parties | DC quality | Hull girder strength | Watertight cells |
|---|---|---|---|---|---|---|---|---|
| Okean-class AGI (LINZA) | warship | 760 | 50.8 × 8.8 | 0.70 | 1 | 0.50 | 0.60 | 7 |
| Soviet large freezer trawler (BMRT) | merchant ship | 4240 | 94.5 × 15.1 | 0.80 | 1 | 0.50 | 1.00 | 9 |
| Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk) | container ship | 46000 | 230.2 × 27.4 | 1.50 | 2 | 0.50 | 1.00 | 26 |
| Purse seiner | merchant ship | 1860 | 50.0 × 12.5 | 0.80 | 1 | 0.50 | 1.00 | 7 |
| Grisha III (Project 1124M) | warship | 1120 | 71.1 × 9.8 | 0.80 | 2 | 0.80 | 0.80 | 9 |
| Hauk (Norwegian fast attack craft) | warship | 148 | 36.5 × 5.7 | 0.70 | 1 | 1.00 | 0.40 | 7 |
| Iowa (BB-61) | warship | 57500 | 270.4 × 33.0 | 2.80 | 8 | 1.00 | 1.60 | 51 |
| Kara (Project 1134B) | warship | 9700 | 173.2 × 18.6 | 1.30 | 4 | 0.80 | 0.80 | 21 |
| Kidd (DDG-993) | warship | 9574 | 171.7 × 16.8 | 1.40 | 5 | 1.00 | 0.80 | 25 |
| Kirov (Project 1144) | warship | 24300 | 252.0 × 25.0 | 2.00 | 6 | 0.80 | 1.00 | 33 |
| Kitty Hawk (CV-63) | warship | 81800 | 323.6 × 40.8 | 3.00 | 10 | 1.00 | 1.30 | 73 |
| Knox (FF-1052) | warship | 4065 | 134.0 × 14.2 | 1.00 | 4 | 1.00 | 0.80 | 19 |
| Koni (Project 1159) | warship | 1900 | 96.5 × 12.5 | 0.90 | 2 | 0.80 | 0.80 | 10 |
| Krivak II (Project 1135M) | warship | 3900 | 123.5 × 14.0 | 1.00 | 3 | 0.80 | 0.80 | 18 |
| Merchant ship (Ravenstvo, Leninskiy Komsomol type) | merchant ship | 22000 | 169.9 × 21.8 | 0.80 | 2 | 0.50 | 1.00 | 9 |
| Nanuchka I (Project 1234) | warship | 670 | 59.3 × 11.1 | 0.80 | 1 | 0.80 | 0.60 | 7 |
| Oceanographic research ship | merchant ship | 2450 | 75.0 × 14.2 | 0.70 | 1 | 0.50 | 0.60 | 8 |
| Nimitz (CVN-68) | warship | 100000 | 332.8 × 40.8 | 3.00 | 10 | 1.00 | 1.30 | 73 |
| Oslo (F300) | warship | 1745 | 96.6 × 11.1 | 0.90 | 3 | 1.00 | 0.70 | 15 |
| Oliver Hazard Perry (FFG-7) | warship | 4100 | 138.1 × 13.7 | 1.10 | 4 | 1.00 | 0.80 | 21 |
| Distant-water trawler (Atlantic Peace, 1987) | merchant ship | 2000 | 57.0 × 13.0 | 0.80 | 1 | 0.50 | 1.00 | 7 |
| Coastal fishing boat (longliner, gillnetter) | merchant ship | 360 | 30.0 × 7.5 | 0.80 | 1 | 0.50 | 1.00 | 6 |
| Tanker (Sea Isle City, 1981) | tanker | 100000 | 231.8 × 44.0 | 4.00 | 2 | 0.50 | 1.00 | 27 |
| Coastal tanker and chemical tanker | tanker | 12100 | 120.0 × 19.2 | 1.20 | 1 | 0.50 | 1.00 | 19 |
| Bulk carrier | merchant ship | 60000 | 225.0 × 33.8 | 1.00 | 2 | 0.50 | 1.00 | 10 |
| Ocean-going tug | merchant ship | 1800 | 50.0 × 13.5 | 0.90 | 1 | 0.50 | 1.00 | 7 |
| Diesel-electric icebreaker | merchant ship | 15000 | 130.0 × 26.0 | 1.50 | 2 | 0.60 | 1.30 | 11 |
| Sacramento (AOE-1) | warship | 53600 | 241.7 × 32.6 | 2.00 | 6 | 1.00 | 1.00 | 37 |
| Slava (Project 1164) | warship | 11500 | 186.4 × 19.3 | 1.50 | 4 | 0.80 | 0.80 | 24 |
| Spruance (DD-963) | warship | 8040 | 171.7 × 16.8 | 1.40 | 5 | 1.00 | 0.80 | 25 |
| Stockholm (K11) | warship | 372 | 50.0 × 7.0 | 0.80 | 2 | 1.00 | 0.50 | 8 |
| Ticonderoga (CG-47) | warship | 9800 | 172.5 × 16.8 | 1.30 | 5 | 1.00 | 0.80 | 25 |
| Ro-ro passenger ferry | merchant ship | 14000 | 150.0 × 24.0 | 1.20 | 2 | 0.50 | 0.90 | 11 |
| Type 22 Broadsword (Batch 1) | warship | 4400 | 131.2 × 14.8 | 1.10 | 4 | 1.00 | 0.80 | 21 |
| Type 22 Boxer (Batch 2) | warship | 4800 | 146.5 × 14.7 | 1.10 | 4 | 1.00 | 0.80 | 20 |
| Udaloy (Project 1155) | warship | 7620 | 163.5 × 18.9 | 1.30 | 4 | 0.80 | 0.80 | 21 |
| Ugra (Project 1886) | warship | 9650 | 141.4 × 17.7 | 1.20 | 4 | 0.80 | 0.90 | 19 |
<!-- fine: scafi_navi -->

### 2.2 Hydrostatics and dynamics

The hydrostatics are computed **by stations at any attitude**: each section is cut by the plane of the sea, even with
the ship on her beam ends, capsized or vertical. For each station we get the immersed area and its centroid, hence the
buoyancy and its moment.

**Shipped water** is a weight whose free surface stays horizontal in the world frame: it shifts with the heel, so the
free surfaces take away stability on their own, with no separate corrections. The water levels of each cell are found
from the volume by the false-position method (regula falsi, Illinois variant), starting from the previous level.

The **dynamics** have three degrees of freedom (heave, roll, pitch), with added masses and damping: `ζ = 0.6` for heave
and pitch, `0.15` for roll; moments of inertia `M (0.4 B)² · 1.2` and `M (0.27 L)² · 1.3`; in heave the added mass
equals the ship's mass. The damping comes from the natural frequencies of the intact ship. A body is **sunk** when even
its highest point is 2 m below the surface.

### 2.3 The flows

```
Q = C_d · A · sqrt(2 g Δh),   C_d = 0.6
```

through holes, bulkhead leakage, ruptured or collapsed bulkheads, deck openings. `Δh` is the difference between the
water levels (or between the sea and the cell) at the height of the opening.

**Transverse bulkheads collapse** when the difference in level exceeds their threshold: the depth of the hull on
warships, 80% of it on merchant ships, ±20% per bulkhead (**ESTIMATE**). From that moment the gap is at least 3 m².

### 2.4 The explosions

`DanniNave::colpo(Esplosione)`: type (torpedo, mine, missile, bomb, magazine, shell), point in the hull, charge in TNT,
contact or not.

**Underwater.** The bubble has radius `A_max = 3.5 · W^(1/3) / (d + 10)^(1/3)` (chapter E1).
- **Hole**: on contact, of diameter `D = 1.25 · W^(1/3)`; at a smaller standoff `s`, `D · max(0.3, 1 − s/A_max)`, and
  none beyond the bubble radius. The hole is split among the cells it crosses.
- **Bulkheads**: the transverse ones inside the hole are ruptured (a quarter of the area); doors and passages within
  1.5 D are distorted (0.1 m²); from 64 kg up, the inner bulkhead of the side tank that was hit is driven in toward the
  centerline.
- **Magazines and machinery spaces** in the hole: the magazine detonates with `10% · S · (1 − protection)`, with the
  sensitivity S of §2.6; machinery spaces and side tanks catch fire with 30%.
- **The bubble under the keel** (no contact, within `1.5 A_max`) lifts the ship (up to 3 m/s,
  `15 · W^(1/3) / (s + 5)`) and then drops her: the **whipping**, hogging and sagging, with amplitude
  `min(0.4 A_max, 5 m) · (1 − s / 1.5 A_max)` (for drawing only).
- **Keel break** (charge within `1.5 A_max` under the keel, in the middle half of the ship):

  | Ship | Probability |
  |---|---|
  | shorter than 130 m | `min(1, W/150)` |
  | between 130 and 200 m | `0.7 · min(1, W/400)` |
  | over 200 m or 20,000 t | `0.08 · min(1, W/400)` |

  A ship over 20,000 t falls in the third row even if she is short. If she does not break, the girder loses 40% of its
  strength. Beyond 30% of the length from amidships, from 150 kg up, the bow or the stern can be blown off with
  probability `0.5 · min(1, W / (0.03 · displacement in t))`.

**Above the waterline** (missiles, shells):
- hole in the side of area `(0.7 · W^(1/3))²` for the missile, `(0.35 · W^(1/3))²` for the shell (0.1 m² with the
  76 mm, 0.3 with the 5");
- fire in the compartment where the burst occurs (intensity 0.6): missile 80% below 5,000 t and 50% above (the residual
  fuel); shell 12% and 5%. The crude in the tanker's cargo tanks catches fire with 30% of the missiles (dossier 07
  §5.3: 20-40%). In JP-5 or avgas tanks the probability is one and a half times as high and the fire starts at 0.8;
- magazine: the missile detonates it with `4% · S`, the shell with `4% · S · min(1, W/25 kg)` (0.1% with the 76 mm, 4%
  with the 16", at S = 1), with the sensitivity S of the contents (§2.6), always times `(1 − protection)`;
- fires above deck (hangar, launchers): always with the missile, 10% with the shell. Launchers with the missiles on
  deck (the zone has its own charge) blow up with the same probabilities as a magazine, without protection.

**A single hole does not sink a well-subdivided ship.** The water fills the compartment that was hit and stops at the
bulkheads; the ship grows heavier and lists a little. Small holes (up to 1 m²) are plugged by damage control. The
engine tests confirm it: a Perry, a Kara, a merchant ship and a tanker, with a hole in the side amidships from 0.25 to
32 m², stay afloat for six hours. The same holds in the real cases of dossier 07 (§2):
- *Stark* (1987): two Exocets above the waterline, a hole of about 3 × 4.6 m and severe fires, saved;
- *Samuel B. Roberts* (1988): a mine under the engine room, a 4.5-7 m hole and a broken keel, saved after five hours of
  fighting, with power restored.

A ship sinks when the holes open up several compartments, when the girder breaks, or when fire and loss of power stop
the pumps.

![A Perry broken by a Mk 48 under the keel](../figure/e2_perry_mk48.png)

*A Perry and a Mk 48 under the keel, through the periscope (`melchior688 --colpo siluro_chiglia --bersaglio perry`,
seed 2). After 1 s the water column; at 40 s the ship is broken in two; at 200 s the bow goes down (on the left another
ship of the scene); at 460 s the stern remains, standing on end, and sinks at about half an hour.*

### 2.5 The hull girder

The bending moment is computed station by station with the inertia loads (d'Alembert): a ship taking on water is not in
equilibrium, and the heave and pitch acceleration distributed over the masses cancels shear and moment at the ends. The
strength comes from the minimum rule section modulus (IACS):

```
M_res = 300·10⁶ · C_n · L² · B · (C_b + 0.7) · 10⁻⁶ · k_classe   [N·m]
C_n = 0.0412 L + 4           (L < 90 m)
C_n = 10.75 − ((300 − L)/100)^1.5   (90-300 m)
C_n = 10.75                  (over 300 m)
```

with `C_b` the block coefficient (between 0.35 and 0.9) and `k_classe` the girder strength of the class (table above).
Beyond `M_res` the ship breaks at the worst station. At most three pieces, and only pieces at least 30% of the ship's
length break again. Each piece then goes on by itself:
- the section at the break is open to the sea (0.8 of the section of each cell that was cut);
- the bulkheads within 25% of the length from the break are ruptured (2 m²), the others leak (0.05 m²);
- the bottom is open within 15% of the length (3 m² per cell); hatches and air intakes are torn away (0.6 m²);
- the pieces drift apart slowly (0.15 m/s, damped out in a minute); a piece of fewer than 5 stations sinks at once.

A broken ship is doomed: the crew abandons her.

### 2.6 Fires

Per compartment and per zone above deck, as in the boat (chapter B3), but without oxygen: `dF/dt = (ln 2 / 120) · F
(1 − F)` as long as there is fuel, then it drops by 0.01/s; above 40% water the compartment goes out. The combustible
load, in seconds of full fire:
- machinery spaces 3,600, magazine 1,500, side tanks 600, other compartments 1,800, submarine ballast tanks 0;
- holds 7,200, tanker cargo tanks 40,000;
- zones above deck: hangar with aviation fuel 3,000, launchers 1,200;
- the fuel in the compartment is added: 20 s per ton of fuel oil or diesel, 30 of JP-5 or avgas, 10 for the vehicles in
  the garage, at most 20,000 s; the liquid cargo of tankers and replenishment ships counts 40,000 s, like the cargo tanks.

Above 0.6 the fire spreads to adjacent compartments that have fuel and less than 40% water, with probability
`weight/400` per second (it starts at 0.1). The weight depends on the receiving compartment (`peso_propagazione`,
**ESTIMATE**):

| Receiving compartment | Weight |
|---|---|
| garage with vehicles | 4 |
| JP-5, avgas, light products | 3 |
| magazine | 2 · (1 − protection): 2 without protection, 0.3 with the Iowa's armored magazine |
| other fuel, machinery spaces | 1.5 |
| ordinary compartment | 1 |
| side tank without fuel | 0.5 |

Fire also travels vertically, between the compartment and the zone above deck that covers it: downward with the weight
of the compartment, upward with `3/400` toward the hangar and `1/400` toward the launchers. Compartments are blackened
within a quarter of an hour (for drawing).

**Magazines**: with the fire above 0.2, emergency flooding starts, 120 s divided by the damage control quality, twice as
long by hand without power; at the end the magazine is 80% full and the fire is out. The pumps leave it flooded; the
water goes down only through bulkhead leakage (0.03 m³/s on the Perry). Meanwhile, with the fire above 0.5, the risk of
detonation is `0.006 · S · F · (1 − protection)` per minute (about 30% in an hour at full fire, without protection and
with S = 1), twice that with an adjacent compartment above 0.6 heating it from outside. The sensitivity S
(`sensibilita_deposito`, **ESTIMATE** within the 2-5% per hit range of dossier 07) depends on the contents: missiles and
rockets 1.25, shells 1, torpedoes 0.75, bombs 0.5; in mixed magazines the most sensitive one decides. A blast is one
compartment only: the chain between magazines is carried by the fire. A magazine that detonates counts as its explosive
plus 0.3 kg of TNT per kg of propellant, at most 30,000 kg; without data, the old estimate
`clamp(0.5 · displacement in t, 500, 30000)` kg:
- hole in the bottom of diameter `1.25 · W^(1/3)`;
- bulkheads within one diameter ruptured, fire at 0.6 in the compartments within two diameters;
- the break depends on the blast per ton of displacement, `r = W / t`. From 2 kg/t up the ship blows up and vanishes: she
  goes down at once and the mushroom cloud remains. This is the case of Hauk, Stockholm and Nanuchka with missiles on
  deck. Below 2 kg/t she breaks at the magazine with probability `(r − 0.1) / 0.6`, between 0 and 1: a frigate almost
  always, Nimitz and Kitty Hawk rarely. Otherwise she stays whole, with the hole and the fire. All these thresholds are
  ESTIMATES.

**Deck launchers** burning above 0.5 run the same risk, `0.006 · F` per minute, without flooding: the missiles go up
only once, above the deck, with full fire in the zone. The hull below does not open, but the compartment under the blast
catches fire at 0.6.

**Burning cargo spills into the sea**: from a hole below the waterline in a burning cargo tank (tankers, replenishment
ships) the cargo burns on the sea around the hole, in a patch of 20-40 m. If the ship sinks with cargo that had been
burning, the patch stays on fire for half an hour (ESTIMATE). These are graphic effects: the ship's physics do not
change.

**The tanker in ballast** (dossier 07 §5.3): the mission can declare the cargo tanks empty with the unit key
`cisterne` (F7): `zavorra`, or `zavorra_inerte` with inert gas. Without the key they are loaded, and so are the
tankers of the traffic and of the Quick Missions. In ballast the vapors explode with 30% of the hits in the cargo zone,
center and wing tanks (the dossier gives 20-40%), with 5% if inert gas is present, a single draw per hit; with shells
the probability scales with the charge, up to 25 kg, as for magazines (ESTIMATE). The blast counts three times the
warhead: it tears open the bottom and opens the bulkheads around it, and the ship breaks one time in three (ESTIMATE: of
the three tankers of December 1969, one sank). The empty tanks hold only residues, 10 minutes of full fire (ESTIMATE),
and do not spill burning crude.

**Fire on deck goes down**: a zone above deck (hangar, launchers) burning above 0.6 ignites the compartments beneath it
that have fuel and less than 40% water, with probability `1/400` per second, as between adjacent compartments.
A **hangar** burning above 0.5 marks the helicopter as lost (`ZonaIncendio::elicottero_perso`) and the ship launches no
more of them (`Missione::perdi_elicottero`): the one in the air returns aboard and does not take off again.

**The submarine on the surface** also carries into the ship physics the missile containers between the two hulls (Oscar
II, Charlie II): they are zones like the deck launchers, with their own charge (chapter B3 §2.4).

**Power** is lost if all the machinery spaces are half flooded or burning above 0.7: the fixed pumps stop, the teams
drop to 70% and fight fire at 40% of the rate (§2.7).

### 2.7 Damage control

Repair parties: those of the class, 70% without power, none after abandoning ship. In order:

1. **plug** the holes below the sea up to 1 m²: 0.002 · q m²/s per party (deck openings cannot be plugged);
2. **extinguish** the compartments and then the zones above deck: 0.0004 · q per second per party (40% without power);
3. **pump**: fixed pumps `0.02 · q` m³/s per 1,000 t with power, plus `0.016 · q` per free party (portable pumps), in the
   cells with no open holes below the sea, except the magazine flooded against the fire;
4. **counterflood** (warships with power): between 4° and 30° of list a 0.15 m² valve opens on the emptiest side tank on
   the high side; it closes again when that side is no longer at least 1.5° high.

Each job ties up one party. `q` is the damage control quality of the class.

**Submarines on the surface** (the same model, chapter B3 §2.11): as soon as they take on more than 1 m³ they blow the
intact ballast tanks, at 10 m³/s per tank, with no parties and no power. The hatches are shut: no deck openings, and the
tanks do not leak into the compartments.

**Abandon ship**: list above 25°, trim above 8°, ship broken, or ordered by the mission. From then on nobody works any
more.

### 2.8 In the mission

`DanniMissione` gives its own `DanniNave` to every ship that is hit and has a damage hull, under both rules (§4). The
hits of the hit rule become explosions, at a point of the hull chosen by the seed:

| Hit | Explosion |
|---|---|
| Mk 48 | 544 kg, 3-6 m under the keel, within 15% of the length from amidships |
| the other torpedoes (the Soviet 533 mm ones) | 300 kg on contact against the side, within 30% of the length from amidships |
| influence mine | 150 kg (or the true charge); at the true distance if there is one, otherwise 5-15 m under the keel |
| depth charge, rocket | 135 kg, 8 m under the keel |
| antiship missile | the warhead, 2.5 m above the waterline on the side |
| gun shell (direct hit on hull or superstructure) | the gun's charge, at the point hit, at least 1 m above the waterline |

The missile warhead comes from the weapon (antiship Tomahawk 454 kg, Harpoon 221) or from the launcher's class (Oscar
and Kirov 750, Slava 1,000, Charlie II 500, Western submarines 221), otherwise 500 kg. Shells count only in ship-versus-ship
battles (`artiglieria.fra_navi`, chapter E4); fragments do not open holes.

**Ships without a damage hull**: they lose the original's integrity. A shell takes away `2.6 · W^0.6` points
(**ESTIMATE**: about 6 with the 5", 33 with the 16"); a collision the fraction of chapter E3 §2.5.

**The ship reacts** (simulation rule only):
- maximum speed: stopped without power or abandoned; 5 knots with more than 15% of the displacement in water or over
  15° of list; 12 knots over 5% or 5°;
- **withdrawal** for 20 minutes toward a point 20 km from her attacker, at whatever speed she has left;
- **rescue**: after abandon ship, undamaged friendly ships within 20 miles head for the spot at 15 knots at most, for an
  hour;
- **out of action** (“crippled”): without power, broken, with fire above 1.5 in total, more than 5% of the displacement
  in water or more than 8° of list;
- **destroyed for the mission**: when she is doomed or sunk, or when the original's integrity is gone and the ship is
  crippled. The scripts no longer target her;
- sunk: all the bodies below the surface.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Holes (D = 1.25 W^(1/3)), bubble | dossier 07 §1-3 | medium |
| Keel break by length and charge | dossier 07 §3.4 and §11.3, historical cases | medium, calibrated |
| Girder strength (IACS modulus) | IACS rules; class factor | **ESTIMATE** the factor |
| Bulkhead thresholds | | **ESTIMATE**, calibrated on the cases |
| Fires, magazines, power | dossier 07 §4, §11 | **ESTIMATE** the rates |
| Damage control | dossier 02 §9.2 for the order | **ESTIMATE** the rates |
| GM, displacements, dimensions | dossier 01, 3D kit | medium-high |
| Subdivision and permeability per class | public data sheets and plans, indicative SOLAS values | low |
| Missile warheads | dossier 07 §4.1, doc 05 §3.1 | medium |
| Integrity lost by ships without a hull | | **ESTIMATE** |
| Ship breakup heard aboard: 50 kg at 30 m; magazine blast heard from 3 m | game design choice | **ESTIMATE** |

## 4. Classic and Enhanced

The hit rule (whether a shot is a hit) is the original's in both cases. The physics applies only to units of category
“ship” that have a damage hull.
- **Classic rule** (realistic wrecks with the faithful scripts): the original's integrity decides, the image comes from
  the physics. When the scripts consider the ship destroyed, she becomes a motionless wreck, detached from the scripts.
  If the physics has not already doomed her, she receives the “coup de grâce”: holes in the bottom of every compartment,
  1 cm² per ton in all, and the crew abandons her. So she really sinks, in the way the physics chooses. If instead the
  physics sinks her first, the scripts' unit carries on, invisible.
- **Simulation rule** (Enhanced): the physics decides (§2.8); ships do not lose integrity from hits.

## 5. How it shows in the game

- **Through the periscope**: the ship that was hit is drawn from the kit's 3D model in the computed attitude (list,
  trim by the stern, sinkage, broken pieces), with black holes, soot on the blackened compartments, masts falling,
  flames and smoke, steam, spray and the debris after the sinking (chapter E9). The bubble's whipping lifts and hogs the
  hull.
- **On sonar**: the breakup and flooding noises of the ship that was hit.
- **Aboard** (simulation rule): the blast of a magazine or of the missiles on deck is felt through the hull once, at its
  distance and with its kilos; the breakup of the ship as a 50 kg charge at 30 m (**ESTIMATE**).
- **Messages** from sonar and radio about ships hit within 20 miles:
  - 200 breaking-up noises (ship broken, or sinking in one piece);
  - 201 secondary explosion (a magazine);
  - 202 the target has stopped (without power; simulation rule only);
  - 203 listing and taking on water (over 10° of list or 3° of trim);
  - 204 sunk; 205 distress call (abandon ship); 206 enemy units closing the attack position (rescue);
  - 207 fire in the magazine (fire above 0.2) and 208 magazine flooded (emergency flooding completed): intercepted
    radio, simulation rule only, once per ship. If the sea floods the magazine first, there is no 208. As for the other
    messages only the range counts: the antenna does not need to be raised.
- **Debriefing** (Volume 1, ch. 10): sinkings, crippled ships, mini postcards.

Volume 1 covers it in ch. 7 §7.5.

## 6. Calibration and tests

With the tool `prova_danni CLASSE CASO [SEME] [SECONDI]` (`strumenti/prova_danni.cpp`; cases `siluro_chiglia`,
`siluro_fianco`, `siluro_prua`, `siluro_poppa`, `due_siluri`, `missile`, `mina`, `intatta`), 15 classes by 6 cases,
6 hours (the campaign is in `engine/README.md`; the last row comes from the shell test):

| Case | Typical outcome | Dossier 07 |
|---|---|---|
| Mk 48 under the keel, frigates and corvettes | broken; stern down in 3-8 min, bow in 4-9 | stern 0.3-5 min, bow 2-120 (Cheonan, Torrens) |
| one contact torpedo, corvettes | capsized, sunk in 12-21 min | frigates with a severe hole 3-30 min |
| two torpedoes, Perry | capsized in 2 min, sunk in 23 | Royal Oak 13 min, Coventry under 20 |
| two torpedoes, cruisers | sunk in 25 min - 4 hours | Belgrano about an hour |
| one torpedo, destroyers | afloat, severely damaged | |
| Iowa, Nimitz, Sacramento, Kirov | afloat with one or two torpedoes | carriers: 3-4 torpedoes |
| loaded tanker | afloat even with two torpedoes | 11 sunk out of about 451 attacks |
| merchant ship | afloat with one, sunk with two in about 3 hours | 10 minutes - 2 hours |
| 165 kg missile on a warship | fire of 1-2 hours in 5-9 compartments, almost always saved | Stark saved, Sheffield lost |
| 40 rounds of 76 mm on a Kara in two minutes | afloat and not doomed after 20 minutes | dossier 22: many rounds are needed |

Tests in `test/prove_danni.cpp`:
- `danni:` “intact barge in equilibrium”, `danni:` “central compartment flooded (lost buoyancy method)”, `danni:`
  “side tank flooded, list to starboard”: the hydrostatics against hand calculations;
- `danni:` “ships of the dossier”: the Perry in equilibrium, the Mk 48 that breaks her and sinks her in half an hour,
  the torpedo that sinks a Koni in an hour, the Nimitz and the tanker that stay afloat, the missile that sets the Perry
  on fire without sinking her, determinism with the seed;
- `danni:` “submarines surfacing”;
- `danni:` “gun shells above the waterline (G3, ship versus ship)”: the 5" hole, fewer fires than the missile, the Kara
  under 40 rounds of 76 mm.

And in `test/prove_effetti.cpp`: `danni:` “the bubble under the keel lifts the ship and hogs her”, `deformazioni:`
“black hole, soot, fallen mast and hogging on the model”. In `test/prove_danni_missione.cpp`, with the real interface
and a mixer with no device: `a bordo:` “a ship's magazine blast is heard once, and not after a reconstruction”. The breakup heard aboard has no automated test.

## 7. Known limits and planned work

- Superstructures give no buoyancy.
- No horizontal motion, except the separation of the broken pieces.
- Firefighting water does not accumulate.
- The tanker in ballast has the mass, draft and permeability of the loaded ship: only the vapors and the missing crude
  change. There is no high freeboard of the empty ship.
- Girder strength and bulkhead thresholds are estimates calibrated on the cases: for warships there are no public data.
- Ship fires have no oxygen: a closed compartment burns as long as it has fuel.
- The point of the hit is chosen by the seed, not by the geometry of the weapon: the mission only knows that the shot is
  a hit (except for mines with the true distance and for shells).
- Ships do not collide with each other (chapter E3).
- A ship's magazine does not go down when she fires: even if she has shot everything, it blows up with the full load.
  Live loads exist only for submarines (chapter B3).
- The hull has no decks: fire passes between compartments lengthwise and athwartships and rises to the zone above deck,
  not from deck to deck.

## 8. References

- Code: `nucleo/danni.hpp`, `nucleo/src/danni.cpp`, `nucleo/scafo.hpp`, `missioni/danni_missione.hpp`,
  `missioni/src/danni_missione.cpp` (`colpisci`, `reazioni`, `menomata`, the coup de grâce),
  `strumenti/prova_danni.cpp`.
- Data: `data/motore/scafi/<classe>.toml` (from `tools/navi/compartimenti.py`), `data/motore/testi/messaggi_bordo.tsv`.
- Design: `docs/10_danni_affondamento_esplosioni.md` §2-§5 and §7; `engine/README.md`, section “Danni nelle missioni”
  (damage in the missions).
- Research: dossier 07 (all of it), dossier 02 §9.2, dossier 22 for gunnery.
- Volume 1: ch. 7 §7.5. Volume 2: chapters B3, E1, E3, E4, E9.
