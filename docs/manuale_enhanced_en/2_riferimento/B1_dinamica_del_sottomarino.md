# B1. Submarine dynamics

*Author: kit session, for the runtime session. Review of 27/10/2026. Status: reviewed (runtime session, 27/10/2026), editor: kit.*

## 1. What it is for

It decides how the boat moves when the captain gives an order. In the Enhanced the rudder is a rudder angle, the
engine order telegraph asks the propeller for revolutions, and depth is changed by pitching the hull. The boat answers
with its mass: it takes almost two minutes to go from stopped to 20 knots, turns on a circle a few lengths across,
slows down in the turn. The planes control the boat only when it has way on: stopped, the boat does not hold depth,
and if it has water aboard it sinks. Speed also tells when the propeller starts to cavitate, that is, to be heard from
far away: the deeper you go, the more revolutions you can make quietly. The same model moves the AI submarines.

## 2. The model

The code is in `nucleo/dinamica_sottomarino.hpp` and `nucleo/src/dinamica_sottomarino.cpp` (`DinamicaSottomarino`,
`ComandiSottomarino`, `parametri_sottomarino`). In the mission it is wired in by `Missione::dinamica_sottomarini` and
`Missione::muovi_con_dinamica` (`missioni/src/missione.cpp`); the player's orders are translated by
`StazioniMissione::consegna_dinamica` (`missioni/src/stazioni_missione.cpp`).

The model has three degrees of freedom. They are integrated by `Missione::navigazione` at the mission step: the
fixed mission step (1/9 s, chapter A1), split into substeps of at most 1/9 s (`PASSO_S`) when the engine advances
by more.
- surge along the axis;
- yaw, that is the rotation about the vertical;
- pitch, with the depth that follows from it.

There is no roll and no sideslip. Inside the model speeds are in m/s and angles in degrees. Course is in compass
degrees, positive to starboard. Depth is in meters, positive downward. Pitch is positive bow up.

### 2.1 The parameters of a class

`parametri_sottomarino(classe)` combines three sources:
- length, beam and maximum speed from `data/motore/classi.toml`;
- the submerged displacement from the kit hull (`data/motore/scafi/<classe>.toml`, section `[sottomarino]`);
- shaft power, tactical diameter and cavitation threshold from a table in the code (`TABELLA`).

| Class | Submerged Δ (t) | Vmax (kn) | Power (shp) | Tactical diameter (L) | Cavitation at depth 0 (kn) |
|---|---|---|---|---|---|
| Los Angeles | 6927 | 32 | 30,000 | 5.0 | 5.0 |
| Sturgeon | 4714 | 26 | 15,000 | 5.0 | 4.5 |
| Trafalgar | 5250 | 32 | not published | 5.0 | 5.5 |
| Alfa | 3180 | 41 | 40,000 | 3.0 | 4.0 |
| Victor III | 7250 | 30 | 31,000 | 5.0 | 4.5 |
| Akula | 12770 | 33 | 43,000 | 5.0 | 5.5 |
| Oscar | 19400 | 32 | 98,000 | 6.0 | 4.0 |
| Charlie II | 5300 | 24 | 15,000 | 5.0 | 3.5 |
| Typhoon | 48000 | 27 | 100,000 | 6.0 | 4.0 |
| Kilo | 3075 | 17 | 5,500 | 4.5 | 3.5 |
| Foxtrot | 2515 | 16 | 5,400 | 5.0 | 3.0 |

*Source: power, tactical diameter and cavitation from `nucleo/src/dinamica_sottomarino.cpp`, `TABELLA`; displacement
from the kit hulls and maximum speed from `classi.toml`, which take precedence over the table. The code table gives
different values only where the data replace them: Trafalgar 5300 t, Charlie II 5500 t, Typhoon 26 knots, Kilo 20,
Foxtrot 15.*

- **Missing power** (Trafalgar and the classes not in the table): the 688's power scaled by the Admiralty
  coefficient, that is with displacement to the 2/3 power and speed cubed. For the Trafalgar this gives about
  18,600 kW.
- **Class not in the table**: displacement and speed of the 688, tactical diameter 5 lengths, cavitation at 4.5 knots.
- **Distance between center of buoyancy and center of gravity** (`bg_m`): 0.5 m for all classes.
- **Plan area** for vertical motion: 0.8 L B, with L and B from the class.

