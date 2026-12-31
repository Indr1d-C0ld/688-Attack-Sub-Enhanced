# B2. Tanks, trim and automatic control

*Author: kit session, for the runtime session. Review of 27/10/2026. Status: reviewed (runtime session, 27/10/2026), editor: kit.*

## 1. What it is for

It decides how much the boat weighs and who keeps it at the right depth. Intact and submerged, the boat is neutral:
the ballast tanks are full of water and the planes do the rest (chapter B1). The tanks come into play in the hard
moments. With the **emergency blow** the air from the air banks drives out the water and the boat rises, faster and
faster, but there is little air and the deeper you are, the less it pushes. With the **trim tanks** the boat is made
heavy just enough to **settle on the bottom** and disappear from the enemy sonar. On the Alfa there is more, as in the
real boat: the **vents** to stop an ascent, push-button **compensation**, the **Tan** that holds trim by itself and the
**Boksit** that steers course and depth on a program. This chapter also covers the emergency dive and the autopilot.

## 2. The model

The boat's weight is computed by `BattelloDanni` (`nucleo/battello.hpp`, `nucleo/src/battello.cpp`), the same model as
the damage (chapter B3). It is integrated with an internal step of 0.1 s. Out of it come a net weight and a trim moment
(`ForzeIdrostatiche`) that the dynamics uses (chapter B1). In the mission it is wired in by `DanniSottomarini`
(`missioni/src/danni_sottomarini.cpp`), which also receives the tank orders. Automatic control is in
`StazioniMissione` (`missioni/src/stazioni_missione.cpp`).

The model of the player's boat is created at start with the simulation rules (`DanniSottomarini::prepara`, called by
`Partita`). That of an AI boat is created at the first hit, the first impact or the first blow.

### 2.1 The main ballast tanks

The tanks come from the kit hull (`data/motore/scafi/<classe>.toml`): they are the cells with `uso = "zavorra"`. The
volume of a tank is the part of the section outside the pressure hull, times the length of the cell and its
permeability (0.98 in the kit data). Each tank (`CassaBattello`) has its own position along the hull, which gives the
moment.
- **688**: single hull, two tanks, forward (`Z_PRUA`) and aft (`Z_POPPA`).
- **Alfa**: double hull, fourteen tanks: the forward and aft ones plus two side tanks, starboard and port, for each of
  the six compartments (from `C1D`, `C1S` to `C6D`, `C6S`).

Submerged, the tanks are full of water: this is the neutral condition, and the net weight is zero. The air that enters
them is measured in normal cubic meters, that is at 1 bar (`aria_Nm3`). At depth `z` it takes up the volume given by
Boyle's law:

```
p(z) = p_atm + ρ g z                   ρ = 1025 kg/m³, p_atm = 101,325 Pa
V_aria = min(V_cassa, aria_Nm3 · p_atm / p(z))
spinta = ρ g V_aria                    momento = ρ g V_aria (x_cassa − x_rif)
```

- `x_rif`: the centroid of the compartment volumes, the reference for moments; `V_aria` (air volume), `V_cassa` (tank
  volume), `spinta` (buoyancy), `momento` (moment), `x_cassa` (tank position). Air forward: bow up.
- **Flood ports**: the air that no longer fits, because it has expanded beyond the tank volume during the ascent, spills
  out of the bottom. The tank stays full of air and the buoyancy stops growing.
- **Ruptured tank** (impacts and explosions, chapter B3): it does not hold air.

### 2.2 Blowing: the emergency blow

`BattelloDanni::esaurisci` opens the air from the air banks to the main ballast tanks.

```
air in the banks    = 2.5 · V_casse            (normal m³, ARIA_CASSE)
flow rate           = V_casse / 30 s           (normal m³ per second, TEMPO_ESAURIMENTO)
```

- `V_casse`: the volume of all main ballast tanks.
- The air goes to the intact tanks in proportion to the water they still hold.
- The blow shuts off when the air runs out (event “HP air banks exhausted”) or when the vents are opened. With the tanks
  empty it stays open but consumes no air; if the boat goes down and water comes back in, it resumes.
