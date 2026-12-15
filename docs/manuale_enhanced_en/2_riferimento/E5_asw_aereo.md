# E5. Airborne ASW

*Authors: kit (draft), runtime (code review). Review of 04/11/2026 (shoot-down limit). Status: reviewed (runtime,
27/10/2026), editor: kit.*

## 1. What it is for

It decides how ASW helicopters and maritime patrol aircraft hunt, and what the boat hears and sees of them. An
aircraft arrives over an area, lays its sonobuoys in a pattern, listens, confirms with active buoys, dipping sonar or
MAD, and attacks with a parachute-retarded torpedo or with depth bombs. Every step follows its country's doctrine: the
Americans with directional and active buoys, the Soviets with fields of omnidirectional buoys and with less success. The
boat does not see the hunter coming, but it is given away by the buoy splashes, the pings, the rotor passing overhead,
the smoke markers. Airborne ASW wins with a fresh datum, against a noisy boat or one on the surface; against a slow,
deep, quiet SSN it rarely wins.

## 2. The model

The code is in three parts:
- `nucleo/asw_aereo.hpp` and `nucleo/src/asw_aereo.cpp`: data, buoys, buoy patterns, MAD, the dipping sonar cycle
  and each aircraft's controller (`ControlloreAsw`). A pure module: random draws use the mission's `caso_asw_`
  stream;
- `nucleo/acustica_asw.hpp` and `nucleo/src/acustica_asw.cpp`: buoys and dipping sonar as receivers in the sonar
  equation (chapter C1), the aircraft as a source, the transients;
- `missioni/src/missione_asw.cpp`: the mission, which carries out the controller's actions and gives it its perception.

The data are in `data/motore/asw_aereo.toml` (from `tools/pipeline/asw_aereo.py`): 17 buoys, 4 markers, 4 dipping
sonars, 11 platforms, the crew and difficulty multipliers, the probabilities and the patterns. Every entry carries its
source, its confidence and the list of its estimates. The complete table is in Appendix G8.

**The principle.** Acoustic detection stays with the acoustic engine: the controller only receives “buoy N hears
something at this level, on this bearing.” There is no parallel die roll for detection. MAD, on the other hand, is
geometry and magnetism, and lives in the ASW module.

### 2.1 The platforms

<!-- generato: mezzi_asw -->
| Aircraft | Side | Sensors | Default load | Weapons | TOS at 0 nm (h) | Crew |
|---|---|---|---|---|---|---|
| SH-60B Seahawk (LAMPS III) | NATO (USA) | buoys (8 channels), MAD, APS-124 radar | 15 SSQ-53B, 5 SSQ-62B, 4 SSQ-41B, 1 SSQ-36 | 2 Mk 46 | 4.0 | average |
| SH-2F Seasprite (LAMPS I) | NATO (USA) | buoys (4 channels), MAD | 9 SSQ-41B, 5 SSQ-47B, 1 SSQ-36 | 2 Mk 46 | 2.5 | average |
| SH-3H Sea King | NATO (USA) | dipping sonar AQS-13B, buoys (4 channels), MAD | 6 SSQ-53B, 2 SSQ-62B, 2 SSQ-41B | 2 Mk 46 | 3.0 | average |
| Hkp 4 (Vertol 107) | Sweden (neutral; on the NATO side in the game) | dipping sonar HS-73 | — | 2 Tp 42 | 2.5 | average |
| Lynx HAS.3 | NATO (United Kingdom) | MAD, Sea Spray radar | — | 2 Sting Ray | 2.0 | average |
| SH-60F Ocean Hawk | NATO (USA), from 1990 | dipping sonar AQS-13F, buoys (4 channels) | 4 SSQ-53B, 2 SSQ-62B | 2 Mk 46 | 3.5 | average |
| P-3C Orion | NATO (USA) | buoys (16 channels), MAD, APS-115 radar | 45 SSQ-53B, 10 SSQ-41B, 5 SSQ-77A, 9 SSQ-62B, 3 SSQ-36, 3 SSQ-57A | 4 Mk 46 | 8.1 | expert |
| S-3A Viking | NATO (USA) | buoys (16 channels), MAD, APS-116 radar | 40 SSQ-53B, 6 SSQ-41B, 8 SSQ-62B, 2 SSQ-36, 3 SSQ-57A | 4 Mk 46 | 5.0 | average |
| S-3B Viking | NATO (USA) | buoys (16 channels), MAD, APS-137 radar | 38 SSQ-53B, 4 SSQ-41B, 4 SSQ-77A, 8 SSQ-62B, 2 SSQ-36, 3 SSQ-57A | 4 Mk 46 | 5.0 | expert |
| Ka-25PL Hormone-A | Warsaw Pact | dipping sonar VGS-2, buoys (18 channels), Initsiativa-2K radar | 36 RGB-NM, 3 RLB | — | 1.33 | poor |
| Ka-27PL Helix-A | Warsaw Pact | dipping sonar VGS-3, buoys (18 channels), MAD, Initsiativa-2KM radar | 36 RGB-NM-1 | — | 2.0 | average |
| Be-12 Mail | Warsaw Pact | buoys (18 channels), MAD, Initsiativa-2B radar | 32 RGB-NM | 1 AT-1 | 5.5 | average |
| Il-38 May | Warsaw Pact | buoys (24 channels), MAD, Wet Eye radar | 144 RGB-1, 10 RGB-2 | 2 AT-2, 10 PLAB-250 | 10.3 | poor |
| Tu-142MK Bear-F | Warsaw Pact | buoys (24 channels), MAD, Korshun radar | 66 RGB-75, 44 RGB-15, 10 RGB-25, 10 RGB-55A | 3 AT-2 | 14.0 | average |
<!-- fine: mezzi_asw -->

Source: `data/motore/asw_aereo.toml [mezzi.*]`. The 1989 SH-60B has no dipping sonar, even though the manual of the
original lists one (dossier 17 §2.1). Some platforms have alternative loads (`carichi`): the P-3C “sosus”, “barriera”
(barrier) and “guerra” (war); the Tu-142MK “eco” (echo), with 200 MGAB explosive charges; the Ka-27PL “kiev_1987”; the
Be-12 “ricerca” (search), without the AT-1 and with 40 buoys.

**The Be-12 load** comes from the calibration of 27/10/2026 (**ESTIMATE**, `tools/pipeline/asw_aereo.py`). The
historical field of 60-70 RGBs is laid by the pair (dossier 17 §9 [ART-Be12], high-confidence source), hence 32 buoys
per aircraft with the AT-1. With 60 buoys per aircraft the pair laid 113 of them and detection rose to 0.73, above the
dossier's band (§6).

**Time on station** (TOS, dossier 17 §6.8):

