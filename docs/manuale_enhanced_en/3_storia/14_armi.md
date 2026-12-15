# 14. Torpedoes, missiles, mines and decoys

The entries for the simulation's weapons, from the game's Encyclopedia: torpedoes, missiles, mines, decoys and targets. The silhouettes are to scale.

<!-- generato: unita_armi -->
### 53-65K

*Torpedoes · Soviet Union*

![53-65K](../figure/unita/siluro.type53_65k_0.png)

The 53-65K is a 1969 Soviet 533 mm anti-ship torpedo that homes not on noise but on the ship's wake: the seeker detects the wake and follows it to the target. It runs at 45 knots for about 19 km, with a 300 kg warhead (one source gives higher figures, considered doubtful). Precisely because it ignores sound, no acoustic decoy fools it; for the same reason it is useless against a submerged submarine.

**In the game.** When you command the Alfa it is the anti-ship torpedo: load it into the tubes and fire it on a course that crosses the target's wake, because the seeker does not hear noise and locks onto the wake only. A single speed, 45 knots for 19 km, and a running depth of no more than 100 meters. The ship's decoys do not stop it; the ship escapes only with a last-moment course change.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | wake-homing, immune to decoys | - | medium | dossier 14 §2.9 |
| Length | 7.2 m | - | medium | dossier 14 §2.9 |
| Diameter | 533 mm | - | medium | dossier 14 §2.9 |
| Weight | 2,070 kg | - | medium | dossier 14 §2.9 |
| Warhead | 300 kg | - | medium | dossier 14 §2.9 |
| In service from | 1969 | - | medium | dossier 14 §2.9 |
| High speed | 45 kn | - | medium | dossier 01 §6.1 (high); wake-homing |
| Range at high speed | 19 km | - | medium | dossier 01 §6.1 (high); wake-homing |
| Low speed | 45 kn | - | medium | dossier 01 §6.1 (high); wake-homing |
| Range at low speed | 19 km | - | medium | dossier 01 §6.1 (high); wake-homing |
| Maximum depth | 100 m | - | medium | dossier 01 §6.1 (high); wake-homing |
| Homing head | wake-homing | - | medium | dossier 01 §6.1 (high); wake-homing |

**Carried by:** Alfa (Project 705).

**Carried by (typical):** Kara (Project 1134B), Foxtrot (Project 641), Victor III (Project 671RTM).

**Sources:** dossier 14 §2.9; dossier 01 §6.1 (game notes) [WPType53] [NWRU]; dossier 05 §5.3; siluri.toml (siluri.type53_65k); carico.toml (armi.type53_65k).

### ADC Mk 2

*Decoys and countermeasures · United States*

![ADC Mk 2](../figure/unita/esca.adc_mk2_0.png)

The 3-inch expendable acoustic countermeasure of US submarines in 1989, launched from the internal signal ejector. In the water it hangs vertically at a preset depth and, with a motor and ducted propellers, mimics the boat's noise to lure the enemy torpedo while the submarine moves away. The 6-inch external launchers and the more powerful jammers probably arrived after 1989.

**In the game.** Fire it from the two ejectors (the 688 carries 6 decoys) when an enemy torpedo is in the water. It stays at about 60 meters and makes noise for about 10 minutes, louder than the boat: a torpedo that has not yet rejected it will chase it. It works best if the boat then immediately changes course and depth and slows down to go quiet.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Noise level | 150 dB | - | ESTIMATE | dossier 05 §5.1 and §5.3; level ESTIMATE (louder than the boat); thermal battery 6-45 min in the sources: ESTIMATE 10 min |
| Endurance | 10 min | - | ESTIMATE | dossier 05 §5.1 and §5.3; level ESTIMATE (louder than the boat); thermal battery 6-45 min in the sources: ESTIMATE 10 min |
| Hovering depth | 60 m | - | ESTIMATE | dossier 05 §5.1 and §5.3; level ESTIMATE (louder than the boat); thermal battery 6-45 min in the sources: ESTIMATE 10 min |
| Diameter | 76 mm | - | medium | dossier 14 §2.8, dossier 05 §5.1 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Sources:** dossier 05 §0.1 item 6 and §5.1 [GOVT] [ADC]; siluri.toml (esche.adc_mk2); carico.toml (locali.los_angeles).

### APR-2 Yastreb-M

*Torpedoes · Soviet Union*

The APR-2 “Yastreb-M” (1976) is a Soviet 350 mm air-dropped rocket torpedo, the weapon of anti-submarine helicopters and aircraft in 1985-91 (the APR-3 came later). After splashdown it glides downward in a spiral, listening passively down to 150 meters; then it ignites its rocket motor and goes active, at 43-60 knots. It hits targets between 15 and 600 meters, but only at close range: the underwater run is 1.5-2 km. Russian sources give it a 70-85% hit probability with a designation error of 300-500 meters.

**In the game.** The Ka-27, Ka-25 and Il-38 drop it almost on top of the boat, and it is the most dangerous air-dropped torpedo in the game: very fast, deep-diving and with a seeker that sees in a wide cone. While it glides it only listens: that is the moment to fire a decoy, slow down and go quiet, because once the rocket is lit you cannot outrun it. Its run is short (3 km in the game): slipping quietly away from where it fell is the best defense.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 60 kn | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |
| Range at high speed | 3 km | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |
| Low speed | 43 kn | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |
| Range at low speed | 3 km | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |
| Maximum depth | 600 m | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |
| Homing head | active, passive | - | medium | dossier 17 §6.7 (medium); range, warhead and acquisition ESTIMATE |

**Carried by:** Ka-27PL Helix-A.

**Sources:** dossier 17 §1, §3.1-3.4 and §6.7 [RW-APR2] [ART-Ka27] [ART-Il38]; dossier 01 §6.2 [RWKa25] [NWRU]; dossier 05 §5.4; siluri.toml (siluri.apr2).

### AT-1M

*Torpedoes · Soviet Union*

The AT-1 (and AT-1M) is the Soviet 450 mm air-dropped torpedo of the 1960s, carried by the Ka-25 and Ka-27 helicopters and by the Tu-142. It descends by parachute, then turns left in a 60-70 meter circle at 12 degrees per second, searching for the target at depths between 20 and 200 meters. It is slow and short-ranged: 27 knots for 5 km, acquisition at about 500 meters, a 70 kg warhead, and it self-destructs after 9 minutes. In state trials it hit only 15-18% of the time.

**In the game.** A Soviet helicopter or aircraft drops it; you hear the splash and then the pings coming from above while the torpedo circles. It is the easiest enemy torpedo to avoid: it searches only down to 200 meters, so just go below that depth; at 27 knots, moreover, it is left behind by a 688 at flank speed. A decoy and a few minutes of running away are enough: after 9 minutes it destroys itself.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 27 kn | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |
| Range at high speed | 5 km | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |
| Low speed | 27 kn | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |
| Range at low speed | 5 km | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |
| Maximum depth | 200 m | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |
| Homing head | active | - | medium | dossier 01 §5.1 (medium); service year ESTIMATE |

**Carried by:** Ka-25PL Hormone-A, Be-12 Mail.

**Sources:** dossier 17 §3.1-3.2, §3.5, §6.7, §8.3 and §9 [ART-Be12] [RW-Ka25]; dossier 01 §6.2 [RWKa25] [NWRU]; siluri.toml (siluri.at1).

### AT-2M

*Torpedoes · Soviet Union*

The AT-2 (and its AT-2M and AT-2U versions) is the Soviet 533 mm air-dropped torpedo for anti-submarine aircraft: it entered service in 1965, the improved version in 1973. It weighs 1,030 kg, descends under a multi-stage parachute and acquires the target at 600-1,000 meters with its active and passive seeker. Sources give about 40 knots for 7 km and an 80-150 kg warhead. It is carried by the Il-38 and Tu-142, and ships launch it out to about 50 km with the Metel missile (SS-N-14) from the Kara, Krivak and Kirov.

