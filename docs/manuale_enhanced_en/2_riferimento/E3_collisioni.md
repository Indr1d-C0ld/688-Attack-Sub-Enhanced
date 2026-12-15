# E3. Collisions

*Authors: kit (damage), runtime (detection in the mission). Review of 29/10/2026 (the effects in the mission).
Status: reviewed (editor: kit).*

## 1. What it is for

During the trailing operations of the Cold War, submarines collided several times, with each other and with ships. This
chapter explains how the game decides whether two units touch, how much energy they exchange, which part of each hull
absorbs it and what damage results: from torn-off tiles to a lost sonar dome, from a bent sail to an opened pressure
hull. It applies only in the Enhanced.

## 2. The model

Two parts, with a contract between them:
- **detection** (runtime, `missioni/src/missione_collisioni.cpp`): the shapes of the units, the contact, the impact
  using geometry of the world alone;
- **damage** (kit, `nucleo/collisioni.hpp`, `valuta_urto`): from the impact to the energies, to the part that is hit, to
  the damage to each unit, which is applied by `BattelloDanni::urto_meccanico` (chapter B3), `DanniNave::urto_meccanico`
  (chapter E2) and `DanniSottomarini::collisione`.

### 2.1 Shapes and contact

- **Submarine**: a box as long as the hull and as high as the diameter, with the keel at the true depth, plus the sail in
  its position and with its height (`vela_x_m`, `altezza_vela_m` in `classi.toml`, measured on the 3D models), 3.5 m
  wide. Without the data the sail is 15% of the hull long, centered 20% forward, 0.6 diameters high. At periscope depth
  the mission depth (6.1 m in the Classic) is translated into the true depth of the class (18.3 m on the 688), otherwise
  the sail would stick out of the water; between the surface and periscope depth it is interpolated from the draft.
- **Ship**: a prism as long and as wide as the hull, from 8 m above the water down to the draft (sonar dome included).
- **Contact**: separating axis test in the horizontal plane plus overlap of the depths, between hulls and sails. The
  normal is the axis of least overlap: if that is the depth axis, the impact is vertical (normal up or down). Only pairs
  with at least one submarine, within 3 km; aircraft, weapons, decoys and biologics are excluded.
- **One impact per contact**: another after 2 s of continuous contact; none in the first second (units that start out
  already overlapping). The striking unit is the one moving toward the other faster.
- **Masses**: the displacement from `scafi/<classe>.toml` (surfaced or submerged for submarines, the published one for
  ships); without a hull file, estimated from the dimensions.

### 2.2 The energy

The relative velocity is split into a component along the contact normal (`v_n`) and one in the contact plane (`v_t`):

```
m'   = m · (1 + k)                         (mass with the added mass in the direction of the normal)
μ    = m₁' m₂' / (m₁' + m₂')
E_n  = ½ μ v_n²                            (energy that deforms)
E_t  = 0.3 · ½ μ v_t²                      (sliding: it scratches, it does not breach)
```