```
TOS(d) = tos_base_h − d_nm / tos_nm_per_h
```

`d` is the range of the area (or of the datum) from the base. A P-3C 500 nm from Keflavik stays on station 8.1 −
500/165 = 4.1 hours. Half an hour before the end (`riserva_h`) the aircraft goes into relief: it reports the contact
and returns to base. Once out of buoys and weapons, with no sonar and no buoys listening, it returns to base as well.

### 2.2 The sonobuoys

A buoy (`Sonoboa`) descends by parachute at 30 m/s (34 for the RGB-1), hits the water, lowers its hydrophone to its
depth and settles. Settling time depends on depth (`stabilizzazione_s`, dossier 17 §4.1): 100 s at 30 m, 125 s at
60 m, 160 s at 120 m, 240 s at 300 m, interpolated. Soviet buoys have a fixed time where the dossier gives one (RGB-NM:
90 s). Then the buoy listens until the end of its life.

| Buoy | Function | Depth (m) | Life | Nominal range (km) | Max sea state | Failure |
|---|---|---|---|---|---|---|
| SSQ-41B LOFAR | passive omni | 18 / 305 | 1-8 h | 5.6 | 9 | 5% |
| SSQ-53B DIFAR | passive directional, σ 7° | 27 / 305 | 1-8 h | 7.4 | 6 | 5% |
| SSQ-77A VLAD | passive directional, σ 7° | 152 / 305 | 1-8 h | 9.3 | 9 | 5% |
| SSQ-47B | active, ping every 10 s, range only | 18 / 244 | 30 min | 1.5 | 9 | 5% |
| SSQ-62B DICASS | command-activated active, range and bearing | 27 / 122 / 457 | 30 min | 1.8 | 9 | 5% |
| RGB-NM, RGB-NM-1 | passive omni, with a 12 s threshold | 20 (NM-1 down to 100) | 6 h | 2.7 | 3 | 25% |
| RGB-1 | passive omni, 10 s threshold | 35 / 70 | 3 h | 2.8 | 9 | 25% |
| RGB-2 | passive directional, σ 6° | 20 | 45 min | 1.75 | 9 | 20% |
| RGB-75 | passive omni infrasonic (2-60 Hz) | 150 | 5 h | 1.0 | 2 | 20% |
| RGB-15 | passive omni | 150 | 2 h | 0.75 | 9 | 20% |
| RGB-25 | passive directional, σ 6° | 150 / 50 | 1 h | 2.0 | 2 | 20% |
| RGB-55A | command-activated active, range | 150 | 1 h | 5.0 | 9 | 20% |

Source: `asw_aereo.toml [boe.*]`, dossier 17 §4.1-4.2. The nominal range is used only to lay out the patterns: the
real detection is done by the sonar equation. The other entries: SSQ-57A (calibrated, for ambient noise), SSQ-36
(bathythermograph: gives the layer depth), MGAB (215 dB explosive source for the RGB-15 echo), RLB “Poplavok-1A”
(radar beacon that marks the spot).

**The active buoys.**
- The SSQ-47B pings on its own every 10 s from the moment it activates, each one independently, even if no channel of
  the aircraft is monitoring it. Range is measured only by the monitored buoys.
- The DICASS and the RGB-55A ping on command.
- The DICASS has 100 ping-seconds of energy (dossier 17 §4.1). Each command uses up the pulse length (0.25 s, from the
  sensor in `acustica.toml`): that makes 400 pings. Once the energy is gone, the controller commands another buoy.
  With one command every 30-60 s the limit is not reached within the buoy's 30-minute life (`ping_disponibile`,
  `DatiBoa::impulso_s`).

**What happens to the buoy:**
- **drift**: at the “realistic” and “perceived threat” difficulties the buoy drifts at 0.5-2 knots in a random
  direction (dossier 17 §4.1, ESTIMATE);
- **failure**: at every difficulty except “easy”, one buoy in 20 (US) or in 4-5 (USSR) does not work;
- **the sea**: above `mare_max` the buoy does not listen. The RGB-NM and NM-1 are lost above sea state 3, the RGB-75
  and RGB-25 above sea state 2, the SSQ-53B above sea state 6 (dossier 21 §8, points 4 and 5);
- **channels**: the aircraft monitors at most `canali_boe` buoys at a time (4 for the SH-3H and SH-60F, 8 for the
  SH-60B, 16 for the P-3C and S-3, 18 for the Ka-25, Ka-27 and Be-12, 24 for the Il-38 and Tu-142), the most recent ones.
  The others remain in the water, but their detections do not get through.

**Listening** (`ascolta_boe`, every 5 s): for every monitored buoy and every nearby source (the target submarines,
plus ships and biologics within 30 km as false alarms; pairs out to 40 km), the engine computes the signal excess. With
SE ≥ 0 the buoy reports a detection: for directional buoys the bearing with the sensor's error, for active buoys the
range. Soviet buoys transmit only a signal that stays above threshold for 10-12 s (`SogliaBoa`): a splash, a ping or a
fast pass does not make them talk (dossier 17 §4.2).

**Spontaneous false alarms.** Every monitored buoy produces a few per hour (0.02-0.03 for US buoys, 0.15-0.5 for
Soviet ones), multiplied by the crew and platform factors (the Il-38 × 3, §2.10). A false alarm is a weak detection
with a random bearing.

### 2.3 The dipping sonar

The cycle (`CicloDip`, dossier 17 §6.4-6.5) has six phases:

```
approach → lowering → listening → ping → raising → jump to the next station
```

| Phase | AQS-13B (SH-3H) | VGS-3 (Ka-27) |
|---|---|---|
| hover | 12.2 m | 30 m |
| approach | 45 s | 45 s |
| lowering and raising | 2 m/s | 2 m/s |
| listening while tracking | 30-60 s | 180-240 s |
| ping | 3-4, every 8 s | 2-3, every 15 s |
| active with no contact | always | 1 time in 10 |
| search station | 900 s | 420 s |
| jump | 18.5 km in search, 9.3 km in prosecution | 5 km |

Source: `asw_aereo.toml [sonar_immersione.*]`; there are also the SH-60F's AQS-13F (cable down to 442 m) and the
Ka-25's VGS-2. At a search station, listening fills the time that is left. A contact during listening moves the cycle
straight to the pings (`forza_attivo`).

The transducer depth comes from the layer given by the bathythermograph: half the time 20 m above it, half the time
30 m below it (the operator does not know at what depth the boat is, ESTIMATE); with no layer, at 60 m.

