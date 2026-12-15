# C6. Towed array

*Author: kit session, for the runtime session. Review of 30/10/2026 (the VDS and the ships' arrays, §2.10; the real
cable in collisions). Status: reviewed (runtime session,
27/10/2026), editor: kit.*

## 1. What it is for

The towed array (“the array”) is a line of hydrophones towed far astern. Away from the machinery and 73 m long, it
hears low frequencies better than the bow sphere and covers the baffles. It has its own flaws, though, and the model
makes them count. It cannot tell starboard from port: every contact has a mirror-image twin. In a turn it is blind, and
after the turn it takes a couple of minutes to straighten out. Toward the boat it does not hear. Above a certain speed
the noise of the flowing water deafens it. To stream it you must go slow, and with the array out the boat cannot
bottom. It is the instrument of the slow, long hunt, that of the 688 against a quiet Soviet submarine.

## 2. The model

The array has three parts in the code:
- **the state** (stowed, streaming, streamed, retrieving, lost): `StazioneSonar` in `nucleo/sonar_giocatore.hpp` and
  `nucleo/src/sonar_giocatore.cpp`, with the timings in the mission handler scripts;
- **listening**: the `tb16` (or `skat`) sensor in `data/motore/acustica.toml`, evaluated by `nucleo/src/acustica.cpp`
  like any other sensor (chapter C1), with the rules specific to line arrays;
- **geometry and damage** (Enhanced only): the cable paying out, the array's depth, the bottom, damage.
  The pure module is `nucleo/schiera.hpp`, with the data in `[schiere.*]` of `acustica.toml`. The runtime session hooked
  it into the mission on October 28, 2026 (`missioni/src/missione_schiera.cpp`, §2.9).

In the mission the link is bit 0 of the unit's `flag54`, which means “array streamed”
(`docs/originale/sensori_e_navigazione.md` §2). Only with that bit does `Missione::sensori_acustici` put the array among
the unit's sensors. For the player the array must also be intact: with the efficiency of the “towed array” system at zero
(chapter B3) the streamed array does not listen. The state arrives every step from `DanniSottomarini`
(`Missione::schiera_giocatore`).

### 2.1 Who has one

| Class | Array | Source |
|---|---|---|
| Los Angeles, Sturgeon, Trafalgar | `tb16` | `data/motore/acustica.toml [suite]` |
| Victor III, Akula, Oscar, Typhoon | `skat`: Skat-KS of the Victor III, Pelamida of the Akula (all **ESTIMATE**, chapter C1 §2.8) | same, `[schiere.skat]` |
| Alfa, Charlie II, Kilo, Foxtrot | none in the acoustics | same |
| Perry, Spruance, Ticonderoga | the SQR-19 TACTAS (Enhanced, §2.10) | `[suite]`, `[schiere.sqr19]` |
| Knox | the SQS-35 VDS and the SQR-18A towed by the fish (Enhanced, §2.10) | `[schiere.sqs35_vds]`, `[schiere.sqr18a]` |
| Type 22 Batch 2 | the Type 2031Z (Enhanced, §2.10); Batch 1 has no array | `[schiere.type2031z]` |
| Udaloy, Kara, Krivak II, Grisha III | a VDS: Polinom “Horse Tail”, Vega, dipping Shelon (Enhanced, §2.10) | `[schiere.*_vds]` |

Project 705 had no towed array (dossier 04 §6.4): in the Enhanced the Alfa's button does nothing and the panel says
“NO ARRAY” (`InterfacciaMissione::ha_schiera`, which checks whether the suite has a passive line array).

### 2.2 Streaming, retrieving, cutting

```
stowed → streaming (60 s) → streamed → retrieving (40 s) → stowed
any outboard state → lost (cut or failure)
```