**In the game.** It comes from a Soviet patrol aircraft or atop a missile fired by a ship: the first warning is the splash. In the game it does 40 knots for 10 km, acquires at 800 meters active and passive and dives to 600 meters (ESTIMATE). Evade it like the Mk 46: a decoy at once, then speed and a change of course and of depth across the layer, so that the seeker finds the decoy and not the boat.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 40 kn | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |
| Range at high speed | 10 km | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |
| Low speed | 40 kn | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |
| Range at low speed | 10 km | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |
| Maximum depth | 600 m | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |
| Homing head | active, passive | - | medium | dossier 17 §6.7 (high for weight and homing); speed, range, warhead and year ESTIMATE |

**Carried by:** Il-38 May, Tu-142MK Bear-F.

**Carried by (typical):** Kara (Project 1134B), Kirov (Project 1144), Krivak II (Project 1135M), Udaloy (Project 1155).

**Sources:** dossier 17 §3.4-3.5 and §6.7 [ART-Il38] [ART-Tu142]; dossier 01 §6.2-6.3 [NWRU] [WPKara]; dossier 05 §5.3-5.4; siluri.toml (siluri.at2).

### BQM-74C Chukar (target drone)

*Targets · United States*

![BQM-74C Chukar (target drone)](../figure/unita/bersaglio.bqm74_0.png)

![BQM-74C Chukar (target drone)](../figure/unita/bersaglio.bqm74_1.png)

The BQM-74C Chukar is the US Navy's radio-controlled target drone that in the 1980s simulated sea-skimming anti-ship missiles. It is a small unmanned aircraft with a J400 turbojet in a pod under the fuselage: 3.87 meters long with a 1.76-meter wingspan, it takes off with a rocket booster and is recovered by parachute. It has no radar of its own, but can carry passive or active augmenters for its radar echo.

**In the game.** In the game it appears in the “Hit and Run” mission as a non-combatant target: it has no weapons or radar and makes no noise, so the sonar cannot hear it. It is not a threat.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 3.9 m | - | medium | extracted/navi/bqm74/RAPPORTO.md |
| Beam | 1.8 m | - | medium | extracted/navi/bqm74/RAPPORTO.md |
| Maximum speed | 500 kn | - | medium | extracted/navi/bqm74/RAPPORTO.md |

**Sources:** extracted/navi/bqm74/RAPPORTO.md (classi.toml [bqm74]); dossier 11 §1.6 [DSBQM74]; data/missioni/SCENE0A.lua.

![BQM-74C Chukar III.JPEG](../figure/foto/bersaglio.bqm74_0.jpg)