- The air banks last at most 75 s of blowing (2.5 times 30 s). On the surface they are enough to empty the tanks in
  30 s.

Depth changes everything. One normal cubic meter, at depth `z`, takes up `p_atm / p(z)` cubic meters. Without counting
the expansion during the ascent, full air banks empty:

| Depth | 20 m | 100 m | 150 m | 300 m |
|---|---|---|---|---|
| Pressure (atmospheres) | 3.0 | 10.9 | 15.9 | 30.8 |
| Share of the tanks the air banks empty | 84% | 23% | 16% | 8% |

*Computed from the formulas, with `ARIA_CASSE` = 2.5.*

This is why a deep blow starts slowly. Then, as the boat rises, the air expands and the buoyancy grows by itself: the
ascent feeds on itself and is hard to stop. This is what doctrine says (dossier 02 §9.1).

**In the mission:**
- **player**: the emergency surface order (Ctrl+E) starts the blow (`Partita::avanza`), and the dynamics receives depth
  zero with an angle of up to 30°, even if it is the first maneuvering order: the commands pass to the player and the
  boat rises at maximum pitch, whatever the previous order was;
- **AI**, after flooding (more than 1 m³ aboard): if it is above 150 m, it attempts to surface only once, with a
  probability drawn between 30 and 70% (`QUOTA_EMERSIONE_IA`, dossier 07 §8.4);
- **AI**, after 5 minutes of fire out of control or dense smoke: it blows at any depth, to ventilate;
- **AI**, bottomed and heavy: it blows;
- an AI boat that reaches the surface after a blow, rising at more than 1 m/s, makes a **violent broach**: the bow
  leaps out of the water and falls back (chapters B3 and E1).

### 2.3 Venting

`BattelloDanni::sfoga` stops the blow and opens the vents of the main ballast tanks. The air goes out and the water
comes back in.

```
dN/dt = − V_cassa · p(z) / p_atm / 15 s        for each tank (SFOGO_S)
```

A tank full of air empties in 15 s, at any depth. When the air has left all the tanks, the vents close again by
themselves. The command (Ctrl+G) exists on every boat the player commands in the Enhanced. Up to version 0.5.1 only the Alfa had it,
and a 688 that had made an emergency blow stayed on the surface: the air in the tanks had no way out.

### 2.4 Trim and compensating tanks

Besides the main ballast tanks there is a volume of “trim” water (`acqua_assetto_m3`), counted beyond neutral and
located at the middle of the hull: it weighs, but gives no moment.

- **Target**: whoever controls the tanks sets a target in cubic meters (`BattelloDanni::assetto`). Positive means
  extra water, heavy boat.
- **Flooding in** through the valves: 0.05 m³/s (`PORTATA_ASSETTO`), that is 3 t per minute.
- **Pumping out** with the pumps:

  ```
  portata = max(0.03 · e_pompe · clamp(1 − z / 200, 0, 1), 0.002)     m³/s
  ```

  `portata` is the flow rate; `e_pompe` is the pump efficiency (chapter B3). At 200 m and deeper the pumps deliver only
  0.002 m³/s.
- **Reserve below neutral**: at most 15 m³ can be pumped out (`RISERVA_ASSETTO_M3`), the water of the compensating
  tanks.

### 2.5 Variable weight and hull compression (Alfa)

On the player's Alfa the weight changes during the mission (`DanniSottomarini::pesa_lanci`):
- every weapon that leaves the tube lightens the bow: 1.9 t a torpedo (`ARMA_KG`), 0.3 t a decoy (`ESCA_KG`), 1 t a
  mine (`MINA_KG`);
- the hull compresses with depth (`abilita_compressione`):

  ```
  extra weight = 0.5 t · (z − z_assetto) / 100 m          (COMPRESSIONE_ALFA_T_100M)
  ```

  `z_assetto` is the starting depth, where the crew trimmed the boat. Below it the boat weighs more, above it less.

The other boats have no variable weight: they stay neutral.

### 2.6 Tan, the automatic trim (Alfa)

