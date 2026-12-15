# T9. Against aircraft and ships

*Author: runtime; editing: kit. Review of 04/11/2026. Status: edited draft. **This chapter has no new series:** the
numbers come from the calibrations in E5 §6 (airborne ASW) and E4 §6 (guns), 100 seeds per scene, in
`tools/taratura/risultati/fondo_2710/`. They date from 27/10/2026 and must be rerun if the model changes. The MAD is the
formula of E5 §2.4, recomputed.*

You don't see an aircraft coming, and airplanes and helicopters can't be shot down (E5 §7): a submarine can only avoid
being found. The aircraft wins with a fresh datum
and with a boat that's noisy or on the surface; against a slow, deep, quiet SSN it rarely wins. A ship has more sensors
than you above the layer, but it's noisy, and beyond the reach of its tubes it sends the helicopter. This whole chapter
comes down to two questions: what did I just do that brought them here, and at what depth is the ear above me looking
for me.

## 1. Rules of thumb

**Don't give them a datum.**
1. **The aircraft comes to the last thing you did.** A mast seen on radar is a fresh 500 m datum. A contact report, an
   ally attacked or sunk within 60 km, a ship hit: each gives one of about 2 km.
   After any of these, move off the spot at once, slow and deep: the datum's uncertainty grows with time, and the
   aircraft chases it with its pattern.
2. **Antenna and periscope, eight seconds.** A P-3C at 9 km with no contacts sees your mast at 0.20 per sweep: 8 s of
   exposure makes 0.20-0.36. With the operator alerted (a contact on you, or EMCON set to engagement), 0.47 per sweep:
   8 s makes 0.47-0.72. After a mast has been seen the radar stays on continuously, and 60 s makes 0.998. Raise it
   briefly, look fast, lower it (T1).
3. **ESM is your card (EMCON).** You hear the P-3C out to about 100 km when it searches at 450 m, but it radiates for
   6-18 s every 2-8 minutes: a few minutes of radar silence doesn't mean it has gone. In a hover with the sonar lowered,
   the radar is always off; on a sonar contact too, if it hasn't seen you. A silent ESM doesn't mean it isn't looking for
   you. The S-3 in periscope mode gives you the warning: they're hunting for your mast, get down now. A silent ship you
   won't hear; one that lights off its fire-control radar is engaging, either you or an aircraft.

**When it's there.**
4. **Know the hunter by what you hear.** A splash is a sonobuoy or a torpedo; a ping is a dipping sonar or a DICASS; the
   overflight, in the Snell window, is an aircraft passing right over you (you almost always hear it, 0.8 at depth).
   A smoke marker in the periscope is a MAD mark or a drop: they already have you.
5. **At the splash, don't run at flank.** 60-90° off your course, at quiet speed, below the layer: that's what the AI
   does, and it does it because noise is what the sonobuoys are waiting for. Run at flank only with a torpedo in the
   water (T8).
6. **The ping you hear hasn't found you yet.** A ping is intercepted farther out than its echo can detect you: the test
   puts it at 5 to 12 times for the dipping sonar, and the AQS-13B can be heard out to 27 km. There's time to get away:
   slowly, away from the spot.
7. **Depth against MAD.** MAD sees iron, whatever the noise, even sitting on the bottom, but only up close: at 430 m, just
   above crush depth, the 688 is at 0.27 directly under a P-3C, at 150 m 0.99. The titanium Alfa has already vanished
   at 300 m.
8. **Get below the ear, if you can.** US sonobuoys and the RGB-NM sit at 18-30 m or around 300 m; the Il-38's at 35 m,
   the Tu-142's at 150. The dipping sonar goes 20 m above the layer half the time, 30 m below it the other half, as far
   as the cable reaches (125 m for the AQS-13B). It knows where the layer is even without a bathythermograph. Below the
   layer you escape the shallow sonobuoys, not the rest.
9. **The bottom counts more than depth.** On the mud of the Porcupine Abyssal Plain a quiet 688 is found 2 times in 100;
   the same boat on the sand of the Faroe slopes, 39 times in 100. If you can choose, hunt and run over mud.
10. **Weather and sea are on your side.** The dipping sonar isn't lowered above sea state 5 or with wind over 35 knots;
    the RGB-NM are lost above sea state 3, the SSQ-53B above sea state 6; MAD in sea state 6 has 0.6 of its range. At
    night the Ka-25 and Ka-27 use sonobuoys only.