The cavitation thresholds are the same as in the acoustic signatures (`data/motore/acustica.toml`,
`v_cavitazione_kn`, chapter C4), so the noise and the warning say the same thing.

### 2.2 Surge: thrust and drag

```
T = c Vmax² n|n|            (astern × 0.7)
D = c u|u| (1 + 1.5 (β/35)²)
du/dt = (T − D) / m
c = 0.7 P / Vmax³           m = 1.1 Δ
```

- `n`: revolutions, as a fraction of maximum revolutions, from −0.5 (back full) to 1.
- `u`: speed through the water (m/s). `Vmax`: the class's maximum speed (m/s).
- `β`: the rudder angle (degrees). With full rudder the drag increases by one and a half times.
- `P`: shaft power (W). 70% becomes useful thrust (`RENDIMENTO`).
- `Δ`: submerged displacement (kg). The extra 10% is the entrained water mass (`MASSA_AGGIUNTA`).

At constant revolutions and rudder amidships the steady speed is `n Vmax`: the telegraph orders a speed and the turbine
gets you there. Revolutions, however, do not change at once: they chase the order at 0.05 per second (`RATEO_GIRI`),
so from stop to full power takes 20 s.

Damage affects the revolutions. `LimitiBattello::velocita` is the fraction of maximum speed that engines and
propulsion allow, the lower of the two efficiencies; after a SCRAM it is at most 0.15 (chapter B3). In the code the
revolutions order is capped at this fraction, not scaled: with the engines at 60%, an order for half revolutions gives
its own steady speed, and an order for full revolutions stops at 60%. The same limit applies astern. For the player,
an order beyond the limit is already rejected (§2.7).