**When the sonar is not dipped** (`dip_possibile`, dossier 21 §8 point 6):
- above sea state 5, or at sea state 5 with waves over 3 m for the AQS-13;
- with wind over 35 knots (30 for the VGS-2);
- with a thunderstorm within 5 miles;
- at night for the Ka-25 and Ka-27 (before 6:00 and after 19:00 local, `notte_asw`), which then use buoys only;
- for the SH-3H at 40 °C, because it cannot hold the hover.

**Example.** An SH-3H in prosecution dips the AQS-13B to 60 m: approach 45 s, lowering (12.2 + 60) / 2 = 36 s,
listening 30-60 s, 3-4 pings in 24-32 s, raising 36 s. A station lasts about three minutes, then a 9.3 km jump.

### 2.4 MAD

The magnetic anomaly detector sees the iron of the hull at a few hundred meters, at any depth and even when the boat
is bottomed. Its range follows the OPTEVFOR model (dossier 17 §6.3; `portata_mad_m`):

```
R50 = F · 376 m · (D / 4000)^⅓ · (0.1 / N)^⅓
P(r) = Φ((R50 − r) / (0.2 · R50))
```

- `D`: submerged displacement in tons (`[dislocamenti]`: 6,900 for the 688, 3,200 for the Alfa);
- `N`: magnetic noise in gammas, 0.1 as baseline. At sea state 4-5 the range drops to × 0.8, from sea state 6 to
  × 0.6 (dossier 21 §8 point 7; `rumore_mad_col_mare`);
- `F`: the platform's sensor factor (1 for the Americans, 0.9 Ka-27 and Il-38, 0.75 Tu-142, 0.7 Be-12) times the hull
  factor (0.65 for the titanium Alfa, ESTIMATE). The Be-12 factor was 0.9 until the calibration of 27/10/2026: with
  MAD at 85 m, MAD alone swept a fifth of the field's area, whereas dossier 17 §9 gives it 0.01-0.02 (**ESTIMATE**);
- `r`: the slant range between the sensor and the boat. The helicopters' towed MAD hangs halfway down the cable below
  the aircraft.

The sensor follows each pass and draws only once, at the point of closest approach. MAD works with the aircraft below
600 m altitude, against targets deeper than 3 m.

**Example.** A P-3C at 76 m over a 688 at 150 m: R50 = 376 · (6900/4000)^⅓ = 451 m. The altitude-depth difference is
226 m, so the swept swath is ±390 m wide. Against an Alfa the R50 drops to 227 m: at 150 m depth the P-3C almost never
detects it.

A MAD confirmation gives the position directly below the aircraft with a 250 m error, and a smoke marker on the spot.

### 2.5 The buoy patterns

![Six sonobuoy patterns, with the game's points](../figure/schemi/e5_schemi_boe.svg)

`posa_schema` gives the points of a pattern in flight order, from the datum, its age, the estimated course and speed
and the buoy's range. Datum uncertainty grows as `r(t) = r0 + u·t` (dossier 17 §5.2). The choice of pattern is a
probability table for each situation (§7.3 of the dossier; `[schemi.*]`):

| Side | Situation | Patterns and probabilities |
|---|---|---|
| US | area search | barrier 0.6, field 0.4 |
| US | fresh datum, course unknown | circle 0.6, wedge 0.4 |
| US | fresh datum, course known | chevron 0.6, trap 0.4 |
| US | medium datum (15-60 min) | trap 0.5, circle 0.3, barrier 0.2 |
| US | old datum (over 1 h) | barrier 0.7, field 0.3 |
| US | single DIFAR contact | wedge 0.5, cross 0.5; at long range: along the bearing |
| US | fix | DICASS box 0.7, MAD pass 0.3 |
| US | contact lost | circle 0.5, trap 0.5 |
| USSR | arrival on station | barrier 0.7, checkerboard 0.3 (Tu-142: field) |
| USSR | datum | circular barrier (if the ring closes, otherwise field) |
| USSR | buoy reacting | circular barrier 0.6, tight barrier 0.4 |
| USSR | contact lost | circular barrier 0.6, intercept 0.4 |

The drop error follows a Rayleigh distribution with the crew's mean: 91 m expert, 183 m average, 366 m poor (dossier
17 §7.4). Fixed-wing aircraft do not stop over the points: they drop whatever passes beneath them and head for the
one most convenient from the nose. The Be-12 drops at most one buoy every 2 minutes in area search.

### 2.6 The state machine

Every aircraft has a controller that thinks every 5 s (`pensiero_s`) with the 11 states of dossier 17 §7.1:

| Code | State | What it does |
|---|---|---|
| T | transit | goes to the area or to the datum, high and fast |
| R | search | search pattern or dips in line; re-lays a pattern every 10 minutes at most, if it has no buoys listening |
| D | datum | having arrived over the datum, picks the pattern or the dip spiral; after twice the loss time without contact it goes to P |
| K | contact | a detection: confirms it with buoys, active dip or MAD, or discards it |
| L | localization | tightens the error: DICASS box, dip on the fix, active buoys commanded every 30 s; without directional buoys (the SH-2F) the omnis and SSQ-47B trilateration (§2.6.1) |
| I | trailing | follows the target without attacking: in peacetime, on reconnaissance, or without weapons |
| A | attack | flies to the point and drops |
| V | verification | waits out the torpedo's run (6-9 min) |
| P | lost | dip spiral, jump ahead or pattern; gives up after an hour |
| C | relief | fuel or load exhausted: hands over the contact and returns to base |
| X | return | goes back to base |

**The transitions** (§7.2 of the dossier; `[probabilita.*]`, all ESTIMATES). A probability “P within a window of T
seconds” becomes a per-step hazard (`probabilita_passo`):

```
p_step = 1 − (1 − P)^(dt / T)
```

| Transition | US | USSR |
|---|---|---|
| K → L, confirmation within 10 min | 0.7 | 0.5 |
| L → A or I, fix within 10 min (error ≤ 914 m) | 0.7 | 0.5 |
| K discards a real submarine | 0.05 | 0.1 |
| K believes a false contact | 0.03 | 0.15 |
| I hands the contact over to the ships | 0.5 | 0.16 |
| P: dip spiral instead of the jump | 0.5 | 0.6 |
| A: attack from the hover (US) / another aircraft of the group attacks (USSR) | 0.4 | 0.7 |