**When it drops.**
11. **Between two drops you have minutes.** The aircraft wants a fix within 914 m and drops 366 m ahead of your estimated
    course; then it waits 6-9 minutes for contact. The Mk 46 runs at 45 knots for 11 km, with 0.8 reliability: T7 says
    that from beyond 1 km the Alfa outruns it. The 688 at 32 knots doesn't, and the torpedo lands very close: what
    counts is the decoy and the turn (T8). The Mk 46 goes down to 450 m, the Sting Ray to 800. In less than 40 m of
    water the Mk 46 isn't dropped (30 for the Sting Ray).
12. **Bottoming pays.** Against an air-dropped torpedo the dossier gives a bottomed boat a Pk of no more than 0.1
    (dossier 17 §6.7, D2 §6). That's the model's target, not a measurement: no calibration tests it. Behind it are the
    range cut to a third and the active seeker's rejection 7 times in 10 (T8). In 50-150 m of water it's the first thing
    to try, stopped and before the splash: MAD sees you anyway.

**Against ships.**
13. **Worry about the gun only if you expose yourself.** Submerged, it can't touch you; at the periscope and on the
    surface it can. Inside 5 km of a 100-130 mm gun (4 from a 76 mm, 2 from an AK-630) keep your mast up less than
    15-20 s: at battle stations the first round goes off at a median 22.6 s after the mast comes up, and at 3 km it flies
    another 4 s. A Perry at 3 km against an Alfa with its mast up for 30 s hits it 0.41 of the time.
14. **Caught on the surface: get down now.** A 688 that dives 10 s after the first round, 8 km from a Kara, is under on
    average 18 s after the round, and meanwhile takes a direct hit in 49% of games.
15. **At night, star shells mean they're looking for you.** A ship with a gun of at least 100 mm fires one every 50 s over
    the estimated position. If you see them, you've already been seen. Night fire is worth 0.8 of full with star shells or
    with fire-control radar; 0.3 only if the ship doesn't illuminate and keeps its radar silent. The Perry, with its
    76 mm, has none, but with its radar on it still fires at 0.8.
16. **The layer won't hide you from a ship with a fish.** Knox, Udaloy, Kara, Krivak II and Grisha III have a VDS and
    tow it 30 m below the layer (the Grisha III lowers it only when stopped, and its Vega reaches 100 m at most); Perry,
    Spruance and Ticonderoga have the SQR-19 towed array. But they reel in before speeding up past towing
    speed, and they hunt by sprint and drift. Move while they sprint: that's when they hear less.
17. **Beyond the tubes, the helicopter.** Perry (7 km, Mk 46), Spruance and Knox (9 km, ASROC), Krivak II, Kara, Kirov,
    Slava and Udaloy (8 km, SET-65). Beyond that range, with a contact on you within 60 km, a Perry launches its SH-60B,
    a Knox its SH-2F, a Type 22 its Lynx, and the ship vectors it with its own contact. Staying out of range isn't
    enough: you have to lose the contact. Above sea state 5 nothing lifts off the deck (above sea state 4 for the SH-2F
    and the Ka-25).
18. **In peacetime they don't drop.** They trail you; the Americans with the SUS Mk 84 (P-3C and S-3) make a simulated
    attack, which is a message and not a weapon; the others file a report. In a crisis, no weapons and no SUS (E5 §2.9).
    Don't respond: the rules of engagement are in T10.

## 2. The why

- Sonobuoys, dipping sonar, MAD, buoy patterns, state machine: E5 §2.2-2.6. The overflight, the Snell window and the
  intercepted ping: E5 §2.13.
- Radar against the mast, ESM, EMCON: C10 §2.4-2.7. The periscope: C9.
- Reaction, range, gunfire corrections and star shells: E4 §2.1-2.5.
- Ships' VDS and towed arrays: C6 §2.10. Ships' ASW weapons: D1 §2.11. The embarked helicopter: E5 §2.11.
- The layer, the bottom and why mud doesn't reflect: C2 and T2.
- **The symmetry.** The AI submarine being hunted hears the same splashes and pings, and does the same things: stimuli
  and maneuvers are in E6 §2.12. If you want to hunt it, you know what it will do at the first splash.