*Photo: [BQM-74C Chukar III.JPEG](https://commons.wikimedia.org/wiki/File%3ABQM-74C_Chukar_III.JPEG), DON S. MONTGOMERY, USN (RET.), pubblico dominio.*

### MDT

*Mines · Soviet Union*

![MDT](../figure/unita/mina.mdt_0.png)

The MDT is a Soviet bottom mine laid from the torpedo tube, designed by TsKB-145 and in service from 1953: it detonates by acoustic and magnetic influence within about 50 meters. It is short, about 2.57 meters by 534.5 mm and 1,050 kg, with as much as 600 kg of explosive, and two fit in one tube, joined by a coupling that separates at launch. It works only in shallow water, on seabeds down to 50 meters, and is laid at 4 knots surfaced or 8 submerged. It still appears in a Soviet text of 1984, and with it the Alfa can carry 36 mines instead of 18 weapons.

**In the game.** When you command the Alfa it takes half a slot: two mines per tube. It does not run: it settles directly beneath the boat, on seabeds between 8 and 50 meters, so you have to go into the shallow water to be mined, slowly and carefully. After 10 minutes it arms and hits ships and submarines passing within about 50 meters; it does not tell friend from foe.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Type | influenza | - | medium | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |
| Charge | 600 kg | - | high | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |
| Lethal radius | 50 m | - | ESTIMATE | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |
| Laying depth | 8-50 m | - | ESTIMATE | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |
| Arming delay | 10 min | - | ESTIMATE | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |
| Length | 2.6 m | - | medium | dossier 14 §2.12 [WPMDT] [AMMDT] |
| Weight | 1,050 kg | - | medium | dossier 14 §2.12 [WPMDT] [AMMDT] |
| Against | ships and submarines | - | medium | dossier 14 §2.12 [WPMDT] [AMMDT]: 600 kg, radius 50 m, water depth up to 50 m; minimum ESTIMATE |

**Carried by:** Alfa (Project 705).

**Sources:** dossier 14 §2.12 [WPMDT] [AMMDT]; carico.toml (armi.mdt, mine.mdt, carichi.alfa.minamento).

### MG-74 Korund

*Decoys and countermeasures · Soviet Union*

![MG-74 Korund](../figure/unita/esca.mg74_0.png)

The MG-74 “Korund” is the Soviet self-propelled decoy of 1974: it has the shape and battery of a short electric torpedo, 3.9 meters long, and is launched from the 533 mm tube. It runs down to 250 meters depth and does three things: it jams the torpedo's sonar, imitates the submarine's echo or imitates its noise. It maneuvers on its own like a boat, with depth and speed set before launch, and changes mode according to the pings it receives.

**In the game.** When you command the Alfa it is always aboard: it takes the place of a torpedo, in the tube or in the racks. Fire it when a torpedo has acquired you, then turn, change depth and slow down: the decoy must remain more interesting than the boat. Against a wire-guided torpedo the operator may notice, and against a wake homer it is useless.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Noise level | 140 dB | - | ESTIMATE | MG-74 Korund (USSR, 1974), dossier 05 §5.2 and §7: self-propelled, launched from a 533 mm tube, 3.9 m, down to 250 m; mimics the submarine's noise and echo. Endurance ESTIMATE 20 min (15-30) |
| Endurance | 20 min | - | ESTIMATE | MG-74 Korund (USSR, 1974), dossier 05 §5.2 and §7: self-propelled, launched from a 533 mm tube, 3.9 m, down to 250 m; mimics the submarine's noise and echo. Endurance ESTIMATE 20 min (15-30) |
| Hovering depth | 0 m | - | ESTIMATE | MG-74 Korund (USSR, 1974), dossier 05 §5.2 and §7: self-propelled, launched from a 533 mm tube, 3.9 m, down to 250 m; mimics the submarine's noise and echo. Endurance ESTIMATE 20 min (15-30) |
| Diameter | 533 mm | - | low | dossier 05 §5.2 and §7 [KREM] |

**Carried by:** Alfa (Project 705).

**Sources:** dossier 05 §5.2 [WARFOR] [KREM]; carico.toml (armi.mg74).

### MG-84 Korund

*Decoys and countermeasures · Soviet Union*

![MG-84 Korund](../figure/unita/esca.mg84_0.png)

According to a popular source, the MG-84 “Korund-705” is the 400 mm decoy of the Alfa submarines (1974), able to jam the torpedo's sonar or imitate the boat's signature. The more reliable Soviet sources describe a “Korund” family of the same year, the MG-74: a self-propelled decoy launched from the 533 mm tube, 3.9 meters long, which runs down to 250 meters depth jamming, imitating the submarine's echo or noise and maneuvering like it. No data on the MG-84 as such are public.

**In the game.** When you command the Alfa there are 4 decoys, fired from the sixth tube as in the original game; they take no torpedo slots, but count among the weapons in the water (6 at most). Fire one as soon as you hear an enemy torpedo, then change course and depth and slow down so that it stays louder than the boat. Against a Mk 48 still guided by its wire it is of little use, and against a wake-homing torpedo it is useless.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Operation | decoy that jams or mimics the boat's signature | - | low | dossier 14 §2.13 |
| Diameter | 400 mm | - | low | dossier 14 §2.13 |
| Length | 3 m | - | low | dossier 14 §2.13 |
| Weight | 0 kg | - | low | dossier 14 §2.13 |

**Carried by:** Alfa (Project 705).

**Sources:** dossier 14 §2.13 and §4.2-4.3 [NavEnc705]; dossier 05 §5.2-5.4 [WARFOR] [KREM]; dossier 01 §6.6; carico.toml (armi.mg84, locali.alfa).

### MOSS Mk 70

*Decoys and countermeasures · United States*

![MOSS Mk 70](../figure/unita/esca.moss_mk70_0.png)

The MOSS Mk 70 (Mobile Submarine Simulator) is the American self-propelled decoy, in service from 1976: a 10-inch vehicle built on the Mk 37 torpedo, with no warhead, launched from the 533 mm tube inside a sleeve. It imitates the submarine's noise and echo and moves away from it. In the 1980s it was carried by the SSBNs, until its retirement in the mid-1990s: the 688 of 1989 did not have it.

**In the game.** Only in the modern mode, as a “what-if” option: it takes the place of a torpedo. Fire it to one side and move away to the other, slowly: a passive torpedo follows the loudest signature, an active one the nearest echo. In the 1989 mode the 688 has only the ADC Mk 2 decoys from the ejector.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Noise level | 140 dB | - | ESTIMATE | MOSS Mk 70 (USA, 1976), dossier 05 §5.1: 10" vehicle with no warhead, active echo and passive signature similar to the boat's; on SSBNs, not on the 1989 688s (what-if). Endurance ESTIMATE 20 min |
| Endurance | 20 min | - | ESTIMATE | MOSS Mk 70 (USA, 1976), dossier 05 §5.1: 10" vehicle with no warhead, active echo and passive signature similar to the boat's; on SSBNs, not on the 1989 688s (what-if). Endurance ESTIMATE 20 min |
| Hovering depth | 0 m | - | ESTIMATE | MOSS Mk 70 (USA, 1976), dossier 05 §5.1: 10" vehicle with no warhead, active echo and passive signature similar to the boat's; on SSBNs, not on the 1989 688s (what-if). Endurance ESTIMATE 20 min |
| Diameter | 254 mm | - | low | dossier 05 §5.1 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Sources:** dossier 05 §5.1 [WPMOSS] [GOVT]; carico.toml (armi.moss_mk70).

### Mk 46 Mod 5

*Torpedoes · United States*

The Mk 46 is NATO's 324 mm lightweight torpedo, launched from aircraft, helicopters and ships; in 1989 the version in service is the Mod 5. Official figures said “over 28 knots”, but it runs at about 45 knots for 11 km and dives to about 450 meters, with an active or passive/active seeker and a snake or circle search. The warhead is small, 44 kg. It is carried by the P-3C (4-8), the S-3 (4), the SH-60B and SH-3H helicopters (2) and by frigates in Mk 32 tubes; it is also the torpedo inside the Mk 60 CAPTOR mine.

**In the game.** It comes from above: a P-3C drops it a few hundred meters ahead of the boat, a helicopter from the hover or on a pass, always by parachute. The splash and, 5-10 seconds later, the motor and the seeker's pings are the “torpedo in the water” warning; then it searches for 6-8 minutes, acquiring within about 1.5 km. The defense: fire a decoy at once, speed up and change course, go below the layer or deeper than 450 meters; an alerted boat with decoys has a good chance of getting away.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 45 kn | - | medium | dossier 01 §6.2 (high) |
| Range at high speed | 11 km | - | medium | dossier 01 §6.2 (high) |
| Low speed | 45 kn | - | medium | dossier 01 §6.2 (high) |
| Range at low speed | 11 km | - | medium | dossier 01 §6.2 (high) |
| Maximum depth | 450 m | - | medium | dossier 01 §6.2 (high) |
| Homing head | active, passive | - | medium | dossier 01 §6.2 (high) |

**Carried by:** SH-60B Seahawk (LAMPS III), SH-2F Seasprite (LAMPS I), SH-3H Sea King, Lynx HAS.3, SH-60F Ocean Hawk, P-3C Orion, S-3A Viking, S-3B Viking.

**Carried by (typical):** Kidd (DDG-993), Knox (FF-1052), Ticonderoga (CG-47).

**Sources:** dossier 01 §6.2 [FASMk46] [NWUS]; dossier 17 §1, §2.1-2.5, §6.2, §6.7 and §8.3 [FASMK46] [HARPHAAWC] [COTE]; dossier 14 §2.7; dossier 01 §4.1; siluri.toml (siluri.mk46).

### Mk 48 ADCAP

*Torpedoes · United States*

![Mk 48 ADCAP](../figure/unita/siluro.mk48_adcap_0.png)

The Mk 48 ADCAP (Mod 5) is the successor of the Mk 48 Mod 4: the program was accelerated precisely because the West feared the Alfa's speed and depth. In production from 1985, it entered service in 1988, so in 1989 the 688s carried only a few, alongside the Mod 4s. It is still wire-guided, but with a digital, electronically scanned active and passive seeker. Open-source estimates give 55-65 knots, about 27 km at top speed and 50 km at 40 knots, and a depth beyond 800 meters; it weighs 1,676 kg, with a warhead of about 295 kg.

**In the game.** It is loaded and fired like the Mk 48 from the Weapons station, with the same settings: course, seeker mode, speed (high: 60 knots and 32 km; low: 40 knots and 50 km), RTE, ceiling, search pattern and anti-circular run. Compared with the Mod 4 the seeker acquires from farther away (2 km active, 5 km passive) and the torpedo dives to 800 meters. The loadout offers it only in missions from 1988 on, and in the first years at most 6 per load.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | wire-guided, electronically scanned active or passive homing | - | medium | dossier 14 §2.1 and §5.1 |
| Length | 5.8 m | - | medium | dossier 14 §2.1 and §5.1 |
| Diameter | 533 mm | - | medium | dossier 14 §2.1 and §5.1 |
| Weight | 1,676 kg | - | medium | dossier 14 §2.1 and §5.1 |
| Warhead | 295 kg | - | medium | dossier 14 §2.1 and §5.1 |
| In service from | 1988 | - | medium | dossier 14 §2.1 and §5.1 |
| High speed | 60 kn | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |
| Range at high speed | 32 km | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |
| Low speed | 40 kn | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |
| Range at low speed | 50 km | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |
| Maximum depth | 800 m | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |
| Wire (torpedo / boat) | 30 km / 3 km | - | ESTIMATE | dossier 01 §6.1 (medium); marginal in 1989 |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium); marginal in 1989 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Sturgeon (SSN-637).

**Sources:** dossier 14 §2.1 and §5.1-5.2 [WPMk48]; dossier 01 §2.4 (historical note) and §6.1 [WPMk48] [NWUS] [HIS]; siluri.toml (siluri.mk48_adcap); carico.toml (armi.mk48_adcap).

### Mk 48 Mod 4

*Torpedoes · United States*

![Mk 48 Mod 4](../figure/unita/siluro.mk48_0.png)

The US Navy's 533 mm heavyweight torpedo: the Mk 48 entered service in 1972, and the Mod 4, the 1989 version, was developed to catch fast, deep-diving submarines like the Alfa. It is wire-guided from the boat and then seeks the target on its own with its active or passive seeker. Official figures said only “over 28 knots, over 5 miles”: published estimates give 55 knots and 38 km, or 50 km at 40 knots. The 293 kg warhead detonates by proximity under the keel.