- **Stream** (order `schiera_cala`): the crew refuses with message 244 if the speed position is above 2, i.e. with
  the ordered speed at 3/4 of full ahead or more:

  ```
  position = floor(4 · ordered speed / full ahead)
  ```

  Otherwise the maneuver starts. The script handler streams the array in 60 s, then sets the bit and sends message
  17. The ordered speed is the boat's (`StazioniMissione::situazione_sonar`): in the Enhanced the shaft-speed orders
  update it too (revolutions × the class's maximum speed).
- **Retrieve** (order `schiera_recupera`): 40 s. The bit is cleared at the end, with message 18: during retrieval the
  array still listens, during streaming not yet.
- **During a maneuver** a second order only gives message 241 or 242.
- **Cut** (order `schiera_taglia`): the array is lost for the whole mission (message 249). A later order gives message
  243. The order works in the Classic and in the Enhanced; in the Enhanced it currently has no key.
- **Failure** (Classic): the “towed array” failure takes the array to lost.
- **Failure** (Enhanced): with the array's efficiency at zero the crew refuses to stream and to retrieve with message 61,
  and an array already streamed stops listening. It stays outboard: it is not lost, and the boat cannot bottom.

The timings are the original's, because they come from the handler scripts. The Enhanced Sonar station uses the same
orders.

**The cable in the Enhanced** (§2.9). When the script sets the bit, the winch pays out the cable:
- TB-16: 790 m at 0.9 m/s, about a quarter of an hour;
- Skat: 800 m at 0.8 m/s.

While the cable is paying out the array already listens, closer to the boat. When the script clears the bit, the array
is stowed at once. An array **lost** in the model stays lost for the mission: the order to stream no longer starts.

### 2.3 Array gain and beam

For a line array (`Antenna::lineare`):

```
DI = 10 log(2 L / λ)                  λ = 1500 / f
θ_3dB = 50.8° λ / L / sin α           at most 2 √(λ / L) radians
```

- `L`: the array length, 73 m for the TB-16.
- `α`: the contact's angle from the array axis. At broadside the beam is narrowest; toward the two ends (**endfire**)
  it widens.
- The bearing error is the beam divided by the square root of the signal-to-noise ratio, never below 0.2°
  (`errore_rilevamento_deg`, `ERRORE_MIN_DEG`).

| Frequency | 50 Hz | 150 Hz | 300 Hz | 1000 Hz |
|---|---|---|---|---|
| TB-16 DI | 6.9 dB | 11.6 dB | 14.7 dB | 19.9 dB |
| BQQ-5 sphere DI (4.6 m) | 0 dB | 3.2 dB | 9.2 dB | 19.7 dB |
| TB-16 beam at broadside | 20.9° | 7.0° | 3.5° | 1.0° |

*Computed from the formulas, with the data in `acustica.toml`. The TB-16 bands are 50, 150, 300 and 1000 Hz.*

Below 300 Hz the array has 5-12 dB more gain than the sphere: that is why it exists. At 1 kHz the two are equal. The
TB-16 LOFAR is the finest on the boat: 0.05 Hz bins integrated for 120 s (chapter C1 §2.2).

### 2.4 Flow noise and deafness

The array's self-noise has the same form as that of every sensor (chapter C1 §2.1):

```
NL_proprio = max(NL_macchina, NL_flusso + 60 log(V / V₀)) − 20 log(max(f, 100) / 1000)   [+ 30 dB above Vmax]
```

| Parameter (`acustica.toml [sensori.tb16]`) | TB-16 | BQQ-5 sphere |
|---|---|---|
| `nl_macchina_db`: machinery, at 1 kHz | 35 dB | 45 dB |
| `nl_flusso_db` at speed `v0_flusso_kn` | 45 dB at 12 kn | 50 dB at 8 kn |
| `velocita_max_kn`: above it, deaf (+30 dB) | 17 kn | 25 kn |
| `baffles_gradi` | 0 | 35° |

Machinery counts for little, because the array is far from the boat. Flow takes over around 8 knots, and from there
the noise rises 60 dB per decade:

| Speed | 5 kn | 10 kn | 15 kn | 17 kn | 18 kn |
|---|---|---|---|---|---|
| TB-16 | 35 dB | 40.2 dB | 50.8 dB | 54.1 dB | 85.6 dB (deaf) |
| BQQ-5 sphere, outside the baffles | 45 dB | 55.8 dB | 66.4 dB | 69.6 dB | 71.1 dB |

*Computed from the formula at 1 kHz, without sea noise. Above 17 knots the TB-16 takes the 30 dB of `SORDO_DB`.*

When bottomed the sensor has no flow noise. At sea state 5 and above, sea noise is added on sensors near the surface:
for the array at most 6 dB at sea state 6 and above, 3.6 dB at sea state 5, decreasing proportionally and vanishing at
150 m depth (`rumore_mare_proprio_db`, chapter C3).

### 2.5 Blind in turns, endfire and straightening

`valuta` (`nucleo/src/acustica.cpp`) penalizes the array's signal excess in three cases:

```
blind:           rate of turn > 0.3 °/s        or   |relative bearing| < 25°      → −30 dB
straightening:   t since end of turn < 120 s                                      → −10 (1 − t / 120) dB
```

- `virata_max_deg_s` = 0.3; `endfire_gradi` = 25; `raddrizzamento_s` = 120. The penalties are `CIECO_DB` and
  `RADDRIZZAMENTO_DB`.
- The **rate of turn** is the unit's true one; with the Enhanced dynamics it comes from the rudder (chapter B1).
- The **end of the turn** is marked by `Missione::avvisi_sonar`: at every step with a rate above 0.3 °/s the time is
  reset.
- The **forward endfire** is the sector of 25° each side around the bow: the array looks toward the boat, which covers
  everything with its noise. The aft endfire hears, but with the wide beam (§2.3).

**Example** (computed with the 688 dynamics, chapter B1). With full rudder the rate of turn reaches about 0.42 °/s at
5 knots and 0.84 °/s at 10 knots; at steady state, with the boat slowing in the turn, it drops to 0.35 and 0.68 °/s.
Blinding the array takes about 23° of rudder at 5 knots and about 11° at 10 knots. At 5 knots the “turn by” order, with
at most 15° of rudder, does not blind it; at 10 knots it does. A course correction of a few degrees, with little rudder,
leaves it hearing.

### 2.6 Port-starboard ambiguity

The array measures the contact's angle from its axis, not which side it is on: the bearing is conical
(`conico = true`). For every detection made with the array, `Missione` also gives the contact the mirror bearing
(`specchio`) about the axis, from own course (`rotta del battello`) and measured bearing (`rilevamento misurato`):

```
specchio = 2 · rotta del battello − rilevamento misurato
```

- The mirror is recomputed at every detection. If the detection comes from a sensor without ambiguity, such as the
  sphere, the mirror disappears.

![The streamed array, the true bearing and the mirror](../figure/schemi/c6_schiera_specchio.svg)
- On the chart and at the stations the contact has two Xs, until the track is solid (`traccia()`).
- In the sonar waterfall the array shows a double trace, because the beam response is the same for the true bearing and
  for the mirror (`nucleo/src/analisi_acustica.cpp`, chapter C5).
- To resolve it you turn: the true bearing shifts consistently with the maneuver, the mirror does not (dossier 02
  §5.2). The game does not resolve it on its own: the captain does, with TMA (chapter C13).

### 2.7 Risks

- **A ship passing astern.** In a collision, if the part of the boat struck is the stern, the propeller or the rudder
  and planes and the array is streamed, the “towed array” system loses all its efficiency (`nucleo/src/collisioni.cpp`,
  chapter E3).
- **A ship's cable** (card S10). A ship streaming its array (§2.10) tows a cable that the engine follows along the wake
  (`Missione::passo_cavi`). The cable is a string of points 5 m apart along the past track of the stern. Since
  October 30, 2026, with acoustics on, the depth along the cable is the true shape from the array model
  (`Missione::profilo_cavo`): the VDS fish's cable from the stern, then the array, which on the Knox hangs from the fish.
  Without the model (in the Classic) the fallback of the fixed SQR-19 figures remains, at the critical angle:

  ```
  sin φ = min(1, v0 / v)                  v0 = 2.2 kn
  quota = min(360 m, 1700 m · sin φ)      lunghezza in pianta = 1700 m · cos φ + 242 m
  ```

  `quota` (depth); `lunghezza in pianta` (length in plan view). Where the bottom is higher, the cable stays one meter
  above it. A submarine passing:
  - with the propeller within half a diameter plus 1 m of the cable, fouls it: propulsion loses 85%, speed stays at 2
    knots, the ship loses its array and hears the boat as in a collision (the K-324 case, 1983);
  - with the hull within 0.5 m, only touches it.

  The player receives message 435 when the cable is within 300 m, 436 if the propeller is fouled and 437 if it has
  touched it.

### 2.8 The AI with the array

For AI units the array bit is set by the scripts. The cable is streamed by the model (§2.9): the AI, like the AI
captain that guides the player in the sandbox, streams only what does not touch the bottom. Damage and messages follow
the same rules as for the player, but only the player receives the messages. With the array streamed:
- submarines trailing in peacetime keep at 6 km instead of 1.2 (`missioni/src/missione_reazioni.cpp`);
- the AI's TMA, after every turn, waits 120 s of straightening before counting the leg (`nucleo/manovre_tma.hpp`), and
  knows when a bearing still has the mirror to resolve.

### 2.9 Depth, bottom and damage (Enhanced)

Only in the Enhanced with acoustics on, for the player and for the AI with the same rule. The model is the disassembler
session's (`nucleo/schiera`), the hookup the runtime session's (`Missione::passo_schiere`).

**The shape.** The long, thin cable lies at the **critical angle**, where weight equals normal drag (Pode's sine-squared
law, dossier 04 §1.5):

```
w cos φ = R sin² φ            R = ½ ρ C_n d v²
flessione della schiera = L · min(1, v_D / v)
```

- `w`: the cable's weight in water; `d`: the diameter; `C_n` = 1.2; `v_D` = 1.2 kn; `flessione della schiera` (array
  droop).