With no detections for 10 minutes (divided by the crew's loss factor) the contact is lost. With a 5 s step, the
American confirmation is worth about 1% per step: on average the contact is confirmed in 7 minutes. A false contact is
judged only once, after 1-10 minutes because of the crew delay: if the crew believes it, they chase nothing (as in the
Falklands); if not, the source is discarded for 30 minutes and the previous work resumes. With the track confirmed,
the operator recognizes a ship or a biologic from the lines, and ignores it.

**Groups.** Ka-27s fly in line abreast 3-3.5 km apart when searching with the dip (`distanza_gruppo_m`); the Be-12
always in pairs. In the attack, a Soviet helicopter of the group hands the contact to a wingman that is already armed,
instead of attacking itself.

#### 2.6.1 Localization without directional buoys: LAMPS I

A platform with no directional buoys in its load, neither DIFAR nor DICASS, localizes the way LAMPS Mk I did
(dossier 37). Today that is the SH-2F, with 9 SSQ-41Bs and 5 SSQ-47Bs. The steps:
1. **Omnis hearing together.** SSQ-41Bs that hear the same contact within 90 s give the average of their positions,
   weighted by the signal (10^(dB/20)). The error is the buoy's range divided by the number of buoys, at least
   1,200 m: with two buoys it drops below the 2 nm of the fix pattern.
2. **The SSQ-47B box.** The American fix pattern (a box of 4 active buoys 1.5 kyd on a side at 70%, MAD pass at 30%)
   falls back on the SSQ-47Bs when there is no DICASS.
3. **Trilateration.** The ranges from the SSQ-47Bs read together, within 8 s (the controller thinks every 5 s), are combined by least squares
   on the differences of the circles:
   - with three or more buoys not in a line, the error is twice the residual plus 100 m, and below 914 m a fix is possible;
   - with two buoys the intersection closest to the track is chosen, with at least 1,200 m of error.

Before 31/10/2026 the track stayed on the first omni that heard (5.6 km error), and the SH-2F never reached a fix.
There is no ASK-22 data link with the ship: the controller processes by itself what in 1989 the ship processed.

#### 2.6.2 MAD alone: the MATCH Lynx

The Type 22's Lynx HAS.3 (dossier 38) has neither buoys nor sonar: the contact is given to it by the ship, with its
own sonar, and that is the British MATCH doctrine (*Medium-range Anti-submarine Torpedo Carrying Helicopter*). A
platform like this, with MAD and with no buoys or sonar on board (`solo_mad`):
- **searches with MAD** already over the datum and on the contact, not only during localization: in a sunflower pattern
  around the point the ship passes it, out to a 6 km radius;
- **receives the ship's contact** continuously: a `contatto_nave` cue (every 45 s in the Type 22 test) during contact,
  localization or trailing updates the track (point, time, course and speed) without starting over;
- **flies its MAD passes over the fix in a cloverleaf**: it heads for the point and crosses it below 150 m, flies
  straight on to 1,500 m and turns back toward it, and the turn rotates the axis. This way MAD closes one pass and
  opens another. With headings fixed at 45° (the first version, 31/10/2026), at 90 knots the turn radius of about
  900 m took it 700-800 m from the target, and one leg in two was a chord;

  ![The Lynx's MAD passes over the fix: today's rule and the old version](../figure/schemi/e5_quadrifoglio.svg)

- **attacks with the Sting Ray** after the MAD fix: in the Type 22 test, fix at 630 s and launch at 635 s.

#### 2.6.3 The Swedish Hkp 4

The Swedish Navy's Hkp 4 (Vertol 107) has the HS-73 dipping sonar and two Tp 42 torpedoes, with no buoys and no MAD.
It hunts with the dip like the Sea Kings. In 1989 Sweden was neutral: in the game the helicopter is on the NATO side,
but the Baltic and fjord missions (S16, S18) put it with the coastal country's side, which is neutral.

### 2.7 The cues

The controller heads for a datum when it receives a cue (`Cue`), with the position, the time and the uncertainty:
- **from the mission**: the mission's `aereo_asw` key, or `data/missioni/asw/<ID>.lua` for the original missions,
  gives the area, the base, the assumed course and a list of cues (`sosus`, `nave_colpita`, `siluro_sentito`,
  `radar_esm`, `contatto_nave`, `immersione_vista`, `zona`); the script can issue a new one with
  `cue_asw(u, aereo, x, y, ...)`;
- **from the original's script**: when the helicopter goes to the target (`GOTO_TGT`), the point becomes a 1 nm
  datum, “ship hit” if the target had been hit;
- **from the aircraft's radar**: a mast or a surfaced boat seen on radar is a 500 m fresh datum;
- **from the AI's forces and reactions** (chapter E6 §2.8 and §2.10): a contact report with the position of a
  submarine or of an unknown, once it reaches the aircraft, becomes a 1,852 m datum at the time of the fix; an ally
  detected, attacked or sunk within 60 km immediately gives a 1,852 m datum on the spot. If the report is the fix of a
  submarine that transmitted, the datum is as wide as its error, 65 or 185 km (chapter E6 §2.8). The branch is tested
  on a purpose-built scene; how often it triggers in a real game and what it yields has not been measured (chapter E6
  §7).

### 2.8 Weapons and the attack

The aircraft attacks only **in wartime**, with the weapons on board, and with a fix within 914 m. It attacks only a
submarine: a buoy track that ends up on a ship, a merchantman for example, is not attacked (fix from the sandbox
scenes, 27/10: in S5, with seed 2, an SH-60B launched its Mk 46 at the friendly merchantman). In the sandbox the side's
ROE apply (`Missione::roe_parte`, chapter E6 §2.17): with weapons free the aircraft drops, with weapons tight it hunts
without dropping. The weapon is the first available in
this order: Mk 46, APR-2, UMGT-1, AT-2, AT-1M, PLAB-250, PLAB-50; then the others on board, such as the AT-1 of the
Be-12 and the Ka-25 (`ControlloreAsw::arma_adatta`). A weapon with a minimum water depth (the AT-1, under 60 m) is not
used over shallower bottoms.

- **The aim point**: 366 m (400 yd) ahead of the submarine along the estimated course (dossier 17 §6.2), from the
  position predicted now, with the crew's drop error; from the hover over its own contact the error is halved.
- **The stale fix**: if the uncertain distance traveled since the fix exceeds the Mk 46's 1,463 m (1,600 yd)
  acquisition range, the aircraft does not drop: it goes back to localization.
- **Friendly areas** (chapter E6 §2.9; `Missione::sgancio_vietato`): with the drop point inside the operating area of
  a friendly submarine, or in the one the radio has declared to the player, the crew does not drop. The exceptions are
  a contact classified by class, and the friendly-fire P in the first hour after an enemy attack on the side, drawn
  once per pair (`ignora_zona_amica`).
- **The torpedo** enters the water by parachute over the point, at 15 m, and runs with the Enhanced model (chapter
  D1). A marker marks the spot.
- **Water entry in a seaway** (dossier 21 §7.4): the air-launched torpedo fails in 3% of cases up to sea state 4, 6%
  at sea state 5, 10% at sea state 6, 25% above. There is a splash, but no torpedo.
- **PLAB bombs** sink at 3.5 m/s and detonate at 100 m: 120 kg for the PLAB-250, 30 kg for the PLAB-50 (ESTIMATE).
  They hit the nearest submarine within 100 m with the explosion physics (chapter E1).
- **Verification**: after 6-9 minutes, if the contact is still there, a new attack or a new fix; if the hit went home,
  the search resumes.

### 2.9 Peace, crisis and war

The situation comes from the mission configuration, then from the career block. An aircraft with no configuration
and no career block is at war, like the 1989 missions. With the Enhanced forces the situation can escalate during the
mission (a provocation, a declared war, the starting situation set per side in the sandbox), but never de-escalate:
at every thinking step the controller takes the one its side knows it has with the other (`situazione_nota`), if it
is more serious. Targets: those in the configuration, otherwise the other side's submarines.

- **In peacetime and in a crisis** no weapons are launched (dossier 17 §5.5). The contact is trailed (state I). In
  peacetime an American aircraft with a SUS Mk 84 drops it on the point: this is the “simulated attack.” Without a
  SUS, a report.
- **On reconnaissance** (`missione = "ricognizione"`) no weapons: the aircraft lays an active buoy on the fix, has it
  ping every minute (the player hears it too) and passes on the coordinates every 5 minutes. A friendly player
  receives the contact with its position (message 389). This is the marker buoy of mission 7.
- **INCSEA** (chapter E6 §2.11, **ESTIMATE**): outside wartime the aircraft does not descend below 500 feet within
  1 nm of a ship of the other side. From 2 nm it climbs to 600 feet, 182 m (`quota_minima_m`); a hovering helicopter
  with its dipping sonar down does not climb. A violation goes into the log as `incsea`.
- **A neutral aircraft** (the coastal country's side, the Norwegian Orion in S23) hunts and observes, but never
  launches anything: neither weapons nor SUS. It does lay passive buoys.
- **An aircraft with no configuration and no entry** in the mission takes the mission's situation (the career
  block), like the ships.
- **In wartime**: the attack, and navigation lights off while hunting (in transit, in relief and returning to base
  they stay on).
- **The radar** (`ComandoVolo::radar`, read by `passo_elettronica` since 04/11/2026): while hovering with the sonar
  down it is always off. The controller wants it on in transit, in search, over the datum and on a lost contact; on a
  sonar contact, while trailing, in the attack and when returning to base it switches it off, unless it has seen a
  mast or a surfaced boat in the last 20 minutes (dossier 11 §6.2). When it is on, EMCON decides (C10 §2.6): its
  intermittent sweeps too.

### 2.10 Crew and difficulty

| Crew | Drop error | False alarms | Delay | Contact loss |
|---|---|---|---|---|
| expert | 91 m | × 0.7 | × 0.7 | × 0.7 |
| average | 183 m | × 1 | × 1 | × 1 |
| poor | 366 m | × 1.5 | × 1.5 | × 1.5 |

| Difficulty (option K) | Detection | Crew | Failed buoys | Drift |
|---|---|---|---|---|
| easy | × 0.5 | poor for all | no | no |
| normal (default) | × 1 | average for all | yes | no |
| realistic | × 1 | the platform's own | yes | yes |
| perceived threat | × 1, Soviets × 5 | the platform's own | yes | yes |

Source: `asw_aereo.toml [equipaggi]` and `[difficolta]`, dossier 17 §7.4 and §10.3. The detection multiplier applies
to the confirmation and fix transitions, not to the acoustics. At “easy” the crew announces the ASW aircraft on
station (message 380), and there are no night operations (key `notte = false`): at night, before 6:00 and after
19:00 local, the aircraft is recalled and returns to base (`Missione::pensa_asw`, fixed on 27/10/2026). The same
option governs the ships' guns (chapter E4).

The Il-38 has two multipliers of its own (calibration A6.2): confirmation × 0.08 and buoy false alarms × 3. They
reproduce the “8-10 times worse” than the P-3C (dossier 17 §9), which comes from the processing of the “Berkut”
system, not from the buoy load.

### 2.11 The embarked helicopter

A ship with an ASW helicopter in its model (the Perry and the SH-60B, the Knox and the SH-2F, the Type 22 and the
Lynx) launches it beyond the reach of its own tubes, with a contact on a submarine within 60 km: it is a ship's weapon
like the ASW torpedo (chapter E6). From then on it is an ASW aircraft like the others, with the controller, the buoys,
the MAD and the weapons. Above sea state 5 it does not take off from the deck (above sea state 4 for the SH-2F and
Ka-25; `missione_antisom_navi.cpp`). If the mission already has a helicopter on that ship, another one is not created.

Ships that direct their helicopter (the Lynx, §2.6.2) pass it the contact continuously, as a `contatto_nave` cue.

The aircraft's contacts are in their contact list, like the ships'. They are visible to the sandbox spectator and in
the contact history of the replay.

### 2.12 Failed sensors (God's-eye slide)

A failure of the aircraft's sensors, the `sensore` intervention of the God's-eye slide (F8), applies to its acoustic
processor. It attenuates by 20 log₁₀ of the factor the listening on the buoys it monitors, the SSQ-47B echo, the
dipping sonar and the active echoes; switched off, it hears nothing (`attenuazione_db` of `ascolta` and
`ascolta_boe`).

### 2.13 What the boat hears

`nucleo/acustica_asw` (piece A2, by the disassembler):
- **the aircraft** enters the water only within the Snell window (dossier 17 §8.3), a zone around the vertical as wide
  as

  ```
  x = 0.18 · h + 1.2 · d   [+ 250 m per sea state, near the surface]
  ```

  with `h` the aircraft's altitude and `d` the receiver's depth; the sea-state stretch disappears between 30 and 60 m
  (ESTIMATE). The library level is referenced to 91 m altitude and scales by −20 log(h / 91). A pass inside the window
  becomes the “aircraft overhead” warning with probability 0.95 at periscope depth and 0.8 when deep;
- **the hovering helicopter** makes rotor and spray noise that enters the water without a window;
- **the transients**: buoy, transducer and torpedo splashes; pings from the AQS-13, the VGS, the DICASS, the SSQ-47B
  and the RGB-55A; MGAB explosions; SUS Mk 84. The player hears them on the boat's sonar, once a second, with the bearing
  and its error. Since 30/10/2026 the commanded pings of the DICASS and the RGB-55A also reach the interceptors;
  before that only those of the SSQ-47B and the dip did;
- **the ping asymmetry**: the dipping sonar's ping is intercepted 7.4 times farther away (AQS-13B) and 10.6 times
  (DICASS) than its echo detects the boat. This comes out of the equation; it is not a separate rule;
- **on ESM**: the aircraft's radars, and the periscope mode of the APS-116 and APS-137 (300 rpm) with its warning.

**AI submarines** hunted by an aircraft hear the same things and react (`nucleo/evasione`,
`Missione::passo_evasione`, every step, only to the transients of their own hunters):
- a splash within 2.8 km, heard with probability 0.8 (`TONFO_M`, `P_TONFO`); a torpedo's splash counts as a torpedo;
- an intercepted ping: out to 27 km for the AQS-13, 20 km for the VGS and DICASS, 15 km for the SSQ-47B, RGB-55A and
  MGAB; close within 5 km;
- an air-launched torpedo running within 3 km, close within 1.5 km;
- an overflight inside the Snell window, once per pass, with the player's probability.

These make them maneuver to escape (course, depth, speed, below the layer; table in E6 §2.12). With a torpedo they
also launch decoys: at most 4 modeled on the ADC Mk 2, one every 45 s, and 2 self-propelled MG-74s for Soviet nuclear
boats, one every 120 s. From phase 4 on (AI defense, chapter E6 §2.12) they also evade torpedoes and pings from ships
and submarines, and the launch transient. This is the AI's symmetry.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Platforms, loads, altitudes, speeds | dossier 17 §2-§3 | medium-high; loads and channels **ESTIMATE** |
| TOS(d) | dossier 17 §6.8 [CALC] | medium |
| Buoys: depths, lives, descent, settling | dossier 17 §4.1-4.2 | high |
| Buoy failures, drift 0.5-2 kn | dossier 17 §4.1-4.2 | **ESTIMATE** (USSR 20-25%) |
| Soviet buoy threshold | dossier 17 §4.2 | high (existence), medium (timings) |
| False alarms per hour | dossier 17 §7.2 and §9 | **ESTIMATE** |
| Dipping sonar cycle | dossier 17 §6.4-6.5 | high (AQS-13B), medium (VGS), many entries **ESTIMATE** |
| Sea, wind and thunderstorm limits | dossier 21 §7.1 and §8 | medium |
| MAD (OPTEVFOR, R50 376 m at 4,000 t) | dossier 17 §6.3 | medium; Alfa factor **ESTIMATE** |
| Be-12: 32 buoys per aircraft, MAD 0.7 | dossier 17 §9 [ART-Be12] (field of 60-70 buoys for the pair); calibration of 27/10 | field high; load and factor **ESTIMATE** |
| Interception of pings by the boat | dossier 17 §8.3 (DICASS 20 km, AQS-13 27 km) | medium; the others **ESTIMATE** |
| Patterns and choice of maneuver | dossier 17 §6.1, §6.6, §7.3 | low (game **ESTIMATE** based on doctrine) |
| Transition probabilities | dossier 17 §7.2 | low (**ESTIMATE**) |
| Crews, difficulty | dossier 17 §7.4 and §10.3 | game choice |
| Attack 400 yd ahead, acquisition 1,600 yd | dossier 17 §6.2 and §6.7 | medium |
| Water-entry failures in a seaway | dossier 21 §7.4 | medium |
| PLAB, charge and burst depth | dossier 17 §6.7 | **ESTIMATE** |
| Snell window, overflight | dossier 17 §8.3 | medium; sea-state stretch **ESTIMATE** |
| Il-38 multipliers | dossier 17 §9, calibration A6.2 | **ESTIMATE** |
| LAMPS I: SSQ-41A and SSQ-47B, data to the ship via ASK-22, MAD before the Mk 46; localization at range with the circles of several buoys; SSQ-15 at 2,500 yards | dossier 37 (Plane Encyclopedia; Holler 2014, JUA_2014_025_N) | medium; the game's tactics **ESTIMATE** |
| Lynx HAS.3 and MATCH: MAD alone, the ship providing the contact, the Sting Ray; the Swedish Hkp 4 with the HS-73 and the Tp 42 | dossier 38 [WP-LYNX] [NAVYLOOKOUT]; MAD data as for the SH-2F | medium; the tactics and the cloverleaf **ESTIMATE** |

## 4. Classic and Enhanced

In the Classic the only ASW aircraft is the SH-60B of the original missions, driven by the script
(`docs/originale/comportamenti_ia.md` §3.C). It patrols back and forth; when a friendly ship is hit it flies to the
spot and circles it. Detection is the classic sensor's solid track, a number. In mission 7 it makes an extremely
noisy, pinging marker buoy appear on the target, without any drop. Helicopter torpedoes appear near the target. The
aircraft altitudes are fake: 150 m for helicopters, 300 m for airplanes, used only for radar and ESM
(`QUOTA_ELICOTTERO_M`, `QUOTA_AEREO_M`). The Classic stays identical.

In the Enhanced, with the simulation rule and the data file, every aircraft whose class is among the platforms has a
controller. In the original missions:
- the SH-60B passes to the controller with its real outfit (buoys, towed MAD, 2 Mk 46s, no dipping sonar). The script
  decides when (patrol, datum on the ship that was hit), the controller decides how;
- in 1A (TORPEX, in peacetime) it hunts the player with buoys, MAD and the SUS, without weapons;
- in 7 it is on reconnaissance: the script's marker buoy becomes a DICASS actually laid, which the player hears
  pinging as in the original;
- with `sensore_classico` the script still decides with its classic sensor, calibrated on the mission.

In the 22 original missions the ASW aircraft are all friendly to the 688. The other platforms appear in the quick
missions, in editor missions and in test missions.

## 5. How it shows in the game

- **Volume 1**, ch. 8 §8.2 (airborne ASW: platforms, how they hunt, what is seen and heard); ch. 9 §9.2 (the sea's
  effect on buoys and dipping sonar); ch. 3 for the sonar, ch. 4 for periscope and ESM.
- **The difficulty** is option K in mission selection (“ENEMIES: …”), or `--asw
  facile|normale|realistico|minaccia` from the command line.
- **Shipboard messages** (range 380-389, `missioni/include/missioni/asw_missione.hpp`): 380 ASW aircraft in the area
  (easy only); 381 splash on the surface; 382 aircraft overhead; 383 dipping sonar; 384 smoke marker in periscope view;
  385 SUS, simulated attack; 386 active buoy ping; 387 air-dropped torpedo in the water; 388 aircraft radar in
  periscope mode on ESM; 389 contact passed by friendly aircraft. The same warning at most once a minute
  (`AVVISO_OGNI_S`).
- **At the periscope**: the hovering helicopter with its ring of spray, the cable, the dangling MAD, the buoys under
  their parachutes, the dye and the float (US buoys only), the Mk 25, Mk 58 and OMAB markers, the lights off at night
  while hunting, the torpedo under its parachute (chapter E9).
- **On the chart**: every warning with a bearing is a line on the overlay from the boat's position (SPLASH, SUS,
  SMOKE, DIP, ACT.BUOY, AIR TORP, AIR ESM). The buoy never appears: its position stays unknown, as it would aboard.