**In the game.** It is fired from the Weapons station, from a loaded, flooded tube with the muzzle door open. Before launch you set course, seeker mode (active, passive or both), speed (high: 55 knots and 38 km; low: 40 knots and 50 km), run-to-enable distance (RTE), ceiling and search pattern, and the anti-circular run. While the wire holds (up to 30 km from the torpedo, 3 km from the boat) you can correct its course; once the wire is cut the torpedo runs on its own. It dives to about 760 meters.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | wire-guided, then active or passive homing | - | high | dossier 14 §2.1 |
| Length | 5.8 m | - | high | dossier 14 §2.1 |
| Diameter | 533 mm | - | high | dossier 14 §2.1 |
| Weight | 1,558 kg | - | high | dossier 14 §2.1 |
| Warhead | 293 kg | - | high | dossier 14 §2.1 |
| In service from | 1980 | - | high | dossier 14 §2.1 |
| High speed | 55 kn | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Range at high speed | 38 km | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Low speed | 40 kn | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Range at low speed | 50 km | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Maximum depth | 760 m | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Wire (torpedo / boat) | 30 km / 3 km | - | ESTIMATE | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium); seeker and wire ESTIMATE |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Sturgeon (SSN-637).

**Sources:** dossier 14 §2.1 [WPMk48]; dossier 01 §6.1; siluri.toml (tools/pipeline/siluri.py).

### Mk 60 CAPTOR

*Mines · United States*

![Mk 60 CAPTOR](../figure/unita/mina.mk60_0.png)

The Mk 60 CAPTOR is an American anti-submarine mine: a Mk 46 lightweight torpedo enclosed in a moored capsule, which is released and gives chase when the mine hears a submarine passing. The submarine-laid version is 3.35 meters long and weighs 935 kg, the aircraft and ship version 3.68 meters and 1,077 kg; the diameter is 533 mm. In 1989 it was in service, on the 688s, the Sturgeons and the P-3C and S-3 patrol aircraft.

**In the game.** It is loaded into the tubes like a torpedo (one slot) and laid where enemy submarines will pass, in deep water, 200 to 900 meters (ESTIMATE). It arms after 10 minutes; it ignores surface ships and boats shallower than 30 meters, and against a submerged submarine within about 1 km it releases its Mk 46. Once laid it can no longer be controlled: lay it away from the routes of friendly submarines.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Type | captor | - | medium | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |
| Charge | 44 kg | - | high | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |
| Lethal radius | 1,000 m | - | ESTIMATE | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |
| Laying depth | 200-900 m | - | ESTIMATE | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |
| Arming delay | 10 min | - | ESTIMATE | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |
| Length | 3.4 m | - | high | dossier 14 §2.7 |
| Weight | 935 kg | - | high | dossier 14 §2.7 |
| Against | submarines | - | medium | dossier 14 §2.7 (Mk 46 in a moored capsule); radius and depth ESTIMATE |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Sturgeon (SSN-637).

**Sources:** dossier 14 §2.7 [WPCaptor]; dossier 01 §2.1-2.2 [FAS688] [WPSturgeon]; dossier 17 §2.4-2.5 [FASP3] [TWZS3]; carico.toml (armi.mk60, mine.mk60).

### Mk 67 SLMM

*Mines · United States*

![Mk 67 SLMM](../figure/unita/mina.mk67_0.png)

The US Navy's submarine-launched mobile mine (SLMM), in service since the 1980s: a modified Mk 37 torpedo serves as the vehicle. It leaves the tube, runs about 13 km along the set course and settles on the bottom, so the boat can mine a harbor or a strait without closing in. The warhead is 150 kg; it is about 4 meters long and weighs 750-800 kg.

**In the game.** It is loaded into the tubes like a torpedo (the “mining” load configuration) and launched with a course and a laying distance. After arming (10 minutes) it lies on the bottom, between 10 and 100 meters, and detonates by influence when ships or submarines pass within about 60 meters (radius ESTIMATE). It can no longer be commanded: lay it where the enemy will pass, away from friendly routes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Type | influenza | - | medium | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Charge | 150 kg | - | high | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Lethal radius | 60 m | - | ESTIMATE | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Laying depth | 10-100 m | - | ESTIMATE | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Arming delay | 10 min | - | ESTIMATE | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Run to laying point | 13 km | - | high | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |
| Length | 4.1 m | - | medium | dossier 14 §2.6 |
| Weight | 754 kg | - | medium | dossier 14 §2.6 |
| Against | ships and submarines | - | medium | dossier 14 §2.6 (13 km run, 150 kg warhead); radius, depth and speed ESTIMATE |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Sturgeon (SSN-637).

**Sources:** dossier 14 §2.6 [WPSLMM] [FASMk67]; carico.toml (mine.mk67).

### P-700 Granit (SS-N-19)

*Missiles · Soviet Union*

![P-700 Granit (SS-N-19)](../figure/unita/missile.p700_0.png)

The P-700 Granit (SS-N-19) is the large Soviet anti-ship missile that entered service in 1983: 24 on the Oscars, 20 on the cruiser Kirov, 12 on the carrier Kuznetsov, launched from inclined canisters that are flooded before firing. It flies high at Mach 2.5 for most of its route and drops to about 25 meters, at Mach 1.5-1.6, after finding its targets; the range is about 550 km, the warhead 750 kg or nuclear. Sources describe salvos of up to 24 missiles that share data and divide the targets among themselves, but there are doubts on this point. By 1989 the last Soviet radar satellite had already been launched: a naval group keeping radar silence was hard to locate.

**In the game.** It does not threaten the boat but the ships the 688 is escorting: in escort missions an Oscar or a Kirov may fire a salvo at the group. The launch is easy to hear: regular transients every 3-5 seconds and the noise of the rockets, out to tens of kilometers (ESTIMATE). In flight the missile reveals itself only when it switches on its seeker radar, which the ESM recognizes: the real defense is to find and sink the Oscar before it fires.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 10 m | - | low | extracted/navi/p700/RAPPORTO.md |
| Beam | 2.6 m | - | low | extracted/navi/p700/RAPPORTO.md |
| Maximum speed | 1,434 kn | in the 1989 game: 860 kn | low | dossier 01 §6.4 [WPGranit] |

**Carried by (typical):** Kirov (Project 1144), Oscar II (Project 949A).

**Sources:** dossier 01 §6.4 [WPGranit]; dossier 05 §0.1 item 8, §3.1, §3.3 and §3.5 [RWP700] [NPK206] [WPUSA]; emettitori.toml (radar.granit); classi.toml (p700).

### PMR-1 Kal'mar

*Mines · Soviet Union*