- The TB-16 (9.4 mm cable, 2 N/m) lies about 165 m below the boat at 5 knots and 85 m at 10.
- Slowing down, the array sinks: at low speed it can be below the thermal layer while the sphere is above.
- **Maximum depth:** 700 m for the TB-16, 600 for the Skat. The array goes no deeper; it stays there and is at risk
  (below).

**The lag.** The depth does not change abruptly: it moves toward the equilibrium depth with the cable time constant,
(cable + array) / v, from 60 to 600 s. Slowing down, the array sinks in a few minutes; speeding up, it rises slowly. A
boat that changes depth takes it along.

**Where it listens.** The array's `Ricevitore` (`Missione::ricevitore_acustico`) is at the center of the array, at its
depth, astern on the current course. It carries the streamed cable length and the bottom scraping.

**The bottom.** The profile has 16 points, 10 on the cable and 6 on the array, each with the bottom depth below it
along the wake. A point touches if it is within 5 m of the bottom.
- **Scraping:** the fraction of the array touching adds self-noise (ESTIMATE, dossier 04 §2.1 without figures):

  ```
  NL_sfregamento = 95 + 30 log(v / 5) + 10 log(frazione) + fondo − 20 log(max(f, 300) / 300)
  ```

  `frazione` (fraction) is the fraction touching. The term `fondo` (bottom) is 0 on sand, +6 on rock, −8 on mud.
