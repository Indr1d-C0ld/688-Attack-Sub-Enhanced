# E1. Explosions

*Author: kit. Review of 28/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

An underwater explosion is the most spectacular event in the game: the water column of a torpedo under the keel, the
plumes of depth charges, the hump of water from a deep charge. This chapter explains how the sizes, timings and shapes
of what you see come from the charge and the depth, using the formulas of the literature on underwater explosions. The
damage the explosion does is in chapters B3 (submarines) and E2 (ships); the sounds in chapter C8.

## 2. The model

The code for the numbers is `nucleo/fenomeni.hpp` (`fenomeno_subacqueo`, `fenomeno_aereo`, smoke and flames); the
staging is `grafica/effetti.hpp` (`Effetti::esplosione_subacquea`, `esplosione_aerea`), with particles in the 3D world
sorted by distance together with the ships.

`W` is the charge in kg of TNT equivalent (mass times relative effectiveness, dossier 07 §1.5), `d` the depth of the
charge in meters.

### 2.1 The bubble

```
Z     = d + 10                      (depth plus the atmosphere, in meters of water)
A_max = 3.50 · W^(1/3) / Z^(1/3)    (maximum bubble radius, m)
T₁    = 2.11 · W^(1/3) / Z^(5/6)    (first period, s; Willis formula)
T₂    = 0.74 T₁,  T₃ = 0.63 T₁      (subsequent periods)
```

The **regime** of what reaches the surface depends on `d / A_max`:

| d / A_max | Regime | What you see |
|---|---|---|
| below 1 | blowout | the bubble breaks through at once: a hollow column, with the dark crown of the gases on top |
| 1-1.5 | jet | a thin, tall jet with a skirt of spray at its base |
| 1.5-3 | plumes | the dome, then 2 to 5 white plumes, slanted, at the bubble pulse |
| 3-5 | low dome | a low dome, a small plume, the slick patch |
| over 5 | deep | a small dome or just a hump, then the slick patch |

### 2.2 At the surface

- **Dark ring** (slick): the shock wave reaches the surface and races outward as a dark ring,
  `r(t) = sqrt((1500 t)² − d²)`, out to `R = 18 · W^(1/3)` m (where the shock at the surface drops below about
  2 MPa), in less than 0.3 s.
- **Spray dome** (Kolsky), for `0.23 < W^(1/3)/d`:
  ```
  v₀ = 86 · min(W^(1/3)/d, 3.1) − 6.6      (m/s)
  H  = 0.45 · v₀² / 2g
  ```
  at most half as tall as the plume, which punches through it; the radius is `max(1.25 d, A_max)`, that is, a diameter
  of about 2-3 times the depth. It rises to its apex in `2H / v₀`. For charges below 5 kg with no plume the dome does
  not exceed `6 · W^(1/3)` m (**ESTIMATE**).