![PMR-1 Kal'mar](../figure/unita/mina.pmr1_0.png)

The PMR-1 “Kal'mar” is a Soviet anti-submarine rocket rising mine in service from 1970: instead of a torpedo, when it detects a submarine acoustically it fires an underwater rocket at it. It is as long as a torpedo, 7.8 meters by 533 mm and 1,700 kg, with a 200 kg charge, and is laid from submarine tubes. It hits boats between 30 and 400 meters moving at 6-30 knots; covering all depths required two lines of mines. One source described it as a 400 mm torpedo mine, also used against ships, but Russian sources contradict this.

**In the game.** When you command the Alfa it is loaded into the tubes in place of a torpedo (one slot) and laid on seabeds of 200-1,000 meters; the mine sits at about 300 meters (ESTIMATE). After 10 minutes it arms and attacks only submerged submarines passing above it within about 100 meters, ignoring ships. Blocking a passage takes several of them, laid close together.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Type | mina_razzo | - | medium | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |
| Charge | 200 kg | - | high | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |
| Lethal radius | 100 m | - | ESTIMATE | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |
| Laying depth | 200-1,000 m | - | ESTIMATE | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |
| Arming delay | 10 min | - | ESTIMATE | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |
| Length | 7.8 m | - | medium | dossier 14 §2.12 [RuPMR1] [AMPMR2] |
| Weight | 1,700 kg | - | medium | dossier 14 §2.12 [RuPMR1] [AMPMR2] |
| Against | submarines | - | medium | dossier 14 §2.12 [RuPMR1] [AMPMR2]: 200 kg charge, targets at 30-400 m; radius half that of the PMR-2, water depths as for the PMR-2, rocket depth and error ESTIMATE |

**Sources:** dossier 14 §2.12 [RuPMR1] [AMPMR2] [NavEnc705]; carico.toml (armi.pmr1, mine.pmr1).

### PMR-2

*Mines · Soviet Union*

![PMR-2](../figure/unita/mina.pmr2_0.png)

The PMR-2 (PMK-1 in the Soviet Union), from 1972 or 1973, is the successor of the PMR-1: an anti-submarine rocket rising mine 7.83 meters long, 533 mm in diameter and weighing 1,850 kg, with a 175 kg charge (the export version carries more). It is laid on seabeds of 200-1,000 meters and sits at a depth of 200-400 meters; when it hears a submarine running at a depth of 50 to 200 meters, in an upward-looking 160-degree sector, it fires a rocket at it at 80-100 meters per second, and the attack lasts at most 7 seconds. Its radius, about 200 meters, is double that of the PMR-1.

**In the game.** It is the Alfa's default mine: it is loaded into the tubes (one slot) and laid on deep seabeds, 200-1,000 meters. After 10 minutes it arms and attacks only submerged submarines passing above it within about 200 meters; ships do not set it off. Lay it in the channels the enemy must pass through, away from friendly routes: once in the water it can no longer be controlled.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Type | mina_razzo | - | medium | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |
| Charge | 175 kg | - | high | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |
| Lethal radius | 200 m | - | ESTIMATE | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |
| Laying depth | 200-1,000 m | - | ESTIMATE | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |
| Arming delay | 10 min | - | ESTIMATE | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |
| Length | 7.8 m | - | medium | dossier 14 §2.12 [AMPMR2] [WFPMR2] |
| Weight | 1,850 kg | - | medium | dossier 14 §2.12 [AMPMR2] [WFPMR2] |
| Against | submarines | - | medium | dossier 14 §2.12 [AMPMR2] [WFPMR2]: radius 200 m in a 160-degree upward sector, water depths 200-1000 m, mine at 200-400 m; rocket depth and error ESTIMATE |

**Carried by:** Alfa (Project 705).

**Sources:** dossier 14 §2.12 [AMPMR2] [WFPMR2]; carico.toml (armi.pmr2, mine.pmr2, predefinite.urss); forum.allmines.net (PMR-2: submarines at 50-200 m depth).

### RPK-2 Vyuga (SS-N-15)

*Missiles · Soviet Union*

![RPK-2 Vyuga (SS-N-15)](../figure/unita/missile.vyuga_0.png)

The RPK-2 Vyuga (SS-N-15) is a Soviet anti-submarine missile fired from the 533 mm tube, the counterpart of the American SUBROC: it leaves the water, flies unguided to the computed point and drops its payload there. It was adopted in 1969 (Western estimates say 1973), with a range of 10 to 45 km; tested on the diesel submarine S-65, its first carriers were the Project 705 boat K-64 and the Victor Is (Project 671V), and the other Victors, the Akulas, the Oscars and the Typhoons also carried it. In 1989 it carried a nuclear warhead (dossier 05), whose large area of effect makes up for the lack of guidance; the conventional depth-charge version, cited by a single source, is a simplification in the game.

**In the game.** It cannot be loaded: in the game it is a computer-controlled weapon and carries a conventional depth charge, a simplification of the load (dossier 14) in place of the real nuclear warhead; it is used mainly by the Victor III and, only as a variant, by the Alfa. The enemy boat fires it from a depth of 50-60 meters at the 688's estimated position: you hear the launch and then the rocket. It has no seeker, so decoys are useless: all that matters is getting quickly away from where the enemy thinks you are.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | anti-submarine rocket from the tube, depth charge | - | low | dossier 14 §2.11 |
| Speed | 0 kn | - | low | dossier 14 §2.11 |
| Range | 45 km | - | low | dossier 14 §2.11 |
| Warhead | nuclear | conventional depth charge (a loadout simplification) | medium | dossier 05 §0.1 item 7 and §3.1 [RWVyuga] |
| Length | 8.2 m | - | low | dossier 14 §2.11 |
| Weight | 1,800 kg | - | low | dossier 14 §2.11 |
| In service from | 1969 | - | low | dossier 14 §2.11 |

**Carried by (typical):** Akula I (Project 971), Typhoon (Project 941), Victor I (Project 671), Victor III (Project 671RTM).

**Sources:** dossier 14 §1.3 and §2.11 [WPVyuga]; dossier 05 §0.1 item 7, §3.1-3.2 and §7.2 [RWVyuga]; dossier 01 §6.3 [WPRPK6]; carico.toml (armi.vyuga); ru.wikipedia “Vyuga (raketny kompleks)” (adopted August 4, 1969); ot-a-do-ya.org RPK-2; russianships.info, Project 671.

### SAET-60M

*Torpedoes · Soviet Union*

![SAET-60M](../figure/unita/siluro.saet60m_0.png)

The SAET-60M is a 1969 Soviet 533 mm torpedo with a passive-only acoustic seeker that listens for the target's noise. It runs at 40 knots for about 15 km; the warhead is 300 kg, though one source gives 100. Sources describe it as an anti-ship weapon or a dual-purpose anti-ship and anti-submarine one, and some list it in the Alfa's load alongside the SET-65.

**In the game.** When you command the Alfa it is loaded into the torpedo tubes and fired with course, RTE, ceiling and pattern; the seeker is passive only and there is a single speed (40 knots, 15 km). It suits noisy, fast targets, ships or submarines running at full speed; a slow, quiet boat, or a decoy, fools it easily. It does not dive below 200 meters (ESTIMATE).

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | passive homing | - | low | dossier 14 §2.9 |
| Length | 7.5 m | - | low | dossier 14 §2.9 |
| Diameter | 533 mm | - | low | dossier 14 §2.9 |
| Weight | 1,800 kg | - | low | dossier 14 §2.9 |
| Warhead | 300 kg | - | low | dossier 14 §2.9 |
| In service from | 1969 | - | low | dossier 14 §2.9 |
| High speed | 40 kn | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |
| Range at high speed | 15 km | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |
| Low speed | 40 kn | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |
| Range at low speed | 15 km | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |
| Maximum depth | 200 m | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |
| Homing head | passive | - | medium | dossier 14 §2.9 (low); depth and seeker ESTIMATE |

**Carried by:** Alfa (Project 705).

**Carried by (typical):** Foxtrot (Project 641).

**Sources:** dossier 14 §1.3 and §2.9 [NavEnc705]; dossier 01 §6.1 [NWRU]; dossier 05 §5.3; siluri.toml (siluri.saet60m); carico.toml (armi.saet60m).

### SET-65

*Torpedoes · Soviet Union*

![SET-65](../figure/unita/siluro.set65_0.png)

The SET-65 is the Soviet 533 mm anti-submarine torpedo that entered service in 1965, with an active and passive acoustic seeker that acquires at about 800 meters. It runs at 40 knots for 15-16 km at depths between 20 and 400 meters, with a 205-240 kg warhead. Together with the 53-65K it was the Alfa's main load in 1989, about twenty weapons in all according to the sources.

**In the game.** It is the Alfa's default anti-submarine torpedo: it is loaded into the five torpedo tubes and fired from the Weapons station. It has no wire and a single speed (40 knots, 16 km): before launch choose course, seeker mode, RTE, ceiling and pattern, then it runs on its own. The seeker hears little (800 meters active, 1,500 passive): you need a good firing solution and an RTE close to the target.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | active or passive homing | - | medium | dossier 14 §2.9 |
| Length | 7.8 m | - | medium | dossier 14 §2.9 |
| Diameter | 533 mm | - | medium | dossier 14 §2.9 |
| Weight | 1,900 kg | - | medium | dossier 14 §2.9 |
| Warhead | 205 kg | - | medium | dossier 14 §2.9 |
| In service from | 1965 | - | medium | dossier 14 §2.9 |
| High speed | 40 kn | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |
| Range at high speed | 16 km | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |
| Low speed | 40 kn | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |
| Range at low speed | 16 km | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |
| Maximum depth | 400 m | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |
| Homing head | active, passive | - | medium | dossier 14 §2.9 (medium); depth and seeker ESTIMATE |

**Carried by:** Alfa (Project 705).

**Carried by (typical):** Kara (Project 1134B), Udaloy (Project 1155), Foxtrot (Project 641), Victor III (Project 671RTM).

**Sources:** dossier 14 §1.3 and §2.9 [NavEnc705] [Legion705]; dossier 01 §6.1 [RWSET65] [NWRU]; siluri.toml (siluri.set65); carico.toml (armi.set65, carichi.alfa).

### Spearfish

*Torpedoes · United Kingdom*

The Spearfish is the British heavyweight torpedo meant to replace the Tigerfish: it entered full production in 1988 but entered service only in 1992-94, so in 1989 it was not yet aboard. It is wire-guided, with an active and passive seeker, and its 300 kg warhead is aluminized PBX explosive. The 1981 requirement called for over 60 knots for about 21 km; 80 knots have also been reported, and at low speed the range reaches about 56 km. Its speed drops with depth.

**In the game.** It is a “what-if” weapon: it appears only in scenarios set after 1989, on computer-controlled British boats, and cannot be loaded. In the game it does 60 knots for 21 km or 30 knots for 56 km, acquires from 2 km active and 5 km passive and turns tighter than the Mk 48. While it is on the wire, defend against it as against the Tigerfish (break the wire, then decoys and maneuvering), but it is too fast to hope to outrun it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 60 kn | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |
| Range at high speed | 21 km | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |
| Low speed | 30 kn | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |
| Range at low speed | 56 km | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |
| Maximum depth | 600 m | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |
| Wire (torpedo / boat) | 30 km / 3 km | - | ESTIMATE | dossier 01 §6.1 (medium); not in service in 1989 |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium); not in service in 1989 |