- **Message:** 396 when the array touches; it comes back only after the array has come clear.

**Cable vibration** (strum). Kármán vortices give two own-ship lines on the LOFAR with the cable streamed:
- the frequency is `f = 0.2 v / d`, about 55 Hz for the TB-16 at 5 knots, plus the second harmonic;
- they are weak own-ship lines (source −2 in `righe_ricevute`), the harmonic 6 dB below the fundamental (ESTIMATE);
- they are in the own-ship line catalog (`righe_proprie`, machine “cable”), in all beams. The station's mask and the
  sonar operator's, player's and AI's, remove them like the other own-ship lines (chapter C5 §2.9). Before
  November 3, 2026 they stayed among the contact's lines and, with a quiet contact, voted “ship”;
- below 2 knots there are none.

**Damage** (dossier 04 §6.3, all **GAME ESTIMATE**). Rolled every minute, with the game's seed:

| Cause | Probability per minute | Outcome |
|---|---|---|
| array on the bottom | 0.15 + 0.02 v (v in knots), double on rock | 30% lost, 70% damaged |
| speed above the maximum (20 knots for the TB-16, 18 for the Skat) | 0.02 per knot over, tripled beyond 6 knots over | damaged; beyond 6 knots over, lost half the time |
| beyond maximum depth | 0.2 | damaged |
| a working bottom trawl within 150 m, with the array's tail no more than 30 m above the net | 0.5 | 60% lost, 40% damaged; message 399 |
| an explosion within 500 m of the array's center | 0.5, at once | lost |