- **Briefing**: the “ENEMY ASW RANGES” layer with the patrol areas and the bases (`Missione::aerei_asw_previsti`).
- **Log and debriefing** (chapter F1): `aereo_in_sorvolo`, `ping_sonar_immersione`, `marcatore_avvistato`,
  `attacco_simulato`, `ping_subito` (from the active buoy), `boa_vicina` (a hostile buoy within 2 nm). In the “Truth”
  view, the aircraft tracks and the buoys laid (white cross while alive, gray when expired).

## 6. Calibration and tests

**Calibration A6** (`engine/strumenti/taratura.cpp`, missions in `tools/taratura/missioni`). The comparison is
against the historical effectiveness in dossier 17 §9. The history, in brief:
- the first calibration (25/10) fixed five errors (dip during localization, orbits at 130 knots, ill-conditioned DIFAR
  cross-fix, range from a single bearing, air-launched torpedo with no search) and brought in AI submarine evasion:
  the SH-60F on the 10-minute datum detected 0.95 of the time without it;
- approved were the AT-1 Pk at 0.15-0.18, the along-the-bearing pattern, the scene with traffic for false alarms, the
  two Il-38 multipliers (§2.10), the scatter and the target lead in the cue;
- after phases 3 and 4 of the AI interactions (chapter E6) the scenes were replayed, and the Be-12 was recalibrated.