**Sources:** dossier 01 §1 and §6.1 [WPSpear] [NWBR]; dossier 14 §5.2; siluri.toml (siluri.spearfish).

### Sting Ray Mod 0

*Torpedoes · United States*

The Stingray (Sting Ray) Mod 0 is the British lightweight torpedo that entered service in 1983; the first rounds were rushed out for the Falklands in 1982. It is 324 mm in calibre, 2.6 m long and weighs 267 kg, with a 45 kg Torpex shaped charge meant to pierce the double hulls of Soviet submarines. The sources give it 45 knots, a range of 8-11 km and a depth capability down to 800 m; after launch it searches actively and then homes on its own, actively and passively. It is dropped by helicopters and patrol aircraft; it reached the ships' STWS tubes (the Mk 2, since the Mk 1 is built for the Mk 46) only later, perhaps after 1989.

**In the game.** In the game it comes from the Lynx, two per sortie. It goes down to 800 meters against the Mk 46's 450, at the same 45 knots: depth will not save you, and you will not outrun it. Its active ping can be heard: when you hear it, launch the decoy and change depth and course together. The shaped charge is powerful but small, and the damage model does not yet treat it differently from an ordinary charge.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 45 kn | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |
| Range at high speed | 11 km | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |
| Low speed | 45 kn | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |
| Range at low speed | 11 km | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |
| Maximum depth | 800 m | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |
| Homing head | active, passive | - | medium | docs/ricerca/38 (medium); acquisition ESTIMATE |

**Carried by:** Lynx HAS.3.

**Sources:** dossier 38 §3 and §4 [seaforces] [Naval Technology] [Navy Lookout] [UK Defence Journal] [Wikipedia Sting Ray]; siluri.toml [siluri.stingray].

### TEST-71M

*Torpedoes · Soviet Union*

![TEST-71M](../figure/unita/siluro.test71m_0.png)

The TEST-71 (1971) and its TEST-71M version (about 1977) are the Soviet 533 mm wire-guided torpedoes, with the KTU-71 wire and the “Sapfir” active and passive seeker, which acquires within about 800 meters. Sources give 40 knots for 15 km; the Russian one distinguishes 35 knots for attack and 24 knots for cruise, for 15 km. It dives to 400 meters and carries a 205 kg warhead. Its presence aboard the Alfa is not confirmed.

**In the game.** When you command the Alfa it is loaded only if the mission declares it; it is the Soviet boat's only wire-guided torpedo. It is set up like the Mk 48 (course, seeker, high speed 40 knots and 15 km or low speed 24 knots and 20 km, RTE, ceiling, pattern), and while the wire holds, up to 20 km from the torpedo and 2 km from the boat, you can correct its course and reject decoys. The seeker hears little: bring it close to the target over the wire before enabling it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | wire-guided, active or passive homing | - | low | dossier 14 §2.9 |
| Length | 7.9 m | - | low | dossier 14 §2.9 |
| Diameter | 533 mm | - | low | dossier 14 §2.9 |
| Weight | 1,800 kg | - | low | dossier 14 §2.9 |
| Warhead | 205 kg | - | low | dossier 14 §2.9 |
| In service from | 1977 | - | low | dossier 14 §2.9 |
| High speed | 40 kn | - | medium | dossier 01 §6.1 (medium) |
| Range at high speed | 15 km | - | medium | dossier 01 §6.1 (medium) |
| Low speed | 24 kn | - | medium | dossier 01 §6.1 (medium) |
| Range at low speed | 20 km | - | medium | dossier 01 §6.1 (medium) |
| Maximum depth | 400 m | - | medium | dossier 01 §6.1 (medium) |
| Wire (torpedo / boat) | 20 km / 2 km | - | ESTIMATE | dossier 01 §6.1 (medium) |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium) |

**Carried by (typical):** Akula I (Project 971), Victor III (Project 671RTM).

**Sources:** dossier 01 §2.4 and §6.1 [RWTEST71] [NWRU]; dossier 14 §2.9; siluri.toml (siluri.test71m); carico.toml (armi.test71m).

### Tigerfish Mk 24 Mod 1

*Torpedoes · United Kingdom*

The Mk 24 Tigerfish is the British heavyweight torpedo of Royal Navy submarines such as the Trafalgars of 1989: wire-guided, then homing with a passive and, optionally, active seeker. The first model (Mod 0, 1980) was unreliable and often lost its wire at launch, so that it worked only about 40% of the time; the Mods 1 and 2 of 1987 improved it. It is slow compared with the Mk 48: about 35 knots for 13-21 km, or 24 knots for 27-39 km. It dives to 442 meters and carries a Torpex charge of between 134 and 340 kg, depending on the source.

**In the game.** It cannot be loaded on the 688 or the Alfa: it is the weapon of the computer-controlled British boats. In the game it runs at 35 knots for 17 km or 24 knots for 33 km, and over the wire the operator can correct its course and reject decoys. Against a torpedo still on the wire a decoy alone is of little use: force the firing boat to maneuver until the wire breaks, then fire decoys, turn hard and change depth.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | wire-guided, active or passive homing | - | medium | dossier 01 §6.1, §2.3 |
| Length | 6.5 m | - | medium | dossier 01 §6.1, §2.3 |
| Diameter | 533 mm | - | medium | dossier 01 §6.1, §2.3 |
| Weight | 1,550 kg | - | medium | dossier 01 §6.1, §2.3 |
| Warhead | 134 kg | - | medium | dossier 01 §6.1, §2.3 |
| In service from | 1987 | - | medium | dossier 01 §6.1, §2.3 |
| High speed | 35 kn | - | medium | dossier 01 §6.1 (medium) |
| Range at high speed | 17 km | - | medium | dossier 01 §6.1 (medium) |
| Low speed | 24 kn | - | medium | dossier 01 §6.1 (medium) |
| Range at low speed | 33 km | - | medium | dossier 01 §6.1 (medium) |
| Maximum depth | 442 m | - | medium | dossier 01 §6.1 (medium) |
| Wire (torpedo / boat) | 25 km / 3 km | - | ESTIMATE | dossier 01 §6.1 (medium) |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium) |