- **In the Classic** the only ASW aircraft is the SH-60B moved by the script, which detects with a number from the
  classic sensor (E5 §4), and ships don't use their guns on the boat (E4 §4).

## 3. The numbers

**The aircraft's hunt** (E5 §6, detected and hit per sortie, 100 seeds per scene, October 27, 2026; the last column is hits
out of sorties with at least one launch, so with few launches it means little: the Il-38 is 2 of 6):

| Scene | Detected | Hit | Pk per sortie with a launch |
|---|---|---|---|
| SH-60F, 10-minute datum | 0.85 | 0.10 | 0.30 |
| Deep datum, Victor | 0.84 | 0.17 | 0.28 |
| P-3C from a SOSUS cue | 0.88 | 0.31 | 0.79 |
| Il-38 from a SOSUS cue | 0.31 | 0.02 | 0.33 |
| Quiet 688, Porcupine Abyssal Plain (mud, over 3,000 m) | 0.02 | 0 | — |
| The same, Faroe slope (sand, 1,000 m) | 0.39 | 0.04 | 0.17 |
| Foxtrot | 0.90 | 0.24 | 0.52 |
| Be-12 alone | 0.34 | 0.03 | 0.18 (AT-1) |
| Be-12 pair | 0.66 | 0.10 | 0.17 (AT-1) |
| P-3C in traffic | 0.49 | 0.13 | 0.59 |

Read it this way: a fresh datum costs you even if you're an SSN. The same SOSUS cue, 37 km and 30 minutes old, finds a
Victor at 150 m and 8 knots 88 times in 100; a 688 at 300 m and 5 knots, over the right bottom, is almost invisible. In
traffic the P-3C gets false alarms: it's the SOSUS-cue scene with 6 merchant ships and 4 biologic schools added, and
detection drops from 0.88 to 0.49.

**MAD** (P-3C at 76 m, directly overhead, E5 §2.4 formula, calm sea):

| Boat depth | 688 (R50 451 m) | Alfa (R50 227 m) |
|---|---|---|
| 100 m | 1.00, swath ±415 m | 0.87, swath ±143 m |
| 150 m | 0.99, swath ±390 m | 0.51, swath ±20 m |
| 300 m | 0.80, swath ±249 m | 0 |
| 430 m (688 crush depth at 435 m) | 0.27 | 0 |

Range drops to ×0.8 in sea state 4-5 and to ×0.6 from sea state 6.

**Radar against the mast** (C10 §2.10): P-3C with the APS-115, sea state 2, 9.3 km: 0.47 per sweep with the operator
alerted, 0.20 without. At sea state 5 the radar can't see it: eyes are all that's left.

**The gun** (E4 §6):

| Test | Result |
|---|---|
| Alfa with its mast up 30 s, 3 km from a Perry at battle stations | mast hit 0.41; first round at a median 22.6 s |
| 688 on the surface 8 km from a Kara, emergency dive 10 s after the first round | always under, on average 18 s after the first round; direct hits in 49% of games |

**Gun ranges against a mast:** AK-630 2 km, AK-725 3 km, Mk 75 and AK-726 4 km, Mk 45, AK-100 and AK-130 5 km.

## 4. A scene to try it

- **Calibration A6.3 and A6.3s** (`engine/strumenti/taratura.cpp`, missions in `tools/taratura/missioni`): the quiet 688
  over the two waters, plain and slope, with the same P-3C. Same maneuver, two results.
- **The `scene_interazioni` tool:** scenes T4 (Ka-27) and T7 (Il-38) hunt the player; S2 and S7 have a P-3C and an
  SH-3H hunt an AI unit. The controller's state history (splash, sonobuoy, ping, fix) is printed only by the `taratura`
  tool: the spectator log doesn't show it.
- **God's-eye slide:** the `meteo` intervention during a helicopter hunt, with sea state 6: watch the dipping sonar no
  longer being lowered. The SSQ-53B are lost from sea state 7, the RGB-NM already from sea state 4. The `strato`
  intervention moves the layer below the aircraft's ear (F8). In the sandbox you have no boat: you only watch.
- **The gun:** a quick mission with the Alfa, until a Perry turns up among the escorts (you can't choose the class), at
  3 km at periscope depth: count how many seconds you last before the first round, by day and by night. The exact scene
  is calibration G7.1.