**The recalibrations of 27/10/2026**, 100 seeds per scene (summary in `docs/18_interazioni_ia.md`, Status):
- **phase 4:** the engine with AI phases 3 and 4 (`tools/taratura/risultati/fase4/`, LEGGIMI.md);
- **bottom:** the same engine that evening, with the disassembler's new bottom loss (below the critical angle, sand and
  rock reflect almost everything: chapter C2) and the acoustic month taken from the mission date
  (`tools/taratura/risultati/fondo_2710/`, LEGGIMI.md).

Detected and hit are per sortie; Pk is per launch, with the bottom loss:

| Scene | Phase 4 | Bottom | Pk | Historical reference (dossier 17 §9) |
|---|---|---|---|---|
| a6_1 SH-60F, 10-min datum | 0.65 / 0.08 | 0.85 / 0.10 | 0.30 | P ≈ 0.14 (NPS) |
| a6_1p deep datum, Victor | 0.89 / 0.16 | 0.84 / 0.17 | 0.28 | 0.2-0.4 against an alerted SSN with decoys |
| a6_2 Il-38 from the SOSUS cue | 0.17 / 0.05 | 0.31 / 0.02 | 0.33 | the Il-38 8-10 times worse than the P-3C |
| a6_2 P-3C from the SOSUS cue | 0.69 / 0.18 | 0.88 / 0.31 | 0.79 | |
| a6_3 quiet 688, Porcupine Abyssal Plain (mud, over 3,000 m) | 0.08 / 0 (on the slope) | 0.02 / 0 | — | 0.05: a slow, deep, quiet SSN almost always survives |
| a6_3s the same SSN on the Faeroe slope (sand, 1,000 m) | — | 0.39 / 0.04 | 0.17 | none: physical band |
| a6_4 Foxtrot | 0.65 / 0.27 | 0.90 / 0.24 | 0.52 | |
| a6_5 Be-12 alone, calibrated | 0.35 / 0.01 | 0.34 / 0.03 | 0.18 (AT-1) | |
| a6_5p Be-12 in a pair, calibrated | 0.63 / 0.11 | 0.66 / 0.10 | 0.17 (AT-1) | 0.5-0.6 with the field of 60-70 buoys over 5,000 km² |
| a6_7 P-3C in traffic | 0.32 / 0.07 | 0.49 / 0.13 | 0.59 | false alarms |