**Carried by (typical):** Trafalgar (Royal Navy).

**Sources:** dossier 01 §2.3 and §6.1 [WPTiger] [NWBR]; dossier 14 §1.4; dossier 05 §5.3-5.4; siluri.toml (siluri.tigerfish).

### Tp 42 (Tp 422)

*Torpedoes · Sweden*

The Tp 42 is the Swedish 400 mm lightweight torpedo, introduced in 1975 and made by FFV. The Tp 422 is the version for anti-submarine helicopters, which drop it without a parachute. Its performance has never been published: speed, range, warhead and seeker remain unknown in open sources. In the Swedish Navy it is carried by the Hkp 4 helicopter, the naval Vertol 107, which carries two and hunts submarines with the HS-73 dipping sonar.

**In the game.** In the game it is dropped by the Hkp 4, which lays no buoys: first it lowers the HS-73 on the datum and pings at around 10 kHz, and that ping is the alarm. The figures are all estimates: it runs at 30 knots for 10 km or at 20 knots for 20 km, it is not wire-guided, it acquires within 500 m active and 800 m passive with a head that looks 40 degrees to each side, and it does not follow below 200 meters; it is not dropped where the bottom is shallower than 15 meters. The defense: decoy, hard turn and flank speed, because at 32 knots the 688 is faster than the torpedo; where the bottom allows, go below 200 meters. The warhead weight is not published: in the game it is 45 kg (ESTIMATE), like the Mk 46's (44 kg).

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 30 kn | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |
| Range at high speed | 10 km | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |
| Low speed | 20 kn | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |
| Range at low speed | 20 km | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |
| Maximum depth | 200 m | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |
| Homing head | active, passive | - | medium | docs/ricerca/35 (low): 400 mm, 1975; the rest ESTIMATE |

**Carried by:** Hkp 4 (Vertol 107).