The Tan (Тан) drives the trim tank target to compensate the variable weight and the shipped water:

```
obiettivo = clamp(−(P_var / g + ρ A_imbarcata) / ρ, −15, +15)       m³
```

- `obiettivo`: the target. `P_var`: the variable weight (§2.5). `A_imbarcata`: the water in the compartments
  (chapter B3).
- The target is reached at the flow rates of §2.4: the Tan is not instantaneous, and at depth the pumps slow it down.
- Beyond the 15 m³ of reserve the Tan is not enough: a large flooding beats it.
- The target is recomputed at every step and overrides any other. With the Tan engaged the 2 t of bottoming (§2.9)
  go straight back to neutral: this is intended, because the Tan is the automatic trim. To settle heavy, you disengage
  the Tan.
- It disengages by itself with the pumps below 50% efficiency (message 445).
- With the Tan engaged manual compensation is ignored, because the Tan compensates. Manual compensation has no upper
  cap; at the bottom end it stops at the 15 m³ reserve.

The **tank fault** (the small red window) lights up with the air or the pumps below 50%, or with a ruptured tank
(`BattelloDanni::guasto_casse`).

### 2.7 The Alfa's ПОКС panel

The tank orders (`sfoga`, `compensa`, `tan`) are taken by `DanniSottomarini::consegna`, only in the Enhanced and only for the player.
`sfoga` and `compensa` work on every boat: on the 688 they are the VENTS, FLOOD and PUMP keys of Ship Control and the trim scale
(Volume 1, §2.4). `tan` belongs to the Alfa alone.
- **PRODUV** (blow): the emergency blow of §2.2, like Ctrl+E.
- **VENTIL** (vent, Ctrl+G): §2.3.
- **URAV+ and URAV−** (Ctrl+K and Ctrl+J): half a cubic meter more or less on the trim tank target.
- **TAN** (Ctrl+N): §2.6. If the pumps are below 50%, engagement is refused with message 445.

### 2.8 Emergency dive

Ctrl+D, Enhanced only. `Missione::quota_immersione_emergenza` (`missioni/src/missione_collisioni.cpp`) computes the
safe depth:

```
q = max(45.72 m, for each ship within 5 km: draft + 10 m + diameter + sail height)
q = min(q, maximum depth − 10 m, bottom − 15 m)
q = max(q, 10 m)
```

The diameter is the beam of the player's class; without collision data 10 m of diameter and 6 of sail apply, those of
a 688. The top of the sail thus passes 10 m below the deepest keel. Then the dynamics receives maximum revolutions,
depth `q` and an angle of up to 30°, even as a first order. The constants are `EMERGENZA_MIN_M`,
`EMERGENZA_NAVI_M`, `EMERGENZA_MARGINE_M` and `EMERGENZA_FRANCO_M`.

### 2.9 Settling on the bottom

`StazioniMissione::posarsi` (Ctrl+F, only in the Enhanced and with the dynamics). First the crew's checks:
1. towed array streamed or in motion: refused, message 217;
2. bottom unknown, or beyond the hull's test depth: refused, message 219;
3. slope over 5°, measured on the bottom 50 m around the boat: refused, message 218.

Then the maneuver (message 216):
1. revolutions for 3 knots, and the ordered depth at the bottom minus 1 m with an angle of at most 10°;
2. while the boat advances, the ordered depth follows the bottom beneath it;
3. at 3 m from the final depth the engines stop by themselves and the boat settles with its way;
4. with boat damage active (simulation rules) 2 t are flooded into the trim tanks, in about 40 s through the valves:
   the boat rests on the bottom (`DanniSottomarini::appesantisci`). On the Alfa with the Tan engaged the Tan brings
   them back to neutral (§2.6).

The first engine, depth, angle or emergency order pumps out the trim tanks (`DanniSottomarini::alleggerisci`), more
slowly at depth. Without the Enhanced dynamics Ctrl+F does nothing.

**Effects of bottoming** (`nucleo/src/acustica.cpp`):
- the bottomed boat's source is 10 dB lower (`POSATO_DB`, chapter C4);
- its sensors have no flow noise;
- the echo of the enemy's active sonar blends into the bottom reverberation (chapter C1).