Added masses `k`: submarine 0.02 axial and 0.95 transverse (sideways and vertical); ship 0.075 longitudinal, 0.4
lateral, 1 vertical. Against a fixed obstacle (today only in the tests, like the San Francisco's seamount) `μ` is the
mass of the striking unit. An impact is **glancing** below 25° between the relative velocity and the contact plane.

### 2.3 Where the energy goes

The normal energy is split between the two hulls according to the stiffness of the part that is hit: half each at equal
stiffness, otherwise 70% to the softer one. Against a fixed obstacle the unit takes all of it. The stiffnesses:
- submarine: the sail medium (high for the Typhoon's ice sail), the rest low;
- ship: the bow high, the side and the keel medium (low under 3,000 t: light structure), the rest low.

In each hull the energy works its way inward, part after part, until it is absorbed:

| Part | Capacity (**ESTIMATE**) |
|---|---|
| dome, control surfaces, propellers, masts | 2 MJ |
| casing and tanks | 12 MJ × D/10 (× 1.5 on double hulls) |
| sail | 10 MJ (50 the Typhoon's ice sail); 30% of what is left over passes to the hull |
| submarine bow section | 1 GJ for D = 10 m, × (D/10)² (calibrated on the San Francisco) |
| pressure hull | 40 MJ × D/10 × max(0.25, 1 − 0.5 h / h_collaudo) |
| ship's plating below the waterline | 1.5 MJ × (Δ / 1,000 t)^(2/3); the strengthened bow × 3 |

`D` is the hull diameter in meters, `h` the depth, `Δ` the displacement. Each capacity varies by ±10% with the seed. The
**blade-like parts** (the sail, masts, control surfaces and propellers of a submarine; the bow, rudders and propellers of
a ship; the fixed obstacle) concentrate the impact: the other unit's plating holds 0.3 times as much. Not on the sail:
the sail spreads the load over the pressure hull.

### 2.4 The hole

The volume of deformed steel gives the hole (Minorsky, plus a rule for the energy beyond the capacity):

```
R_T = max((E − 32.7) / 47.2,  (E − capacità) / 80)   [m³ of steel, E in MJ]
area = R_T / spessore
```

The thickness (`spessore`) is 35 mm for the pressure hull, `8 mm + 0.5 mm · Δ^(1/3)` (Δ in t) for a ship's plating.
Below the capacity (`capacità`) there is no hole. A blade sliding at more than 1 m/s opens a **gash** of length
`v_t × 1 s` (between 2 m and 40% of the hull), which can run through several compartments (Ehime Maru).

### 2.5 Damage to each unit

`DanniUrtoUnita`:
- **submarines**:
  - losses of the systems of the part that is hit: bow and fire control sonar with the dome and with the bow; periscope
    and antenna with the sail (much more with the masts raised) and with the masts; the sail planes on the 688 and on
    the Sturgeon; rudder and stern planes with the control surfaces; propulsion with the propellers and with the stern;
  - the deployed towed array, lost if the impact is aft, on the propellers or on the control surfaces;
  - hole in the pressure hull in the compartment at the point of impact, if the energy gets past the casing; tanks and
    casing that no longer hold air (over 0.3 m² of hole);
  - dent `a` between 0.2 and 0.8 as soon as the energy reaches the pressure hull: collapse depth drops by `0.5 · a`
    (chapter B3 §2.6);
  - the other unit's propeller cuts into the pressure hull above 5 MJ: hole from 0.01 to 0.1 m² (Sceptre, 1981);
  - anechoic tiles torn off, `20 · E_t + 2 · E_n` m² up to 300, with 1 dB of extra noise per 40 m² (at most 6);
  - a propeller that is hit: `g = clamp(E / 3, 0.2, 0.7)`, propulsion lost by `g`, noise `3 + 14 (g − 0.2)` dB;
  - on the surface, also a ship's hole near the waterline, which applies to the pressure hull;
- **ships**: hole below the waterline in the side cells along the gash (or in the cell at the point of impact), dome lost
  (over 0.5 MJ), propellers damaged (`g = clamp(E / 4, 0.2, 0.6)`, noise `3 + 12.5 (g − 0.2)` dB), rudder jammed (over
  0.3 MJ), superstructure damaged (over 0.05 MJ);
- **for all**: maximum speed reduced (a bent propeller: `1 − g`), **jolt** aboard (`Δv / (0.5 s · g)`), induced roll;
- **ships without a damage hull**: they lose integrity by `hole/20 m² + 0.05 dome + 0.1 propellers + 0.05 rudder + 0.05
  superstructure`.

In the mission (`DanniSottomarini::collisione`, `DanniMissione`) the damage goes to `BattelloDanni::urto_meccanico` or,
for a damaged surfaced boat and for ships, to `DanniNave::urto_meccanico`. Then the effects:
- **the extra noise** of a submarine adds up impact after impact up to +12 dB (`DanniSottomarini::rumore_urto_db`) and
  enters its source in the acoustic scene (`urto_db`): after the ramming the boat is easier to hear;
- **the lost dome** of a ship takes away her hull sonars (`Missione::perdi_sonar_scafo`): the towed array and the VDS
  remain;
- **the bent propeller** limits maximum speed for good to `1 − g` of the maximum (`NaveColpita::velocita_urto`, or the
  engine order for ships without a hull);
- **the jammed rudder** no longer lets the ship turn.

### 2.6 The sound

- **The impact**, at `170 dB re 1 µPa at 1 m` for 1 MJ, plus 10 dB per decade of energy: dull (10-3,000 Hz, the hull
  ringing), or ringing (50-8,000 Hz) if a blade or an appendage is involved.
- **The screech**: the tangential energy over the duration of the sliding, 160 dB for 1 MJ in 1 s, between 130 and 180.
- **The blades**: if a propeller is involved, the blade strikes for 3 s, 20 dB below the impact.
- **Aboard** (`AmbienteBordo::urto`, `nucleo/bordo_audio.cpp`): the crash through the structure (115 dB at 1 MJ
  absorbed, between 90 and 135), the screech, the shudder; an impact between other units arrives through the water,
  attenuated with distance and by the hull, and is not heard in the control room. The interface (`app/interfaccia.cpp`)
  calls it for every new impact: the crash, and the screech if there is sliding, when the boat is involved; otherwise
  through the water, at the distance of the impact. Only in the Enhanced, and only at time compression up to 8×.

The impact, the screech and the blades are transients of the acoustic scene (`acustica_urto.hpp`; entries `urto_colpo`,
`urto_lamiera`, `urto_stridio`, `urto_elica` in `acustica.toml`), at the point and depth of the contact. A 10-knot
impact between a 688 and a Victor III can be heard on the sphere of a boat at 10 km. After the impact the two units know
about each other: mutual contact with position.

### 2.7 Warnings, near misses, collision avoidance and Crazy Ivan

- **Crew warnings** (`Partita::allarmi_collisione`, Enhanced only), on the player's contacts that can cross our depth (a
  ship if we are within 30 m below her draft, a submarine within 60 m of depth):
  - 431 steady bearing: the contact will pass within 300 m in less than 3 minutes, and is within 3 km;
  - 432 collision alarm: the contact is within 500 m.
- **Near miss** (player only): a pass within 200 m between submerged units, or within 500 m of a ship at periscope
  depth, without impact. It is logged at the closest point of approach, with the depths, who knew about whom and the
  contact quality, once the range opens beyond 1.2 times the threshold. Message 434 if the other unit was held in
  contact, 433 if not.
- **AI collision avoidance** (`missioni/src/missione_difesa.cpp`): an AI submarine holding in contact a unit within
  1,000 m and 30 m of depth, with a predicted pass under 150 m, changes depth by 40 m (deeper if it can) and turns away
  for 2 minutes.
- **Emergency deep** (message 430): the safe depth is at least 150 feet (45.7 m) and puts the top of the sail 10 m below
  the keels of the ships within 5 km, without going deeper than maximum depth minus 10 m or closer than 15 m to the
  bottom.
- **Ships' cables**: ships streaming an array (chapter C6 §2.10: the SQR-19 of Perry, Spruance and Ticonderoga, the
  SQR-18A of the Knox behind the VDS fish, the 2031Z of the Type 22 Batch 2) tow the cable, which follows the wake. Since
  30/10/2026, with acoustics on, the depth along the cable is the true shape from the array model
  (`Missione::profilo_cavo`); without, the fixed one of the SQR-19 (1,700 m of cable and 242 m of array, down to 360 m).
  The cable within 300 m triggers warning 435. If the cable passes within half a diameter plus 1 m of the propeller hub,
  the boat fouls it (436): propulsion −85%, at most 2 knots; the ship loses the array and detects us. If it only touches
  the hull, the message is 437 (chapter C6 §2.7).
- **Crazy Ivan**: the Soviet AI submarines, submerged deeper than 30 m, above 3 knots, not engaged and not evading, every
  30-120 minutes and 5-15 minutes after a turn of more than 30°, turn through 120-180° with 2 knots more, in 30% of cases
  changing depth by 20-40 m, listen for 2-5 minutes at 4 knots and then resume transit.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Impact energy with added masses | dossier 16 §2.1 | high (mechanics) |
| Added masses | dossier 16 §2.1 | medium |
| Minorsky | Minorsky 1959, dossier 16 §2.3 | medium (ships), low for submarines |
| Capacities of the parts | calibrated on historical cases | **ESTIMATE** |
| Blade × 0.3 | | **ESTIMATE** |
| Acoustic levels | dossier 16 §2.6 | **ESTIMATE** |
| Near-miss thresholds, emergency deep, collision avoidance | dossier 16 §4.3-4.6 | medium |
| SQR-19 cable | dossier 04 §2.2 and §3 | medium; the fouling **ESTIMATE** |
| Crazy Ivan | dossier 03 §C4 | medium |

## 4. Classic and Enhanced

Enhanced only: `Missione::collisioni_enhanced` starts only with the simulation rule. In the Classic the units pass
through each other as in 1989.

## 5. How it shows in the game

- the jolt (the view that jumps) and the shudder aboard;
- the crash and the screech aboard when the boat is in the collision; an impact between other units is heard through
  the water, weaker with distance;
- through the periscope the view tilts with the roll induced by the impact (`rollio_gradi`, above half a degree) and
  comes back: a 7 s oscillation damped in about 10 s, over within 30 s (`InterfacciaMissione::rollio_attuale`,
  **ESTIMATE**). Only in the Enhanced;
- warnings 430-437 (§2.7) and the crew's damage reports (chapter B3), with the Status station;
- on sonar the impact, the screech and the blades, also for an impact between other units;
- in the log and in the debriefing (Volume 1, ch. 10 §10.2) the events of the collision (glancing or not, with the
  energy), of the near miss, of an impact between two AI units, of the cable fouled or touched, and the AI's collision
  avoidance maneuver (`missioni/src/registro_missione.cpp`); among the commendations, a near miss with a unit we did not
  hold in contact counts.

Volume 1 covers it in ch. 8 §8.5 and, for the emergency deep, in ch. 2.

## 6. Calibration and tests

`test/prove_collisioni.cpp`, on the historical cases of dossier 16, each with the geometry and speeds reconstructed:

| Case | What it checks |
|---|---|
| Grayling and Delta IV (1993) | glancing, bow first |
| Tautog and K-108 (1970) | the Victor coming down on the sail |
| Baton Rouge and Kostroma (1992) | the Sierra coming up under the stern |
| Vanguard and Triomphant (2009) | two slow SSBNs at an oblique angle |
| Sceptre and K-211 (1981) | bow first onto the propellers of a stopped SSBN |
| Greeneville and Ehime Maru (2001) | the emergency surfacing under a small ship, the gash |
| Hartford and New Orleans (2009) | struck abeam at periscope depth |
| S-178 and Refrizherator-13 (1981) | on the surface at 25° |
| San Francisco (2005) | into a seamount at 33 knots |
| Black Sea (1988) | the deliberate bump, glancing, above the waterline |

Plus the energies of dossier §2.1, determinism, the fishing vessels that float and that a 688's sail floods
(`collisioni:` “energies of dossier 16 §2.1”, `collisioni:` “deterministic; the damage reaches the models”,
`collisioni:` “the new fishing vessels (agi, peschereccio) float; a 688's sail floods them”).

Other tests:
- `test/prove_collisioni_missione.cpp`: ramming, near miss, the Classic passing through, Crazy Ivan, emergency deep
  under the keels, the Perry's array cable in the 688's propeller (`S10:` “…”); “after the ramming the Victor makes more
  noise”; “the ship with the lost dome no longer hears, with the rudder jammed she does not turn”;
- `test/prove_acustica_urto.cpp`: `urto:` “the sources of the scene”, `urto:` “two submarines touching at 10 knots can
  be heard at 10 km”, `urto:` “aboard, our hull and the others' hulls”;
- `test/prove_difesa.cpp`: `difesa:` “two submarines on a collision course, the AI changes depth and turns away”.

## 7. Known limits and planned work

- Ships do not collide with each other; torpedoes have no shape. A collision between a ship and an AI submarine, on the
  other hand, does exist (the S16 frigate that runs down the Alfa, 30/10/2026), with the same rules as the one with the
  player.
- The sail against ice keels uses this model, with the keel as a fixed obstacle (chapter E11 §2.6).
- Some results of `valuta_urto` have no effect in the mission yet:
  - the induced roll does not move the boat: it only tilts the periscope view (§5);
  - the extra noise of a ship's damaged propellers stays in the damage record: her signature does not change.
- The nets of trawlers are an acoustic source and catch the towed array (chapter C6), but not the boat.
- **Planned** (runtime and main session): the deliberate bump in peacetime, the consequences for the career and the
  political incident, the nets of fishing vessels, collisions between ships.

## 8. References

- Code: `nucleo/collisioni.hpp`, `nucleo/src/collisioni.cpp`, `nucleo/acustica_urto.hpp`,
  `nucleo/src/acustica_urto.cpp`, `nucleo/src/bordo_audio.cpp` (`AmbienteBordo::urto`),
  `missioni/src/missione_collisioni.cpp` (`passo_collisioni`, `passo_cavi`, `chiglia_vera`,
  `quota_immersione_emergenza`), `missioni/src/missione_difesa.cpp` (AI collision avoidance),
  `missioni/src/danni_sottomarini.cpp` and `missioni/src/danni_missione.cpp` (the damage applied),
  `missioni/src/registro_missione.cpp` (the events), `app/partita.cpp` (`allarmi_collisione`).
- Data: `data/motore/classi.toml` (shapes and sails), `data/motore/scafi/<classe>.toml` (masses, test depth, double
  hull), `data/motore/acustica.toml` (`[transitori.urto_*]`), `data/motore/testi/messaggi_bordo.tsv` (430-437).
- Research: dossier 16 (collisions), dossier 03 §C4 (Crazy Ivan), dossier 04 (the SQR-19).
- Volume 1: ch. 8 §8.5. Volume 2: chapters B3, C6, E2, E6.