- **The bottom loss** lengthens passive ranges on the shelf and the slope, where sand and rock reflect, and leaves
  those over deep mud as they were. That is why the “as in history” scene (a6_3) is now played on the Porcupine
  Abyssal Plain, where it comes back to 0.02 against the historical 0.05. The previous scene, on the Faeroe slope,
  remains as a6_3s: there the quiet boat is detected 0.39 of the time, a physical band with no historical reference.
  **The bands of dossier 17 §9 must be read by bottom type.**

- Phases 3-4 do not shift the single-target scenes: they are within the noise of 100 seeds, except for the deep datum.
- **The Be-12.** Before the recalibration the pair was at 0.73 (it laid 113 buoys), even with forces, reactions,
  defense or weapons turned off. With 32 buoys per aircraft (about 63 for the pair) and MAD at 0.7 it came back to
  0.63, the AT-1 to 0.22 per launch; the single aircraft to 0.35. Spacing the field on the range against the target is
  not needed: the historical field is even sparser (about 8.5 km).
- **The Mk 46 against an evading target.** The Victor of the deep datum gives 0.28 per launch (0.36 in phase 4),
  within the band. In scene S7
  of the interactions (chapter E6 §6) the SH-3Hs never hit a Victor alerted by an hour of pings, which empties all its
  decoys into the water at the first drop: it is the worst case, not an engine error.
- Sorties per detection (1 / detection): about 1.1 for the P-3C and 3 for the Il-38 with the new bottom (1.4 and 6 in
  phase 4), against the Tu-142M's 3 in 1983.

**Automated tests:**
- `test/prove_asw_aereo.cpp` (`asw aereo:`): “data, classes and emitters consistent”, “sonobuoys, descent, settling,
  failures and drift in proportion”, “geometry of the buoy patterns”, “MAD against the table in §6.3”, “dipping sonar
  cycle timings”, “P-3C at war on a SOSUS datum, from datum to attack, deterministic”, “in peacetime no weapons,
  simulated attack with the SUS and trailing”, “helicopters with dipping sonar, the Ka-27 does not dip at night”,
  “false alarms in proportion to the buoy rate, believed with `crede_falso`”, “the weather's sea on MAD and on the
  dipping sonar (dossier 21 §8)”, “AI evasion: splash, stimulus priority, duration and bottom in shallow water”,
  “the DICASS pings on command as long as it has its ping-seconds (§4.1)” (with the real data at most 57 commands per
  buoy in 4 hours; with 1 ping-second, 4), “the SH-2F (LAMPS I) localizes with the omnis and the SSQ-47Bs, through to
  the fix and the Mk 46” (12 seeds: SSQ-47B in 9, fix and Mk 46 in 3, minimum error 150 m);