**Sources:** dossier 35 §5 [Jane's, summarized] [Military Periscope]; dossier 35 §1-2 [AEROSEUM-HKP4] [AVROSYS-HKP4]; siluri.toml (siluri.tp42); asw_aereo.toml (mezzi.hkp4); dossier 01 §6.2 (Mk 46: 44 kg warhead) [FASMk46].

### UGM-109B Tomahawk TASM

*Missiles · United States*

![UGM-109B Tomahawk TASM](../figure/unita/missile.tasm_0.png)

The UGM-109B TASM is the anti-ship version of the Tomahawk, in service from 1983 and retired in the early 1990s. From a torpedo tube it leaves in a canister and ignites its rocket while still underwater; from the VLS tubes of the Flight II boats it is launched without taking any torpedo room slots. It flies at about 245 meters per second and has a useful range of about 460 km, with a 450 kg warhead. It was an area weapon: after up to half an hour of flight it searched in a serpentine pattern with ESM and radar, and in 1980s simulations it hit other ships more often than the designated target.

**In the game.** It is the “Tomahawk” of the original missions: load it into a tube (one slot) or into the VLS tubes of the Flight II and 688I boats, and fire it against ships from periscope depth with a solid-track contact. In half an hour of flight the target moves several miles and the missile settles for the first ship it finds: watch out for neutral and friendly ships in the area. After launch, as with the Harpoon, leave the launch point.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | inertial, active radar, sea-skimming | - | high | dossier 14 §2.3 |
| Speed | 475 kn | - | high | dossier 14 §2.3 |
| Range | 460 km | - | high | dossier 14 §2.3 |
| Warhead | 450 kg | - | high | dossier 14 §2.3 |
| Length | 6.2 m | - | high | dossier 14 §2.3 |
| Weight | 1,590 kg | - | high | dossier 14 §2.3 |
| In service from | 1983 | - | high | dossier 14 §2.3 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Sturgeon (SSN-637).

**Sources:** dossier 14 §2.3 and §3.6 [DSM109]; dossier 05 §0.1 items 2 and 4, §2.1-2.3 [DS109] [NG2] [GAO95]; dossier 01 §6.4; carico.toml (armi.tasm, predefinite.usa).

### UGM-109C Tomahawk TLAM-C

*Missiles · United States*

![UGM-109C Tomahawk TLAM-C](../figure/unita/missile.tlam_c_0.png)

![UGM-109C Tomahawk TLAM-C](../figure/unita/missile.tlam_c_1.png)

The UGM-109C TLAM-C is the conventional land-attack Tomahawk, in service from 1986, with a 450 kg warhead. It flies over the sea on inertial navigation, corrects its course at the coast by comparing radar altimeter readings with terrain maps (TERCOM), and in the final phase with images of the target (DSMAC). From a submarine the range drops by about 30%, from 1,250 to about 875 km, because the booster takes the place of part of the fuel. Mission planning ashore could take up to 72 hours, and aboard it took about an hour to launch.

**In the game.** It is embarked only if the mission calls for a land attack: in the tubes on Flight I boats, at the expense of torpedo slots, or in the 12 VLS tubes on Flight II and 688I boats. It is not fired at a target in sight: the mission comes already planned, and the boat must reach the planned launch area (5-10 mile radius, ESTIMATE) and launch there after the preparation. The launch reveals the boat's position: then get away quickly.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | inertial, TERCOM and DSMAC | - | high | dossier 14 §2.3 |
| Speed | 475 kn | - | high | dossier 14 §2.3 |
| Range | 1,250 km | - | high | dossier 14 §2.3 |
| Warhead | 450 kg | - | high | dossier 14 §2.3 |
| Length | 6.2 m | - | high | dossier 14 §2.3 |
| Weight | 1,490 kg | - | high | dossier 14 §2.3 |
| In service from | 1986 | - | high | dossier 14 §2.3 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Iowa (BB-61).

**Sources:** dossier 14 §2.3 and §3.6 [DSM109]; dossier 05 §0.1 item 3, §2.2 and §2.4 [DS109] [GAO95] [FASCMSA]; carico.toml (armi.tlam_c, carichi.los_angeles_flight2).

### UGM-84 Harpoon

*Missiles · United States*

![UGM-84 Harpoon](../figure/unita/missile.harpoon_0.png)

![UGM-84 Harpoon](../figure/unita/missile.harpoon_1.png)

The UGM-84 Sub-Harpoon has been the anti-ship missile of American attack submarines since 1981; in 1989 the A, C (sea-skimming, from 1982) and D (Block 1C, from 1985) versions were aboard. It leaves the tube in a capsule that rises to the surface by buoyancy; only on broaching do the caps come off and the rocket ignite, then a turbojet carries it at about Mach 0.85, skimming the sea. The J-band active radar switches on at a preset distance from the predicted point; the warhead is 221 kg and the range from a submarine about 110-140 km. Each capsule takes the place of a torpedo.

**In the game.** It is loaded into a tube like a torpedo and fired from the Weapons station against ships only: it needs an identified target with a solid track, at least 5 miles of range and periscope depth. The missile flies straight to the predicted point and then searches with its radar, so a good estimate of the target's range and course pays off. The launch can be seen and heard (capsule, rocket smoke), and the straight flight path gives away the launch point: after the salvo, get away.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | inertial, J-band active radar; capsule from the tube | - | medium | dossier 14 §2.2 |
| Speed | 467 kn | 560 kn | medium | dossier 05 §0 Conventions |
| Range | 140 km | - | medium | dossier 14 §2.2 |
| Warhead | 221 kg | - | medium | dossier 14 §2.2 |
| Length | 3.80 m | 4.6 m | medium | dossier 05 §6.1 |
| Weight | 1,300 kg | - | medium | dossier 14 §2.2 |
| In service from | 1981 | - | medium | dossier 14 §2.2 |

**Carried by:** Los Angeles (SSN-688, Flight I).

**Carried by (typical):** Iowa (BB-61), Kidd (DDG-993), Knox (FF-1052), Ticonderoga (CG-47), Sturgeon (SSN-637), Trafalgar (Royal Navy).

**Sources:** dossier 14 §2.2 and §3.6 [DSM84]; dossier 05 §0.1 item 1, §1.1-1.7 and §7.2 [DS84] [USNI77]; dossier 01 §6.4; carico.toml (armi.harpoon).

### UMGT-1 Orlan

*Torpedoes · Soviet Union*

The UMGT-1 “Orlan” is the 1981 Soviet 400 mm lightweight torpedo, with an active and passive seeker: it runs at 41 knots for 8 km and dives to 500-550 meters, with a warhead of about 60 kg. The Ka-27 helicopter drops it, and it is also the payload of the Vodopad anti-submarine missile (SS-N-16), launched from the tubes of the Victor III, Akula and Oscar out to 50 km. It enters the water at 60-65 meters per second with the motor already running, descends to 40-50 meters and starts turning left.

**In the game.** It is the most serious stand-off threat: a Victor III or an Akula fires it with the Vodopad from tens of kilometers away, and the first sign is the rocket, then the splash of the torpedo under its parachute; between splashdown and the seeker going active there are 20-40 seconds (ESTIMATE). Get moving at once: fire a decoy, speed away from the splash point and change depth. The torpedo dives to 550 meters, so depth alone is not enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High speed | 41 kn | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |
| Range at high speed | 8 km | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |
| Low speed | 41 kn | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |
| Range at low speed | 8 km | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |
| Maximum depth | 550 m | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |
| Homing head | active, passive | - | medium | dossier 17 §6.7 (high/medium); warhead and acquisition ESTIMATE |

**Carried by (typical):** Kirov (Project 1144).

**Sources:** dossier 17 §3.2, §6.7 and §8.3 [ART-Be12] [RW-UMGT1] [ART-Ka27]; dossier 01 §6.2-6.3 [NWRU] [WPRPK6]; dossier 05 §0.1 item 7, §3.1-3.2 [RWVodopad] [DSRM671]; siluri.toml (siluri.umgt1).

### USET-80

*Torpedoes · Soviet Union*

![USET-80](../figure/unita/siluro.uset80_0.png)

The USET-80 is the Soviet 533 mm anti-submarine torpedo of the 1980 generation, with an active and passive seeker; sources also credit it with wake homing. Sources give 43-50 knots and 18-20 km, with a warhead of 200 to 300 kg. They disagree on depth: 1,000 meters according to the Russian source, “over 400” according to another. Open sources do not show it aboard the Alfa, and it is the anti-submarine “Type 53” of the original game.

**In the game.** When you command the Alfa it is loaded only if the mission provides for it. It is not wire-guided: before launch, at the Weapons station, set course, seeker mode (active, passive or both), speed (high: 45 knots and 18 km; low: 35 knots and 24 km), RTE, ceiling and pattern, then the torpedo runs on its own. It dives to 1,000 meters, so no boat escapes it by going deep.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | active or passive homing | - | low | dossier 14 §2.9 |
| Length | 7.9 m | - | low | dossier 14 §2.9 |
| Diameter | 533 mm | - | low | dossier 14 §2.9 |
| Weight | 2,000 kg | - | low | dossier 14 §2.9 |
| Warhead | 250 kg | - | low | dossier 14 §2.9 |
| In service from | 1980 | - | low | dossier 14 §2.9 |
| High speed | 45 kn | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |
| Range at high speed | 18 km | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |
| Low speed | 35 kn | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |
| Range at low speed | 24 km | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |
| Maximum depth | 1,000 m | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |
| Homing head | active, passive | - | medium | dossier 01 §6.1 (medium); low speed ESTIMATE |

**Carried by (typical):** Akula I (Project 971), Victor III (Project 671RTM).

**Sources:** dossier 14 §2.9; dossier 01 §6.1 [RWUSET80] [NWRU]; siluri.toml (siluri.uset80); carico.toml (armi.uset80).

### UUM-125 Sea Lance

*Missiles · United States*

![UUM-125 Sea Lance](../figure/unita/missile.sea_lance_0.png)

The UUM-125 Sea Lance was conceived in 1980 as the successor to SUBROC and ASROC: a 21-inch capsule fired from the torpedo tube that carries a Mk 50 lightweight torpedo out to a distant point and lowers it there by parachute; the Mk 50 itself was not yet in service in 1989 either. Boeing won the contract in 1982; the nuclear version was deferred, and the conventional one was canceled in 1990 while still in development. So in 1989 it was not in service, but the original game included it in the load of two missions.

**In the game.** It is a “what-if” weapon: it is loaded (one slot, like a torpedo) only with the corresponding option or in the two original missions that include it. It is fired from the Weapons station against a submarine with a solid-track contact, under the same conditions as the tube 7 missiles; the weapon reaches the predicted point in a few minutes, where the Mk 50 starts searching on its own. Range and performance are ESTIMATES (about 185 km in the game).

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | inertial; capsule, then a Mk 50 light torpedo by parachute | - | low | dossier 14 §2.5 |
| Speed | 860 kn | - | low | dossier 14 §2.5 |
| Range | 185 km | - | low | dossier 14 §2.5 |
| Warhead | 45 kg | - | low | dossier 14 §2.5 |
| Length | 6.2 m | - | low | dossier 14 §2.5 |
| Weight | 1,400 kg | - | low | dossier 14 §2.5 |
| In service from | 0 | - | low | dossier 14 §2.5 |
| In 1989 | not yet in service | - | low | dossier 14 §2.5 |

**Sources:** dossier 14 §2.5, §4.2 and §5.2 [WPSeaLance] [DSM125]; dossier 01 §6.2-6.3 [WPSUBROC] [WPMk50]; carico.toml (armi.sea_lance).

### VA-111 Shkval

*Torpedoes · Soviet Union*

![VA-111 Shkval](../figure/unita/siluro.shkval_0.png)

The VA-111 Shkval is a Soviet 533 mm supercavitating rocket torpedo: it runs at about 200 knots, but only for about 11 km, with a 210 kg warhead. It had been in service since 1977, but the West learned of it only in the 1990s: in 1989 it was a secret weapon. Alfa data sheets mention “20 Shkval instead of torpedoes”, but no source names a boat that actually carried them; one describes it as an unguided weapon against incoming torpedoes.

**In the game.** It cannot be loaded: it is a computer-only weapon, in selected missions, and the American library does not know it. It has neither seeker nor wire and runs straight, so decoys are useless and you cannot outrun it: the only defense is not to be on its track. It is dangerous only at close range, within ten kilometers or so: against an Alfa, keep your distance and shoot first.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Guidance | supercavitating rocket, unguided | - | low | dossier 14 §2.10 |
| Length | 8.2 m | - | low | dossier 14 §2.10 |
| Diameter | 533 mm | - | low | dossier 14 §2.10 |
| Weight | 2,700 kg | - | low | dossier 14 §2.10 |
| Warhead | 210 kg | - | low | dossier 14 §2.10 |
| In service from | 1977 | - | low | dossier 14 §2.10 |
| Speed | 200 kn | - | low | dossier 14 §2.10 |
| Range | 11 km | - | low | dossier 14 §2.10 |

**Sources:** dossier 14 §1.3 and §2.10 [WPShkval] [WPAlfa] [GS705] [Legion705] [NavEnc705]; carico.toml (armi.shkval).
<!-- fine: unita_armi -->