**Example** (computed with the code's formulas). On the 688 `c` is about 3,510 N s²/m² and `m` about 7,620 t. From
stopped, with maximum revolutions, the boat reaches 20 knots in about 110 s. The time constant `m / (c Vmax)` is about
130 s. The Alfa, lighter and more powerful, gets there in about 53 s.

### 2.3 Yaw: the Nomoto model

The rudder is a first-order Nomoto model: the rate of turn chases a steady value with a lag.

```
r_regime = (u / R) (β / 35)           R = D_t L / 2
τ = 1.5 L / max(|u|, 0.5)
dr/dt = (r_regime − r) / τ
```

- `r`: rate of turn (degrees/s, positive to starboard); `r_regime` (steady rate) is its steady value.
- `R`: turning radius with full rudder. `D_t` is the tactical diameter in lengths (table §2.1), `L` the length.
- `τ`: the time constant. The boat takes one and a half of its own lengths to “take” the turn.

The rudder itself moves at 5 degrees per second (`RATEO_BARRA`), up to 35 (`BARRA_MAX`).

With “come to course” (`ComandiSottomarino::rotta`) the helmsman picks the rudder by himself:

```
β = clamp(course error − 8 r, ± barra_max)
```

The `8 r` damping takes rudder off as the head approaches the ordered course, so it does not overshoot. Maximum
rudder is 15° by default; the AI helmsman uses 20.

**Consequences:**
- the turning radius at full rudder does not depend on speed: on the 688 the circle is about 550 m (5 lengths), on the
  Alfa about 245 m (3 lengths);
- with full rudder the drag rises 2.5 times, so the steady speed drops to `n Vmax / √2.5`, that is to about 63%. A 688
  at 20 knots turns at about 12.6 knots. With the 15° of “come to course” the drag rises only 28% and the same 688
  turns at about 17.7 knots;
- with full rudder an Alfa at 30 knots reverses course in about 40 s, a 688 at 15 knots in just under 3 minutes
  (computed).

### 2.4 Pitch, depth and planes authority

The pitch `θ` chases a desired angle. The command is:
- **with an ordered depth**: half a degree of pitch per meter of error, bow up if the boat is too deep, within the
  maximum angle (15° by default, 30° in emergencies, never beyond 30°);
- **with an ordered angle** (order `angolo_immersione`, positive bow down): the angle itself, with the depth changing
  for as long as it lasts.

The pitch chases the desired angle with a time constant of 4 s, within a maximum rate (below). The desired angle,
including the disturbance from damage, does not go beyond ±60°.

The **planes authority** grows with speed:

```
a = min(1, |u| / 8 m/s)
```

With `a` zero (boat stopped, or planes failed) the command has no effect: pitch follows only the moments of the
damaged boat. The maximum rate at which pitch moves is `0.2 + 3 a` degrees per second: 0.2 is the slow hydrostatic
motion of a stopped boat.

The **trim moment** of shipped water, of air in the tanks and of launched weapons (`ForzeIdrostatiche`, chapters B2
and B3) shifts the pitch by as much as the planes do not compensate:

```
M_r = Δ g BG                                   righting moment
M_comp = a² M_r sin 15°                        what the planes compensate
θ_disturbo = asin((|M| − M_comp) / M_r)        with the sign of M, if |M| > M_comp
```

The planes compensate a moment that at full authority (8 m/s, about 15.5 knots) equals 15° of inclination, and that
scales with the square of speed. On the 688 `M_r` is about 34 MN m, and at full authority the planes hold about
8.8 MN m of it. `θ_disturbo` is the disturbance pitch.

The **depth** follows the pitch:

```
dz/dt = −u sin θ + w_peso
w_peso = sign(F) √(|F| / (½ ρ C_d A))          ρ = 1025 kg/m³, C_d = 1, A = 0.8 L B
```

- `F`: net weight of the damaged boat (N), positive if heavy. Zero for an intact boat.
- `w_peso` (weight velocity): the terminal velocity of a body falling flat against the drag of its plan area. It is
  `rateo_verticale_regime` in `nucleo/battello.hpp`, without the lift of the planes: here the lift is already the
  pitch, which the helmsman raises when the boat is heavy. Counting it in the formula too would count it twice.
- On the surface the boat floats: depth does not go below zero.

**Examples** (computed with the code's formulas, on the 688):
- at 15 knots, from 50 to 150 m with a 15° angle: the boat descends at about 2 m/s and takes just over a minute;
- with 100 t of water aboard, from stopped, the boat sinks at about 1.5 m/s: in a minute it is almost 90 m deeper;
- with the same 100 t at 15 knots the helmsman raises the bow about 11° and the boat settles about 22 m below the
  ordered depth. It gets there in under a minute and stays there: the pitch command is proportional to the depth
  error, and holding up the weight takes a fixed error.

### 2.5 Cavitation with depth

```
V_inc(z) = V_inc0 √((10.33 + z) / 10.33)
cavita  ⇔  |n| Vmax > V_inc(z)
```

- `V_inc0`: the threshold at depth zero (table §2.1). `cavita`: the boat cavitates.
- `z`: depth (m). 10.33 m of water make one atmosphere (`ATM_ACQUA`).
- The threshold is compared with the revolutions in equivalent knots, not with speed: the propeller cavitates as soon
  as the revolutions go up, before the boat accelerates.

| Depth | 0 m | 18 m | 50 m | 100 m | 150 m | 300 m |
|---|---|---|---|---|---|---|
| 688 (5.0 kn at depth zero) | 5.0 kn | 8.3 kn | 12.1 kn | 16.3 kn | 19.7 kn | 27.4 kn |
| Alfa (4.0 kn at depth zero) | 4.0 kn | 6.6 kn | 9.7 kn | 13.1 kn | 15.8 kn | 21.9 kn |

*Computed from the formula, with the values in `TABELLA`.*

![The cavitation threshold with depth](../figure/riferimento/b1_cavitazione.svg)

When the boat cavitates, the acoustics learns it from the dynamics (`Missione::sorgente_acustica`): the signature takes
on cavitation noise (chapter C4) and enemy sonars derive the clue for classification from it (chapter C5).

### 2.6 The heavy boat

The dynamics does not compute the water: it receives it. At every step `DanniSottomarini::avanza`
(`missioni/src/danni_sottomarini.cpp`) puts into the unit's engine order (`OrdineMotore`):
- the net weight and the trim moment (`BattelloDanni::forze`: water in the compartments, air in the tanks, trim
  tanks, launched weapons and the Alfa's hull compression);
- the limits: allowed speed, rudder and planes.

Rudder and planes work as long as their efficiency is at least 0.3 (`BattelloDanni::limiti`). Below that, the rudder
stays where it was and the planes give no lift: `a` is zero. The boat then rises or sinks according to its weight,
and the pitch follows the moments.

The extreme case is the heavy, stopped boat. Without way on the planes cannot hold it and depth is decided by `w_peso`
alone. It is the doctrine that dossier 02 §9.2 sums up: with flooding you ring up full power and raise the bow,
because the planes' lift comes faster than the ballast.

### 2.7 In the mission

- **Who uses it**: `Missione::dinamica_sottomarini` switches it on with the simulation rules (`DanniMissione`), for
  every class that has a hull with the `[sottomarino]` section. Sinking units follow the sinking motion.
- **State imposed from outside**: the bottom, a script or the engine can move the unit's depth, course and speed; the
  dynamics restarts from there (`imposta_quota`, `imposta_rotta`, `imposta_velocita`).
- **The player**: `StazioniMissione` keeps the last complete state of the commands and sends it back to the dynamics
  with every order. The first order starts from how the boat is (rudder, revolutions and depth at that moment), so it
  does not change the rest. Before delivery `rifiuto_per_guasto` discards the orders that damage does not allow: rudder
  and turns with the rudder failed, depth and angle with the planes failed, revolutions beyond the fraction
  `LimitiBattello::velocita`.
- **The AI and the autopilot**: with no commands of its own, the unit follows the helmsman. It takes revolutions from
  the ordered speed, the ordered depth, and comes to course with at most 20° of rudder. A script turn given as a rate
  becomes rudder in proportion: 3.6 °/s, the Classic's maximum rate, equals full rudder. With the autopilot engaged
  the player too goes back to the helmsman (chapter B2 §2.11), and then the revolutions come from the ordered speed.
  The player's revolutions orders update it: ordered speed = revolutions × maximum speed of the class
  (`StazioniMissione::consegna_dinamica`). The helmsman, the panel and the array control all see it.
- **The conn** (`PostoEnhanced`, `nucleo/comando.hpp`): the same keys as in the Classic give rudder in 5° steps, nine
  telegraph bells and the ordered depth in 15 m steps with at most 15°. Ahead 1/3, 2/3, standard and full are 5, 10,
  15 and 20 knots; flank is the class's maximum speed. Back 1/3, 2/3 and full are −1/6, −1/3 and −1/2 of the
  revolutions.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Displacements, maximum speeds, powers | dossier 01 §2 and §8.1 | high for the 688, medium for the Soviets |
| Power of the Trafalgar and of the classes without data | Admiralty coefficient from the 688 | **ESTIMATE** |
| Tactical diameter 4-6 lengths | dossier 01 §2.1, “not published” | **ESTIMATE**, low |
| Alfa: 3 lengths | dossier 01 §2.4, “course reversal in tens of seconds” | **ESTIMATE** |
| Efficiency 0.7, added mass 10% | modeling choice | **ESTIMATE** |
| Drag in the turn (+150% at full rudder) | calibrated on “a third less speed” | **ESTIMATE** |
| Turbine: 0.05 of revolutions per second | modeling choice | **ESTIMATE** |
| Rudder at 5 °/s | modeling choice | **ESTIMATE** |
| dz/dt ≈ v sin θ, pitch 15-20°, emergency 30° | dossier 01 §2.1 | medium for the form |
| Planes authority (8 m/s, 15° of moment) | modeling choice | **ESTIMATE** |
| BG = 0.5 m for all classes | modeling choice | **ESTIMATE** |
| Cavitation `V_inc(z)` | dossier 02 §2.3 [Ross76] | high for the formula |
| Cavitation thresholds by class | dossier 02 §2.3 | low |
| Vertical motion with net weight | `docs/10` §10.3, decision 2 | medium for the form |

The rudder and engine ESTIMATES serve to reproduce the few qualitative data the sources give: a tactical diameter of
4-6 lengths, an Alfa that reverses course in tens of seconds, a speed that drops by a third in the turn. No
maneuverability figure for the 688 is published.

## 4. Classic and Enhanced

In the Classic the dynamics does not exist. Units move with the original's motion
(`docs/originale/sensori_e_navigazione.md` §5-§7, `docs/originale/prestazioni.md`):
- the rudder is a rate of turn in 9 steps, from −3.6 to +3.6 °/s, with no radius and no speed loss;
- speed changes at a constant acceleration of the model: 0.257 kn/s for the 688;
- depth changes at a constant rate of the model: 18 ft/s for the 688, 22.5 ft/s for the Alfa; emergency surfacing
  multiplies it by four;
- motion on the chart is 3.46 times the real one (the “3.46 factor”, chapter A2);
- there is no cavitation, no pitch, and no planes that lose authority.

The original's oddities remain: the scripts' turn always goes to port (`accosta_a`) and beyond 3° of course error the
speed drops to a quarter of ahead full (message 47).

In the Enhanced, with the simulation rules, all submarines with a kit hull move with this dynamics, the player and the
AI alike. The 110-game survey of the Classic stays identical (`docs/11` §10).

## 5. How it shows in the game

- **Ship Control (F4)** (Volume 1, §2.4): on the 688 the console at 960×540, with the speed, course and depth dials, the planes and
  rudder indicators, the engine order telegraph and the CAVITAT. light; the red sector of the speed dial starts at the cavitation
  threshold for this depth. The Alfa has the Boksit pult, also at 960×540 (§2.6). Without the consoles, the 640×480 panel: bells, rudder, revolutions, pitch, depth and
  the “CAVITATING!” legend.
  - **The direct orders** of the mouse (`PostoEnhanced::campana_diretta`, `giri_diretti`, `barra_diretta`, `quota_diretta`): any bell,
    the turns for a speed, the degrees of rudder, a depth in 5 m steps with the chosen maximum angle (`angolo`, from 5° to 30°, 15° at
    the start). They are the same orders the keys give, with free values, and they go into the replay.
  - **Depth** in the Enhanced shows the true keel (`Missione::chiglia_vera`). Below the class's periscope
    depth (688: 18.3 m) it is the engine's depth. Between the surface and the mission's periscope depth (6.096 m) it
    interpolates from the draft to the class's periscope depth. So at 6.096 m it reads 60 feet, and at 5.5 m
    (Ctrl+P) about 57.
  - **On screen** depth decreases without steps from 60 m to the mission's periscope depth (`quota_a_schermo`,
    `app/interfaccia.cpp`): before, it stayed stuck at 18 m for 12 m of ascent. Collisions keep `chiglia_vera`.
  - **The PERI light** (688 and Alfa): green between 1 m and 6.6 m on the mission scale, the same threshold as the
    periscope refusal.
  - **Below 3 knots** Ctrl+P gives message 469 (“Helm: below 3 knots the planes won't lift us, we need speed”). The
    periscope or the antenna out of depth give 500 (“... Ctrl+P and at least 3 knots”); in the Classic 212 remains.
  - **The ARRAY warning** (688 with the array): lit if the array touches the bottom, is damaged or is lost (chapter C6 §2.9). On the
    640×480 panel it is the ARRAY light, amber or red.
  - The Classic and the Alfa do not change (`DatiGoverno::quota_periscopica` and `schiera` at −1 in `grafica/sale`).
- **Keys** (Volume 1, §2.9 and Appendix A): keypad 4 and 6 the rudder, 5 amidships; `+` and `-` the telegraph; keypad
  8 and 2 the depth in 15 m steps, 0 to hold it; Ctrl+P periscope depth (5.5 m on the display, the keel at about
  17 m), Ctrl+1 150 feet (45.7 m); `.` the autopilot, which a rudder order disengages.
- **Messages**: 313 “We are cavitating”, at the onset of cavitation; 214 the rudder does not respond and 215 the planes
  do not respond, when an order finds the steering failed; a revolutions order beyond what the damaged engines can
  sustain is rejected with message 64, “maximum engine speed not available”.
- **Acoustics**: whoever cavitates is heard more and is recognized (chapters C4 and C5), the player as well as the
  enemies.
- **Alfa panel**: the Boksit pult (chapter B2 and Volume 1, §2.6).

## 6. Calibration and tests

The cases the model is calibrated on are qualitative (§3). The automatic tests hold it fixed:
- `test/prove_dinamica_sottomarino.cpp` (`dinamica:`):
  - “parameters from the classes and from the dossier”;
  - “steady speed n Vmax and acceleration from thrust”: 32 knots steady, 20 knots between 60 and 240 s from stopped;
  - “tactical diameter 4-6 lengths at 15-20 knots, the Alfa turns tighter”: the Alfa below 75% of the 688, reversal
    at 30 knots under 90 s;
  - “in the turn with full rudder the speed drops by about a third”: between 55 and 75%;
  - “‘come to course’ with maximum rudder and without overshooting the course”;
  - “the ordered depth with pitch within the maximum angle, dz/dt ~ v sin theta”, with the stopped boat not changing
    depth;
  - “net weight and moment of the damaged boat against speed”, with the planes failed;
  - “cavitation V_inc(z) = V_inc0 sqrt((10.33 + z)/10.33)”, with the factors from the dossier 02 table;
  - “1/3, 2/3 and maximum revolutions give the bell speeds; damage caps them, does not scale them”: 5 and 10 knots
    and flank for 688, Victor III and Kilo within 2%; with the engines at 50%, 1/3 stays 5 knots and flank stops at 16;
  - “dynamics in the mission: only with the simulation rules; AI helmsman and player commands”;
  - “dynamics in the mission: revolutions give the ordered speed; Ctrl+E as first order climbs at 30 degrees”.
- `test/prove_enhanced_giocatore.cpp` (`enhanced:`): “conn with rudder in degrees, bells and depths”, “orders reach the
  player's dynamics, in the Classic they do not”.
- `test/prove_comandi.cpp` (`comandi:`): the Classic's motion with the mission's handlers, and the autopilot that the
  rudder disengages.

## 7. Known limits and planned work

- Three degrees of freedom: no roll, no sideslip in the turn, no loss of depth in the turn.
- The turning radius depends neither on speed nor on depth. There are no bow planes distinct from the sail planes, nor
  the surface effect on the planes near periscope depth.
- There is a single added mass, for surge; yaw has only the time constant.
- The turbine has no per-class response time: all spool up at the same rate, even the Alfa with its liquid-metal
  reactor.
- The plan area for vertical motion is `0.8 L B`, while the damaged-boat model uses the true one of the kit hull
  (`BattelloDanni::area_pianta_m2`): the two rates of a heavy boat differ only slightly.
- The depth the dynamics receives is the unit's, which the collision engine takes as keel depth
  (`Missione::chiglia_vera`); cavitation uses it as shaft depth. The difference is half a diameter.
- Currents do not move the boat.
- Going astern yields 70% of the thrust, but does not change steering: the rudder works as it does going ahead.
- The curve between revolutions and steady speed is the same straight line `n Vmax` for all classes: there is no
  per-class revolutions table.

## 8. References

- Code: `nucleo/dinamica_sottomarino.hpp`, `nucleo/src/dinamica_sottomarino.cpp`, `nucleo/battello.hpp`
  (`ForzeIdrostatiche`, `LimitiBattello`, `rateo_verticale_regime`), `nucleo/comando.hpp` (`PostoEnhanced`),
  `missioni/src/missione.cpp` (`dinamica_sottomarini`, `muovi_con_dinamica`, `avvisi_sonar`),
  `missioni/src/stazioni_missione.cpp` (`consegna_dinamica`, `rifiuto_per_guasto`),
  `missioni/src/danni_sottomarini.cpp` (forces and limits in the engine order).
- Data: `data/motore/classi.toml`, `data/motore/scafi/<classe>.toml` (`[sottomarino]`), `data/motore/acustica.toml`
  (`v_cavitazione_kn`), `data/motore/tasti_predefiniti.toml`.
- Research: dossier 01 §2 and §8.1; dossier 02 §2.3 and §9.2.
- Project: `docs/11_comandi_e_stazioni.md` §3.1 and §10; `docs/10_danni_affondamento_esplosioni.md` §10.3;
  `docs/originale/sensori_e_navigazione.md` §5-§7; `docs/originale/prestazioni.md`.
- Volume 1: `1_uso/02_battello_e_stazioni.md` §2.4-§2.5. Volume 2: chapters A1, A2, B2, B3, C4, C5.