**Heavy on the bottom.** A bottomed boat with over 5 t of net weight is heavy. The player receives message 282:
without blowing there is no coming up. With the air banks empty, after 10 minutes heavy on the bottom the boat is lost
(`FONDO_SENZA_SCAMPO`).

### 2.10 Boksit, the Alfa's control system

`StazioniMissione` keeps, for the player's Alfa in the Enhanced, the mode of each of the two axes, course and depth
(`ModoBoksit`):
- **MANUAL** and **AUTOMATIC**: for the engine they are an indication, and it holds the ordered course and depth anyway, as on
  the 688 (chapter B1). It is the station that makes the mode true, by giving the right order together with the mode
  (`imposta_modo_boksit` in `app/interfaccia_manovra_larga.cpp`): manual puts the rudder amidships, or levels the planes;
  automatic turns to the present heading, or holds the present depth. The key lit on the pult is the mode that really applies
  (`modo_boksit_mostrato`): rudder or angle ordered is manual steering, a course or a depth asked for is automatic;
- **PROGRAM**: for the course, the autopilot on the chart's waypoints. At each waypoint reached, Boksit takes the leg's
  depth (if depth too is on program) and its speed.

At start both axes are in AUTOMATIC. Ctrl+B (course) and Ctrl+U (depth) step to the next mode, in the order
AUTOMATIC, PROGRAM, MANUAL.

The **legs** (`TappaBoksit`) are the waypoints, up to nine, each with an optional depth and speed. Ctrl+T loads them
all without their own depth or speed and puts the course on program: at each waypoint the boat keeps the depth and
speed it has. A leg with depth or speed is given with the `programma_tappa` order, which Ctrl+T sends without values:
at present no key sets them. A leg's speed becomes a telegraph order, as a fraction of ahead full between 0 and 1.09.

**End of the program:**
- at each waypoint reached: message 447;
- at the last waypoint: message 448, and the course returns to automatic;
- a rudder or turn order leaves the program: the pilot disengages and the course returns to automatic.

Without waypoints the program does not start (message 211). On the 688 and in the Classic the Boksit orders do not
apply.

### 2.11 The autopilot

- **Classic**: it follows the chart's waypoints, at most nine, one after another. Touching the rudder disengages it.
- **Enhanced**: engaged, it hands the commands back to the dynamics' automatic helmsman
  (`Missione::comandi_del_timoniere`, chapter B1 §2.7), which turns toward the waypoint with at most 20° of rudder. The
  helmsman takes the revolutions from the ordered speed, which the last revolutions order has updated: engaging the
  pilot, the speed stays the ordered one (chapter B1 §2.7). A rudder or turn order disengages it; at the first
  maneuvering order the player's commands restart from the boat as it is.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Tanks from the hull, intact boat neutral | kit hulls, `docs/10` §10.3 (decision 4) | medium |
| Boyle's law, air expanding during the ascent | dossier 02 §9.1 | high for the physics |
| Air in the banks: 2.5 times the tanks | `docs/10` §10.3 (decision 4) | **ESTIMATE**, low |
| Blow in 30 s on the surface | modeling choice | **ESTIMATE** |
| Vents: 15 s per tank | dossier 19 §3.2 (10-20 s) | **ESTIMATE** |
| Valves 0.05 m³/s, pumps 0.03 m³/s down to 200 m | modeling choice | **ESTIMATE** |
| Compensation reserve 15 m³ | modeling choice | **ESTIMATE** |
| Weapon weights: torpedo 1.9 t, decoy 0.3 t, mine 1 t | dossier 19 | **ESTIMATE** |
| Compression 0.5 t per 100 m | dossier 19 (“a few tonnes at 600 m”) | **ESTIMATE** |
| Tan, Boksit, ПОКС: existence and function | dossier 19 §3.1-3.2 [SOB] [PRJ] | high |
| Boksit modes and ПОКС buttons | dossier 19 §6.2 | game proposal |
| The AI attempting to surface above 150 m, in 30-70% of cases | dossier 07 §8.4 | medium |
| Emergency dive: 150 feet, the sail below the keels | dossier 16 §4.4 | medium |
| Bottoming: refusals, slow descent | `docs/11` §6 | game proposal |
| 2 t to rest on the bottom, 10 dB less when bottomed | modeling choice | **ESTIMATE** |