- `test/prove_acustica_asw.cpp`: the sensors, the receivers, “DIFAR gives the bearing, the omni only the contact,
  the active the range”, “buoy ranges as in dossier 17 §4”, “the Soviet buoy transmits only a signal that lasts”,
  “Snell window and overflight”, “transients in time and at range”, “the ping is heard 5-12 times farther than the
  echo detection (§8.3)”, “infrasonic blade line (Ross, 60 log V) and RGB-75”, “surface and bottom reverberation in
  the actives”;
- `test/prove_asw_missione.cpp` (`asw missione:`): “the Classic does not change, aircraft altitudes for the view”,
  “P-3C at war from the SOSUS cue to the parachuted Mk 46, deterministic”, “in peacetime and on reconnaissance no
  weapons”, “the script's marker buoy becomes a DICASS, cue from the script”, “mission 7 in the Enhanced, the LAMPS on
  reconnaissance with the controller”, “the aircraft expected for the briefing before the first step, the chosen
  difficulty”, “the AI Alfa evades the P-3C's hunt, and without evasion it does not”, “fixed-wing aircraft do not go
  below loiter speed, not even while laying the DICASS box”, “the air-launched Mk 46 pings in the player's acoustic
  scene (R7)”, “with a Mk 46 on its tail the Alfa launches a self-propelled MG-74 on the course it is leaving”, “the
  SH-2F lays the SSQ-47Bs, which each ping every 10 s” (12 pings in 60 s with 2 buoys);
- `test/prove_effetti_asw.cpp` (`ASW aereo:`): hover, cable, lights, MAD, buoys, parachute, markers, determinism;
- `test/prove_difesa.cpp`: AI evasion and decoys outside the airborne hunt (chapter E6).
- `test/prove_asw_aereo.cpp` (“Lynx MATCH”): over 6 seeds, with the ship's contact every 60 s, it attacks in 6, with
  the Sting Ray in 6;
- `test/prove_armi_ia_missione.cpp` (“the ship launches its ASW helicopter”): the Perry and the SH-60B, the Knox and
  the SH-2F, the Type 22 and the Lynx against a Victor III at 100 m, with the ship's contact every 10 s (2 launches in
  30 min);
- `test/prove_armi_ia_missione.cpp`, the end of the flight (§7): “the mission's helicopter returns to the ship that
  has moved, lands on deck and then takes off again”, “the mission's helicopter with its hangar burned out lands on
  deck and does not take off again; with the ship lost it ditches”, “the helicopter that enters by event does not
  take off from the ship with the burned-out hangar”, “the aircraft with a fixed base, or with no base, leaves the
  scene on arrival”.

The night return to base at “easy” and the Be-12's calibrated load have no automated test: they are held by the
calibration.

## 7. Known limits and planned work

- **Night** stops the Ka-25 and Ka-27 from dipping, raises the Il-38's MAD runs and at “easy” sends the aircraft back
  to base (§2.10).
- **The SH-60F on the 10-minute datum** detects 0.85 of the time (0.65 before the new bottom loss), against the 0.14 of
  the NPS reference: detection depends on the dip's range and on the cycle, not on evasion (§6).
- **The `siluro_sentito` and `immersione_vista` cues** exist in the contract, but the mission does not produce them on
  its own: they come only from the configuration or from the script.
- **Aircraft and helicopters cannot be shot down.** Ships do not fire at aircraft and no weapon in the game targets
  them, so there is not even an aircraft that falls or burns.
- **How the flight ends.** With `base_unita` the base follows the mother ship as long as it is alive, time on station
  included. When returning to base, within 1,500 m of the base (`APPONTAGGIO_M`, ESTIMATE):
  - ship alive, hangar intact: the helicopter lands on deck and leaves the units. If it was the mission's last one on
    that ship, after 30 minutes (`RIFORNIMENTO_S`, ESTIMATE) the ship can launch one again, only on a contact beyond
    its tubes (chapter E6 §2.13);
  - ship alive, hangar burned out: it lands on deck and does not take off again;
  - ship lost: it ditches where the ship last was, and the log says so: “X ditches: the mother ship is gone”;
  - fixed base, or no base (the starting point): the aircraft leaves the scene on arrival, with no line in the log.
    This also applies to aircraft recalled at night at “easy” (§2.10).
- **Aircraft do not land on deck in heavy seas** (dossier 21 §7.1). Relief on station is a return to base, with no
  aircraft arriving to take over.
- **Aircraft do not steer clear of thunderstorms**: the thunderstorm stops the dip, not the flight.
- **Nuclear depth charges** and bombs from American helicopters are not modeled (the 1980s US Navy no longer used
  conventional charges from helicopters).
- **The ship's data link** (the ASK-22 of LAMPS I, and the MATCH link) is not modeled: the ship's contact reaches the
  helicopter as a cue, without the data-transfer delay, for which no open source gives a value (dossier 37).
- **Research A7** on the sources in §12 of the dossier (DTIC, CIA, Proceedings) is waiting for the sites to become
  reachable again: it can change only the values in `asw_aereo.toml`.

## 8. References

- Code: `nucleo/asw_aereo.hpp`, `nucleo/src/asw_aereo.cpp`, `nucleo/acustica_asw.hpp`,
  `nucleo/src/acustica_asw.cpp`, `missioni/src/missione_asw.cpp`, `missioni/include/missioni/asw_missione.hpp`,
  `nucleo/evasione.hpp`, `missioni/src/missione_difesa.cpp` (the AI defense of phase 4).
- Calibration: `engine/strumenti/taratura.cpp`, `tools/taratura/missioni`, `tools/taratura/risultati/fase4/`
  (LEGGIMI.md); the shared note taratura-a6-esito.md (25/10).
- Data: `data/motore/asw_aereo.toml` (from `tools/pipeline/asw_aereo.py`), the buoy and dipping sonar sensors and
  the `[transitori]` table in `data/motore/acustica.toml`, `data/missioni/asw/*.lua` (SCENE1A, SCENE7A, 7B, 7C),
  messages 380-389 in `data/motore/testi/messaggi_bordo.tsv`.
- Research: dossier 17 (`docs/ricerca/17_asw_aereo.md`), §2-§10; dossier 21 §7.1 and §8 for the sea.
- Project: `docs/13_asw_aereo.md` (pieces A0-A7), `docs/09_schema_missioni.md` §5.4 (aircraft configuration),
  `docs/18_interazioni_ia.md` (Status: the recalibration of 27/10), `docs/00_ROADMAP.md` item 13.
- Chapters: C1 (sonar equation), C3 (ambient noise), C10 (radar and ESM), D1 (torpedoes), E1 (explosions), E4
  (gunnery and difficulty), E6 (AI), E7 (sea), E9 (graphics), F1 (log), G8 (platform table), Volume 1 ch. 8
  §8.2.