- **Damaged:** it hears 6 dB worse and loses the band above 300 Hz, own-ship lines included. Message 397.
- **Second time:** new damage to an already damaged array loses it.
- **Lost:** the cable goes to zero and the bit is cleared, as in a retrieval (the unit's sonar loses 2). Message 398. It
  cannot be streamed again for the whole mission.

**The nets** (`Missione::passo_reti`). A trawler drags its net only between 2 and 5.5 knots: these are the fishing
vessels and the BMRTs, those of civilian traffic too (chapter E10). The net trails behind at 3 times the water depth,
between 300 and 1500 m, and 2 m above the bottom. The net is also a library source (“Bottom trawl net”): broad hiss
with dense knocks.

**The AI's cable** (`cavo_sicuro_m`). The AI looks at the bottom over the next 800 m of wake and streams at most the
cable whose tail stays 20 m above the shallowest point. It shortens or lengthens the cable at the winch speeds: TB-16
0.9 m/s out and 0.75 in, Skat 0.8 and 0.7. The player always streams the whole cable: in shallow water it is his call.

The failure of the “towed array” system of chapter B3 (efficiency at zero) is another matter and stays as in §2.2.

### 2.10 The VDS and the ships' arrays (Enhanced)

Since October 30, 2026 the AI's ships have their off-hull sonar (dossier 33, by the disassembler session). There are
two types:
- **the VDS** (variable depth sonar): a “fish” lowered astern on a short, heavy cable;
- **the towed array**, like the submarines'.

Both serve to put the ear where the hull cannot reach: away from the machinery and, above all, below the layer. A
Victor III hiding below the layer is not heard by the bow dome; the fish lowered 30 m below it is.

**A single model.** The VDS fish is a “short array” on the cable, with the same cable law as the arrays (§2.9) and the
fish's weight spread over the cable (ESTIMATE). It follows that:
- the depth rises with speed: at 5 knots the fish hangs, at 15 it rises;
- the ordered depth is reached by paying out the cable (`cavo_per_quota_m`), but never beyond equilibrium with the full
  cable nor beyond the system's maximum depth;
- the depth lag is that of the arrays;
- the speeds for streaming and retrieving and the tow speed, above which there is damage, apply as for submarines.

The acoustics hears the sensor at the fish's depth and position (`ricevitore_acustico`): propagation does the rest by
itself, layer included. The fish is far from the machinery: no structural path, and machinery 10 dB below the bow sonar
(ESTIMATE), and the flow noise is the fish's.

| System | Ships | Cable | Maximum depth | Stream / max tow | At 10 knots |
|---|---|---|---|---|---|
| SQS-35 | Knox | 250 m | 180 m (high) | 12 / 20 kn | about 160 m (180 up to 8 kn) |
| Vega | Kara, Krivak II | 150 m | 100 m (medium) | 12 / 18 kn | about 75 m |
| Polinom “Horse Tail” | Udaloy | 300 m | 200 m | 12 / 20 kn | about 180 m |
| Shelon | Grisha III | 200 m | 150 m | 0.5 / 3 kn: dipping, only when stopped | — |
| SQR-18A | Knox, towed by the fish | 1500 m | 360 m | 12 / 20 kn | — |
| SQR-19 TACTAS | Spruance, Perry, Ticonderoga | 1700 m, array 242 m | 360 m | 15 / 25 kn | at most 340 m (the AI, below) |
| Type 2031Z | Type 22 Batch 2 | 1500 m, array 500 m (VLF) | 300 m | 12 / 20 kn | — |

The “at 10 knots” depths are with the full cable: the fish rises with speed (the SQS-35 is at 113 m at 15 knots). The
maximum depths of the SQS-35 and Vega come from the sources; the rest is ESTIMATE (dossier 33 §2). The Krivak III's
Bronza is in the data as a VDS, but the Krivak III is not in the game. Soviet ships have no long arrays: none was found
for 1989, and the Neustrashimy's Zvezda comes later.

**How the ship's AI uses it** (`missioni/src/missione_vds.cpp`), with the same rules as the player (symmetry):
- **streaming:** the ship streams array and VDS by itself, below the streaming speed and with at least 60 m of water
  (ESTIMATE). The array cable is the length that does not touch the bottom (`cavo_sicuro_m`, §2.9). On the Knox the
  SQR-18A hangs from the fish, so the fish is lowered first. It starts only when the desired speed has allowed towing for
  a minute: the Classic's turns make it jump every few seconds, and without this wait the fish went up and down;
- **the array's maximum depth:** the AI shortens the cable so that the center of the array stays 20 m above the
  maximum depth, at the lowest speed of its cycle (drifting at 6 knots the SQR-19 with the full cable would sink to
  600 m). In library scenario S10 the Perry thus keeps the array between 180 and 280 m, and the cable crosses the depths
  above diagonally;
- **the fish's depth:** with a layer, 30 m below it, because the ship has the bathythermograph; without a layer, two
  thirds of the maximum. Never within 30 m of the bottom and never shallower than 20 m. It is reviewed every half minute;
- **retrieve before speeding up:** with the cable out the ship does not exceed the tow speed. If the script wants more,
  it slows to the streaming speed, retrieves and speeds up with the cable in. With a torpedo against it within 15 km it
  speeds up at once, and the fast tow brings the risk of damage;
- **sprint and drift:** 5 minutes drifting at 6 knots (10 minutes stopped for dipping sonars like the Shelon), then 10
  minutes of sprint at the speed that keeps the average the script wants. So the ship gets where it must when it must.
  If the sprint would exceed the tow speed or full ahead, no cycle;
- **the log:** one event per maneuver, “streamed” when the fish reaches depth (with the depth) and “retrieved” when it is
  in, for the debriefing and the replay.

The AI sonar operator classifies on the finest LOFAR among the listening sensors, hence on the streamed array and not
on the bow sonar: the latter hears more in broadband, but does not see the low lines.

The player sees neither the fish nor the enemy array. In the Classic there is none of this, because it needs the
acoustics, and the survey stays 0/110.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| TB-16: 73 m of array | dossier 01 §2.1, dossier 04 §1 | medium |
| DI and beam of a line array | dossier 02 §1.2 [U83] | high for the formulas |
| Flow noise: V₀ = 12 kn, 60 log V | dossier 02 §2.5 | low |
| Deaf above 17 kn | dossier 02 §2.5 (“15-18 kn”), dossier 04 §1.4 | **ESTIMATE** |
| Blind above 0.3 °/s rate of turn | `docs/07` §3.4, dossier 04 §6.2 | **ESTIMATE** |
| Straightening in 120 s | dossier 02 §5.2 (“2-5 minutes”) | **ESTIMATE** |
| Forward endfire blind over 25° | dossier 02 §5.2 (“±20-30°”), dossier 04 §1.7 | **ESTIMATE** |
| Conical ambiguity | dossier 02 §5.2 | high for the concept |
| Streamed in 60 s, retrieved in 40 s, 3/4 limit | original executable | high (for the Classic) |
| The Alfa without an array | dossier 04 §6.4 | high |
| SQR-19 cable: 1,700 m, 242 m, 360 m, v0 2.2 kn | dossier 04 §4 and §6.2 | medium |
| Cable in the propeller: −85%, 2 knots | K-324 case, dossier 04 §2.2 | **ESTIMATE** |
| Critical angle, TB-16 depth (165 m at 5 kn, 85 at 10, ±30%) | dossier 04 §1.5 [FAS-TB16] | medium |
| Droop, maximum depth, maximum speeds, winch | dossier 04 §6.2 | **ESTIMATE** |
| Depth lag (cable + array) / v | dossier 04 §1.5 (the straightening time) | **ESTIMATE** |
| Contact within 5 m, damage per minute, nets, explosions | dossier 04 §6.3 | **GAME ESTIMATE** |
| Scraping 95 dB at 5 kn | dossier 04 §2.1 (without figures) | **ESTIMATE** |
| Cable vibration: Strouhal 0.2 | dossier 04 §1.5 | high (the law), **ESTIMATE** the levels |
| Skat: 200 m, 800 m cable | dossier 04 §3 and §6.2 | **ESTIMATE** |

## 4. Classic and Enhanced

In the Classic the array is the original's (`docs/originale/sensori_e_navigazione.md` §2 and §10.4):
- streamed, it widens the bow listening sector from ±30° to ±90° and raises the unit's sonar by 2;
- there is no ambiguity, no turn effect, no flow noise;
- with the array out or maneuvering, telegraph orders of 3/4 and above and the crash stop ask for confirmation: Enter
  cuts it and gives the order, Esc cancels it. The maximum speed with the array is therefore half of full ahead, for the
  688 and for the Alfa;
- the Alfa has the array, as in 1989;
- a defect is reproduced: retrieving always subtracts 2 from the sonar, even if the array was already stowed.

The 1989 manual speaks of 2/3 speed on the 688 and half on the Alfa; the executable does not distinguish the classes.

In the Enhanced, with acoustics on:
- the array is the `tb16` sensor (`skat` for the third-generation Soviets), with the rules of §2.3-2.6, and has depth,
  bottom and damage (§2.9);
- the cut question is gone, because telegraph orders go to the dynamics (chapter B1): the array can be towed at any
  speed and above 17 knots it is deaf;
- the cut order remains, but the key is missing (§7);
- with the array failed (efficiency zero) the streamed array does not listen (§2.2);
- the Alfa does not have one;
- with the array out the boat does not bottom (chapter B2 §2.9).

## 5. How it shows in the game

- **Sonar (F8)** (Volume 1, §3.3 and §3.6): button 3 streams or retrieves; the panel shows the possible action (DEPLOY
  or RETRIEVE). In the Enhanced button 5 selects the sensor, and the array's waterfall shows the double trace and
  the blind sectors. With the array model (§2.9) the panel shows the depth of the center in parentheses (“RETRIEVE
  (230 M)”), or “ON BOTTOM” or “DAMAGED”, and “LOST” when the model loses it (`app/interfaccia.cpp`).
- **Maneuvering (F4)**, only on the Enhanced 688: the ARRAY light next to the depth drum, off with the array in order or
  stowed, amber on the bottom or damaged, red lost (chapter B1 §5).
- **Chart (F6)** and plotting: the mirror's second X on the bearing, until the track is solid; in the replay the mirror
  is a dashed line.
- **Target bar**: the sensor of the last detection, which can be the array, and the signal excess.
- **Messages**:
  - 17 towed array deployed, 18 retrieved;
  - 241 still deploying, 242 still retrieving, 243 we cut it, 244 cannot deploy it, 249 cut;
  - 61 the towed array is gone: in the Enhanced, the refusal with the array failed;
  - 314 array blind in the turn;
  - 217 we cannot bottom with the array streamed;
  - 435 a ship's cable is close, 436 we are fouled, 437 we touched the cable;
  - Enhanced (§2.9): 396 array in contact with the bottom, 397 array damaged, 398 array lost, 399 a fishing net has
    snagged it.

## 6. Calibration and tests

- `test/prove_sonar_giocatore.cpp` (`sonar:`): “array streamed only below 3/4, maneuvers and cut”; “the array in the
  mission, streamed in 60 s and retrieved in 40 s by the scripts”.
- `test/prove_acustica.cpp` (`acustica:`): “towed array blind while turning and at endfire, bearing error”
  (−30 dB in the turn, −5 dB halfway through straightening, beam narrower than the sphere's); “LOFAR on the tonals
  (towed array against quiet boats)”.
- `test/prove_analisi_acustica.cpp`: “analysis: bearing waterfall (trace, array mirror, blind
  sectors)”.
- `test/prove_sonar_enhanced.cpp`: “sonar enhanced: the sensor changes and the history restarts; the unstreamed array
  gives no lines”.
- `test/prove_schiera.cpp` (`schiera:`): the TB-16 depth as in the table of dossier 04 §1.5; the depth taking minutes,
  slowing down and speeding up; the bottom in shallow water at low speed, never in deep water, and the scraping; cable
  vibration on the LOFAR, only with the cable streamed; at low speed the array below the layer hears what the sphere
  does not; the safe cable in shallow water.
- `test/prove_schiera_missione.cpp` (`schiera nella missione:`): in deep water at 3 knots the array sinks below the
  boat and does not touch; in 200 m of water it touches the bottom, is damaged or lost, and a lost one cannot be streamed
  again; without acoustics (the Classic) no model array; the same seed gives the same history.
- `test/prove_collisioni_missione.cpp`: “S10: the Perry's array cable fouls the propeller of the 688 stopped in her
  wake”.
- `test/prove_libreria_missioni.cpp`: “library S10 ‘The frigate's cable’: half an hour in the deaf cone; in the wake,
  the cable closes badly (Enhanced)”.
- `test/prove_vds.cpp` (`vds:`, `vds nella missione:`):
  - the SQS-35 fish's depth with speed;
  - the ships' suites;
  - below the layer the Horse Tail hears the Victor III that the bow dome does not;
  - the Udaloy lowers the fish below the layer, and the log says so;
  - the Spruance retrieves the SQR-19 before speeding up;
  - on the Knox the SQR-18A sinks behind the fish;
  - the stopped Grisha lowers the Shelon and hauls it up before getting under way;
  - the Perry does sprint and drift with the script's average;
  - with the desired speed jumping, the Kara does not go up and down (one event per maneuver);
  - the Perry holding the Alfa for half an hour classifies it at least POSSUB;
  - in the Classic no fish and no model array;
  - in shallow water the ship lowers nothing.

## 7. Known limits and planned work

- The array lies astern on the current course: it does not follow the wake and does not stay curved after a turn. The
  bottom is read along the same straight line. The straightening of listening remains a fixed time (120 s for the
  TB-16, 150 for the Skat), not `k (cavo + schiera) / v` as `docs/07` §3.4 asks; the depth, on the other hand, already
  has that lag.
- `docs/07` §3.4 puts the knee of the TB-16 flow noise at 8 knots; the data have `v0_flusso_kn` = 12, with a flow noise
  that exceeds the machinery around 8 knots.
- Streaming and retrieval take 60 and 40 s, the original's. `docs/07` §3.1 proposes 14-17 minutes at the winch, with
  a transient at the start and at the end: it is not there.
- The forward endfire is fixed at 25°; dossier 04 §1.7 makes it grow with speed.
- The TB-23 has the shape data (`[schiere.tb23]`) but no class carries it.
- The ships' arrays and VDSs (§2.10) are AI only and the player does not see them: neither the fish's depth nor the
  enemy array appears on the chart or in the analyzer. Tow speeds, cables and weights are almost all ESTIMATE
  (dossier 33 §4); the SQR-19 is carried by the whole Perry, Spruance and Ticonderoga classes, and the VDS by the whole
  Knox class, even the units that did not have it in 1989.
- The Skat is entirely an ESTIMATE, including its maximum depth of 600 m.
- In the Enhanced the `schiera_taglia` order exists and works, but the interface has no key to give it. **Planned**
  from the app.
- An array failure in the Enhanced (efficiency zero, for example after a collision astern) makes the crew refuse to
  stream and retrieve, and the streamed array stops listening. The failure is all or nothing: a reduced but nonzero
  efficiency does not change listening. No automated test pins this behavior down yet.
- The player always streams the whole cable: he cannot choose its length. The safe cable exists only for the AI.
- **Planned** (roadmap item 20, `docs/07` §3): the array that follows the wake and stays curved after turns, the noisy
  winch, cable fatigue, the cable in your own boat's propeller, the emergency cut with its own key.

## 8. References

- Code: `nucleo/sonar_giocatore.hpp` and `nucleo/src/sonar_giocatore.cpp` (`StazioneSonar`), `nucleo/acustica.hpp` and
  `nucleo/src/acustica.cpp` (`Sensore`, `rumore_proprio`, `indice_direttivita`, `larghezza_fascio_deg`, `valuta`),
  `nucleo/src/analisi_acustica.cpp` (the beam response with the mirror), `missioni/src/missione.cpp`
  (`sensori_acustici`, `ricevitore_acustico`, `avvisi_sonar`, the mirror bearing),
  `missioni/src/missione_collisioni.cpp` (`cavo_di`, `punti_cavo`, `passo_cavi`), `nucleo/src/collisioni.cpp`,
  `app/interfaccia.cpp` (button 3, cut confirmation), `app/partita.cpp` (messages 435-437).
- The VDS and the ships' arrays: `missioni/src/missione_vds.cpp`, the dossier `docs/ricerca/33_vds_schiere_navi.md`.
- Depth, bottom and damage: `nucleo/schiera.hpp`, `nucleo/src/schiera.cpp`, `missioni/src/missione_schiera.cpp`
  (`passo_schiere`, `danneggia_schiera`), `Missione::passo_reti` and `Missione::ricevitore_acustico` in
  `missioni/src/missione.cpp`; scraping in `nucleo/src/acustica.cpp` (`rumore_sfregamento_db`), vibration in
  `nucleo/src/analisi_acustica.cpp`.
- Data: `data/motore/acustica.toml` (`[sensori.tb16]`, `[sensori.skat]`, `[schiere.*]`, `[suite]`,
  `[sorgenti.rete_strascico]`), `data/motore/testi/messaggi_bordo.tsv`.
- Research: dossier 04 (all, in particular §1.4-1.7, §2 and §6); dossier 02 §1.2, §2.5 and §5.2; dossier 01 §2.1.
- Design: `docs/07_towed_array.md`; `docs/originale/sensori_e_navigazione.md` §2 and §10.4; `docs/00_ROADMAP.md`
  item 20; `docs/11_comandi_e_stazioni.md` §10.
- Volume 1: `1_uso/03_sonar.md` §3.6. Volume 2: chapters B1, B2, B3, C1, C3, C5, C13, E3 and E10.