The ESTIMATES of the flow rates and of the air reserve are calibrated on two things the sources say: a boat flooded at
depth is not saved by blowing alone, and one near the surface rises fast and badly.

## 4. Classic and Enhanced

In the Classic there are no tanks, no air and no weight. The emergency surface (Ctrl+E) is an order for depth zero at
four times the model's depth rate (`docs/originale/sensori_e_navigazione.md` §7). There is no emergency dive, no
bottoming and none of the Alfa's systems: the keys do nothing, as in the original. Touching the bottom gives the
original's messages 30 and 9 (chapter C12). The autopilot follows the waypoints as in 1989.

In the Enhanced, with the simulation rules:
- Ctrl+E is a real blow, with limited air (§2.2);
- Ctrl+D and Ctrl+F exist for all the player's boats;
- the player's Alfa has ПОКС, Tan and Boksit, with variable weight and hull compression;
- AI boats blow according to the rules of §2.2, but do not control trim tanks.

## 5. How it shows in the game

- **Ship Control (F4)** of the 688 (Volume 1, §2.4-2.5): the ballast control panel. The two blow levers with the air gauge, the mimic
  panel with the water in the tanks (`aria_piena_Nm3` gives the full volume) and in the compartments, the vents, the pumps, the trim
  scale from −15 to +15 t, the eighteen lights of the hull openings; the TANKS sheet on the screen gives the same numbers.
- **Ship Control (F4)** of the Alfa (Volume 1, §2.6), at 960×540: the two channels COURSE and DEPTH with the three modes and the
  nine leg lamps, the single lever, the ПОКС panel with BLOW under its cover, VENTS, FLOOD, PUMP, TAN, the twelve opening lamps
  and the tanks window. With `--consolle no` the 640×480 panel comes back, with the transliterated names (KURS, GLUB, PRODUV,
  VENTIL, URAV+, URAV−, AVAR).
- **Damage control board (F3)** (Volume 1, ch. 7): the water in the compartments, the air and pump systems.
- **Keys**: Ctrl+E emergency surface, Ctrl+D emergency dive, Ctrl+F bottoming, Ctrl+G the vents, Ctrl+K and
  Ctrl+J compensation; on the Alfa Ctrl+B and Ctrl+U the Boksit modes, Ctrl+T the program, Ctrl+N the Tan.
- **Messages**:
  - 216 settling on the bottom; 217, 218 and 219 the refusals; 282 bottomed and heavy;
  - 277 emergency blow; 278 HP air banks exhausted;
  - 430 emergency dive;
  - 443 Tan engaged, 444 disengaged, 445 out of service; 446 tank failure; 449 vents open;
  - 447 program leg reached, 448 program complete.

## 6. Calibration and tests

- `test/prove_battello.cpp` (`battello:`): “damaged submarine submerged” (compartments and tanks from the hull, moment of the
  water, blow, trim tanks that the pumps can hardly empty at 300 m).
- `test/prove_danni_sottomarini.cpp`:
  - “submarines: trim tanks for settling on the bottom”: the 2 t reach the dynamics and are then pumped out;
  - “submarines hit: violent broach after blowing the tanks”;
  - “Alfa, tanks (dossier 19): vents, compensation, weapon weight, compression, Tan and fault”;
  - “Alfa, tanks: the vent, compensate and tan orders reach the player's boat”.
- `test/prove_enhanced_giocatore.cpp` (`enhanced:`): “settling on the bottom, with the crew's refusals”; “bottomed
  with the trim tanks, the boat rests on the bottom and then lightens”.
- `test/prove_alfa_sistemi.cpp` (`alfa:`): “Boksit on program follows the waypoints with the depth and speed of each
  leg”; “Boksit does not apply to the 688 or in the Classic”.