- **Plumes** (Swisdak's table, `y = d / W^(1/4)`, up to `y = 9` and for `W ≥ 5 kg`): maximum height and radius per
  `W^(1/3)`, interpolated in the table; they come out at the bubble pulse (`T₁`) and rise in `0.8 · sqrt(2H/g)`.
  Beyond `y = 9`, or below 5 kg, a hump remains: `H = 0.8 · W^(1/3) · sqrt(9/y)` m, nothing below half a meter.
- **Shape of the jets** (`grafica/src/effetti.cpp`), by regime:
  - blowout: a hollow column (Milligan and Young) slanted up to 6°, with the gas crown;
  - jet: a thin jet slanted up to 5°, with the spray skirt a third as tall;
  - plumes: 2 to 5 jets punching through the dome, slanted up to 15°;
  - low dome and deep: a single wide, low plume.
- **Fallback, base surge and mist**: the water falls back; at the base the ring of spray spreads out (1.5 times the
  plume's radius, in the blowout, jet and plume regimes); the mist hangs in the air for `4 + 0.15 · H` seconds.
- **Foam patch**: radius `max(4 · W^(1/3), 1.2 · R_pennacchio)`, which churns for `60 + 10 · W^(1/3)` s; **mud
  brown** and for `300 + 10 · W^(1/3)` s if the bubble touches the bottom (`fondale − d < 2 A_max`).
- **Pulsations**: in the plume and low-dome regimes, successive heaves at `T₁ + T₂` and `T₁ + T₂ + T₃`, as many as the
  bubble's oscillations before reaching the surface (Swisdak's table, by `d / W^(1/3)`) minus one, two at most. Each
  heave is a dome `max(H_cupola, 0.3 H_pennacchio) · 0.37^k` tall.

The seed varies the number, shape and slant of the jets, the heights by ±20% and the radii by ±15%: two identical
explosions never look quite alike (real measurements vary by up to ±50%).

**Examples** (from the formulas, without the seed's variation):

| Charge | W (kg) | d (m) | A_max (m) | T₁ (s) | Regime | Dome (m) | Plume, height × radius (m) | Ring (m) |
|---|---|---|---|---|---|---|---|---|
| Mk 48 under the keel | 544 | 15 | 9.8 | 1.18 | plumes | 37 | 153 × 104 | 147 |
| 533 mm torpedo at 5 m | 300 | 5 | 9.5 | 1.48 | blowout | 116 | 233 × 60 | 120 |
| Mk 46 | 108 | 8 | 6.4 | 0.90 | jet | 46 | 94 × 61 | 86 |
| depth charge at 15 m | 135 | 15 | 6.1 | 0.74 | plumes | 12 | 84 × 61 | 92 |
| depth charge at 50 m | 135 | 50 | 4.6 | 0.36 | deep | – | 3 m hump | 92 |
| Mk 67 mine at 30 m | 150 | 30 | 5.4 | 0.52 | deep | – | 31 × 17 | 96 |

### 2.3 In the air

For a missile warhead or a magazine explosion (`fenomeno_aereo`):

```
fireball          D = 3.5 · W^(1/3) m,   duration 0.2 + 0.08 · W^(1/3) s
fragments         v = 25 · W^(1/6) m/s   (magazine: 32 · W^(1/6))
cloud             H = 10 · W^(1/3) m     (magazine: the mushroom, 45 · W^(1/3))
flash             clamp(W / 2000, 0.25, 1)
```

The flash brightens the palette for a frame or two (`Palette::schiarita`). The fragments are ballistic (25 for a
missile, 80 for a magazine) and end up in the sea with a splash. Example: the 165 kg of an Exocet make a 19 m fireball;
a 10 t magazine a mushroom of almost 1 km.

### 2.4 Flames and smoke

Ship fires (chapter E2) look like this:

- **heat**: `Q = F · 0.5 MW` per m² of compartment burning (**ESTIMATE**: ventilation-limited fire);
- **flame** (Heskestad): `L = 0.235 · (Q/1000)^0.4 − 1.02 · D` m, with D the diameter of the fire. The renderer
  computes it with half the heat on a fire a tenth the size of the compartment, and at least 1 m;
- **smoke** (Briggs, neutral atmosphere): buoyancy flux `F = g · 0.7 Q / (π ρ c_p T)`, with the air at 15 °C; the
  plume rises by `Δh = 1.6 · F^(1/3) · x^(2/3) / u` at a distance x downwind with wind u (at least 1.5 m/s), up to its
  final height, which it reaches at `x_f = 49 F^(5/8)` (below `F = 55`) or `119 F^(2/5)`;
- **smoke color**: black for machinery spaces, side tanks, cargo and aviation fuel; dark gray for magazines; gray for
  the other compartments. At night the flame lights it from below;
- **steam** where the water puts out the fire (compartment more than 15% flooded) and a puff when the fire goes out.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Bubble radius and periods | Willis; Swift and Decius; dossier 07 §1.4 | high |
| Oscillations before the surface, plumes | Swisdak 1978 (tables 12 and ch. 14), dossier 07 §1.4 and §2.4 | high (one illegible figure taken at the midpoint) |
| Dome | Kolsky, dossier 07 §2.3 | medium |
| Dark ring, base surge, foam patch | dossier 07 §2.2 and §2.5 | medium |
| Regimes by d / A_max | dossier 07 §2.1 | medium |
| Fireball, fragments, clouds | dossier 07 §4.3 and §11.2 | **ESTIMATE** |
| Fire heat | literature on fires | **ESTIMATE** |
| Flame and smoke | Heskestad; Briggs | high (the formulas), the heat is an estimate |
| Dome cap below 5 kg | | **ESTIMATE** |

## 4. Classic and Enhanced

The model does not exist in the original. The effects are drawn under both rules: even at the Classic level
`DanniMissione` keeps the physics of the ships hit for the picture, and detonations on submarines still reach the
effects (`app/partita.cpp`). Only who decides the outcomes changes: the scripts in the Classic, the physics in the
Enhanced (chapter E2 §4).

## 5. How it shows in the game

At the periscope (Volume 1, chapters 4 and 7): the explosion at the true point of detonation, at its range, with the
periscope's scale and horizon. Explosions reach the effects by two routes:
- **ships with physics** (chapter E2): every `DanniNave` detonation (torpedo, mine, depth charge, missile, shell,
  magazine) is drawn at the point on the hull where it happened, with its charge. A burst in the air brings down the
  masts within `6 + 2.5 · W^(1/3)` m; one under the keel brings down each mast with probability 1/2;
- **the other hits** (submarines, decoys): an underwater detonation at the depth of the hit, with 135 kg for charges
  and rockets, 544 kg for the Mk 48 and 300 kg for everything else. Surface hits and missiles are not drawn here.

In the debriefing's mini postcards, the snapshot of the world 4 s after the hit, when the column is up; those of the
sinkings are composed scenes, and smoke and column do not come from the simulation (chapter F1 §2.5). Explosions
against our own boat, seen from inside, are a jolt and a sound (B3, C8).

## 6. Calibration and tests

`test/prove_effetti.cpp`:
- `fenomeni:` “Mk 48 under the keel (544 kg at 8 and 12 m)”: radii, periods, regimes, plumes of 180-230 m and
  150-175 m against the figures in dossier 07 §2.6;
- `fenomeni:` “depth charges, rockets and mines”: 135 kg at 15, 30 and 75 m, 25 kg RBU, 600 kg mine on the bottom
  with mud, tiny charges;
- `fenomeni:` “in the air and fires”: Exocet, magazine, Briggs and Heskestad (1 MW over 1 m gives a 2.7 m flame);
- the effects tests (`effetti:`): “sequence of an underwater explosion (Mk 48 at 12 m)”, “deep charge, hump
  and foam patch only; seed determinism”, “ship hit by a missile, flames and smoke column downwind”, “rendering, sea
  boundary, emissive fire and smoke lit at night”, and `danni:` “the bubble under the keel lifts the ship and hogs
  it”.

Check images with `--scoppio KG,PROF,DIST,RIL[,FONDALE]` and `--aerea KG,QUOTA,DIST,RIL[,deposito]`.

## 7. Known limits and planned work

- The formulas are for conventional explosives in open water; an explosion against a hull (contact) is drawn with the
  geometry of the detonation but without the reflection off the hull.
- There are no nuclear explosions.
- The columns from gunfire hits have their own staging (chapter E4).
- Detonations on submarines use only three charges (135, 544 and 300 kg): a Mk 46 or an AT-1 is drawn as a 300 kg
  torpedo, even though the damage (chapter B3) counts 108 and 105 kg.
- Detonations under ships are drawn without the water depth: the foam patch never turns to mud.

## 8. References

- Code: `nucleo/fenomeni.hpp`, `nucleo/src/fenomeni.cpp`, `grafica/effetti.hpp`, `grafica/src/effetti.cpp`,
  `app/partita.cpp` (the detonations of the other hits, the debriefing snapshots), `app/main.cpp` (`--scoppio`,
  `--aerea`, the flash on the palette).
- Project: `docs/10_danni_affondamento_esplosioni.md` §5.3-5.6.
- Research: dossier 07 §1.4-1.5, §2, §4.3, §11.
- Volume 1: ch. 4 and 7. Volume 2: chapters B3, C8, E2, E4, E9.