- `test/prove_comandi.cpp` (`comandi:`): “waypoints and autopilot, which the rudder disengages”.
- `test/prove_dinamica_sottomarino.cpp`: “dynamics in the mission: revolutions give the ordered speed; Ctrl+E as first
  order climbs at 30 degrees” (pitch over 25°, never over 30°).

## 7. Known limits and planned work

- The 688 has no trim tanks to control: only bottoming uses them. Manual compensation and variable weight belong to the
  Alfa only; the other boats stay neutral even after launches.
- The trim tanks are a single volume, at the center: moving water between bow and stern to correct the trim is not
  possible.
- The air banks are not recharged.
- Boksit's MANUAL and AUTOMATIC do not change the engine: the type of order given decides (decision of October 27, 2026). On the
  960×540 pult the mode keys, and Ctrl+B and Ctrl+U, also give the order (§2.10); with `--consolle no` they change only the mode.
- The Tan, engaged, resets the trim tank target to neutral at every step, and cancels the 2 t of bottoming. This is
  intended: the Tan is the automatic trim.
- Legs with their own depth and speed have no key: Ctrl+T loads the waypoints without them.
- The design document `docs/11` §6 asks for descending below 2 knots; the code descends at 3.
- `docs/10` §10.3 (decision 4) says the trim tanks are not simulated; the code later added them for bottoming and
  for the Alfa (`docs/10` §10.18).
- **Bottom types** (`docs/11` §6, roadmap item 30) exist, in the Enhanced, for the player and for the AI
  (`missioni/src/missione_fondo.cpp`, GAME ESTIMATE). The type comes from the theater and the depth
  (`ClimaTeatro::fondo`).
  - **Mud:** suction starts after one minute bottomed and is full in 10 minutes. When leaving the bottom the boat stays
    held for suction × 180 s from stopped, half that at 4 knots. Message 476.
  - **Rock:** bottomed and above half a knot, every minute with P = 0.05 + 0.05 v, a 30% failure of the rudder or of
    the bow sonar dome (half and half) and hull damage of 2% of maximum integrity. Message 477.
  - **Seawater intakes:** bottomed on mud for over half an hour, every minute with P = 0.1, a 50% failure of propulsion
    (cooling failed). Message 478.
  - The failures go through the boat's damage (`DanniSottomarini`, chapter B3); the messages reach only the player.

  Still to do: the bottom type from geological rasters.

## 8. References

- Code: `nucleo/battello.hpp` and `nucleo/src/battello.cpp` (`BattelloDanni`: `esaurisci`, `sfoga`, `assetto`,
  `compensa`, `varia_peso`, `abilita_compressione`, `tan`, `guasto_casse`, `forze`), `missioni/danni_sottomarini.hpp`
  and `missioni/src/danni_sottomarini.cpp` (`consegna`, `appesantisci`, `alleggerisci`, `pesa_lanci`),
  `missioni/stazioni_missione.hpp` and `missioni/src/stazioni_missione.cpp` (`posarsi`, `consegna_boksit`,
  `passo_boksit`), `missioni/src/missione_collisioni.cpp` (`quota_immersione_emergenza`), `app/interfaccia.cpp`
  (`comando_alfa`, `azione_posto`), `app/partita.cpp` (the blow on the surface order).
- Data: `data/motore/scafi/<classe>.toml` (ballast cells, `[sottomarino]`), `data/motore/tasti_predefiniti.toml`,
  `data/motore/testi/messaggi_bordo.tsv`.
- Research: dossier 02 §9.1-9.2; dossier 07 §8.4; dossier 16 §4.4; dossier 19 §3.1-3.2 and §6.2.
- Project: `docs/10_danni_affondamento_esplosioni.md` §10.3 and §10.18; `docs/11_comandi_e_stazioni.md` §6 and §10;
  `docs/00_ROADMAP.md` item 30.
- Volume 1: `1_uso/02_battello_e_stazioni.md` §2.4-§2.6. Volume 2: chapters B1, B3, C1, C4, E1.
