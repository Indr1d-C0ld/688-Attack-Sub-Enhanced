# 15. Sensors

The entries for the simulation's sensors, from the game's Encyclopedia: sonars, radars, ESM receivers, periscopes and buoys.

<!-- generato: unita_sensori -->
### AN/APS-115

*Radars · United States*

The P-3C Orion's search radar in 1989: two antennas, in the nose and the tail, give 360-degree X-band coverage. It derives from the APS-80 of the first Orions and sees a large ship beyond a hundred miles; against a raised periscope the range drops sharply, and in heavy seas it almost vanishes. The APS-137 successor reached the Orions only in the 1990s.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 6 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 100 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** P-3C Orion.

**Sources:** dossier 11 §1.4 [WPAPS] [RTAPS] [APL97]; dossier 11 §6.4; emettitori.toml (radar.aps115).

### AN/APS-116

*Radars · United States*

The X-band radar of the S-3A Viking, the carriers' anti-submarine aircraft. It has a mode built for periscopes: the antenna turns at 300 rpm with 2,000 pulses per second, a 2.4-degree beam and one-foot resolution, and an automatic detector confirms a target that appears in 13 sweeps out of 25. It was the American answer to submarine ESM: many sweeps in a few seconds to catch even a very short exposure. In 1989 it still flies from Pacific carriers; on the Atlantic ones the S-3As are giving way to S-3Bs.

**In the game.** On the ESM its signature is unmistakable: an almost continuous buzz, one sweep every 0.2 seconds. Against this radar even five seconds of exposure mean 25 chances of being seen: if you hear it, lower everything and go deep. The Viking switches it on in short bursts, one or two sweeps, then stays silent for minutes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 0.2 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 8 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 3 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 150 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** S-3A Viking.

**Sources:** dossier 11 §3.3 and §5.1 [APL97]; dossier 17 §2.5 [WPS3] [TWZS3] and §8.2; emettitori.toml (radar.aps116).

### AN/APS-124

*Radars · United States*

The surface search radar of the SH-60B Seahawk, the US Navy's LAMPS III helicopter, in service from 1983. It works in X band with 350 kW peak power and a narrow 1.2-degree beam, and the antenna can turn at up to 120 rpm; instrumented range is 160 miles. Its main job is finding ships and designating them beyond the mother ship's horizon; when hunting submarines the helicopter works with sonobuoys and MAD.

**In the game.** On the ESM it is a fast, recognizable signature, one sweep every half second or so: a helicopter is close. It is switched on for 30-60 seconds and then off for a few minutes, so silence does not mean it has gone. In a calm sea it sees a periscope at about 5 miles, and at 2 in sea state 4.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 0.8 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 60 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** SH-60B Seahawk (LAMPS III).

**Sources:** dossier 11 §1.4 [ARMSAPS124] [MPAPS124], §3.3 and §6.1-6.2; dossier 17 §8.2; emettitori.toml (radar.aps124).

### AN/APS-137 ISAR

*Radars · United States*

The ISAR radar of the S-3B Viking, operational from July 1988: besides searching, it forms an image of a ship to classify it. It inherits the APS-116's periscope mode, with 300 rpm and 2,000 pulses per second. In 1989 it is on the S-3Bs of Atlantic carriers; P-3Cs will only receive it with the upgrades of the late 1990s, so in this period the Orion still carries the APS-115.

**In the game.** It is the most dangerous radar in the game for a periscope: in a calm sea it sees you at about 10 miles, and the 0.2-second sweep piles up chances with every second of exposure. Its ESM signature is unique: when it appears the aircraft is hunting periscopes specifically. Lower everything and change depth.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 0.2 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 10 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 150 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** S-3B Viking.

**Sources:** dossier 11 §1.4 and §2 [APL97]; dossier 17 §1 and §2.5 [FASS3] [FASP3]; emettitori.toml (radar.aps137).

### AN/AQS-13B

*Sonars · United States*

![AN/AQS-13B](../figure/unita/sonar.aqs13b_0.png)

The dipping sonar of the SH-3H Sea King helicopter, which defends the heart of the carrier group. From a hover at about 12 meters it lowers the transducer and sends short pulses of at least 211 dB at 9.23, 10 or 10.77 kHz, receiving on 16 beams with a Doppler filter; it also has a passive mode and an underwater telephone. Against an average attack submarine active range is 3-5 thousand yards, up to 8-12 thousand with good propagation below the layer; passive is weak. It also works at night, but on a 40 °C day the helicopter cannot hover and cannot dip.

**In the game.** The cycle is recognizable: the transducer's splash, one to three minutes of silence, pings every 6-10 seconds, recovery, then another splash 5-10 miles further on. You hear it at about 27 km while it detects you at 3-4: run during the jump, when the sonar is out of the water.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: AQS-13B (SH-3H): ~10 kHz, >= 211 dB, 3.5 or 35 ms (17 §6.4, §8.3 [MILAQS13B]) |
| Array | sfera, 0.5 m | - | medium | acustica.toml: AQS-13B (SH-3H): ~10 kHz, >= 211 dB, 3.5 or 35 ms (17 §6.4, §8.3 [MILAQS13B]) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: AQS-13B (SH-3H): ~10 kHz, >= 211 dB, 3.5 or 35 ms (17 §6.4, §8.3 [MILAQS13B]) |
| Mode | passive | - | medium | acustica.toml: AQS-13B passive: narrow band at 10 kHz, only against nearby cavitation (17 §6.4) |
| Array | sfera, 0.5 m | - | medium | acustica.toml: AQS-13B passive: narrow band at 10 kHz, only against nearby cavitation (17 §6.4) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: AQS-13B passive: narrow band at 10 kHz, only against nearby cavitation (17 §6.4) |

**Mounted on:** SH-3H Sea King.

**Sources:** dossier 17 §2.2 [MILAQS13B] [RUDZIS]; dossier 17 §6.4 and §8.3; asw_aereo.toml (sonar_immersione.aqs13b); acustica.toml (sensori.aqs13b).

### AN/AQS-13F

*Sonars · United States*

![AN/AQS-13F](../figure/unita/sonar.aqs13f_0.png)

The version of the AQS-13 for the SH-60F Ocean Hawk, the SH-3H's successor on the carriers, which appears only in 1990-91. Compared with the AQS-13B it has a 1,575-foot cable, a longer pulse, more power and a faster winch; the helicopter hovers higher, at about 18 meters, and carries neither radar nor MAD. In 1989 carriers still use the SH-3H.

**In the game.** Same cycle as the AQS-13B, but the transducer goes down to about 440 meters: hiding below the layer is no longer enough. It appears only in missions from 1990 on.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: AQS-13F (SH-60F): 215 dB as in the asymmetry table (17 §8.3) |
| Array | sfera, 0.5 m | - | medium | acustica.toml: AQS-13F (SH-60F): 215 dB as in the asymmetry table (17 §8.3) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: AQS-13F (SH-60F): 215 dB as in the asymmetry table (17 §8.3) |
| Mode | passive | - | medium | acustica.toml: AQS-13F passive (17 §6.4) |
| Array | sfera, 0.5 m | - | medium | acustica.toml: AQS-13F passive (17 §6.4) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: AQS-13F passive (17 §6.4) |

**Mounted on:** SH-60F Ocean Hawk.

**Sources:** dossier 17 §2.3 [WPAQS13] [SIKS70B]; asw_aereo.toml (sonar_immersione.aqs13f); acustica.toml (sensori.aqs13f).

### AN/BPS-15

*Radars · United States*

The navigation and surface search radar of the 688s. It works in X band with 35 kW peak but barely 13 W average, very short pulses and a resolution of about 30 meters. It is used for navigation and for a quick surface search: from periscope depth or surfaced it sees ships at 10-12 miles. In the game the same model also serves the Sturgeon and Trafalgar classes.

**In the game.** Switching it on while on patrol is almost always a mistake: its emission travels much farther than the radar can see, and large Soviet ships carry dedicated intercept stations. Near a Soviet anti-submarine group it would almost certainly be intercepted. Use it for a few sweeps, when the surface picture is worth the risk.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 11 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637), Trafalgar (Royal Navy), Ohio (SSBN-726).

**Sources:** dossier 11 §1.5 [NAVYBPS15] [ARMSBPS] [NT688], §3.4 and §6.1; emettitori.toml (radar.bps15).

### AN/BQQ-5

*Sonars · United States*

![AN/BQQ-5](../figure/unita/sonar.bqq5_0.png)

The 688's integrated sonar system: a 4.6-meter bow sphere (BQS-13) with over a thousand hydrophones, a conformal hull array and the towed array. In passive mode it listens at low frequency and, with LOFAR analysis, recognizes a boat's machinery lines; in active mode it transmits medium-frequency pings, but they give away whoever uses them. Above 20-25 knots flow noise deafens it, and there is a blind sector astern.

**In the game.** At the Sonar station you choose the mode: the sphere in passive with the broadband waterfall and LOFAR for the lines, the towed array for long-range listening, active for a range in a single ping. To hear well, go slow: at 5-8 knots self-noise is at its lowest. Contacts in the stern sector can be found only by changing course.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | passive | - | medium | acustica.toml: 688: BQS-13 sphere of the BQQ-5, passive low frequency (FAS) with LOFAR; deaf above 20-25 kn |
| Array | sfera, 4.6 m | - | medium | acustica.toml: 688: BQS-13 sphere of the BQQ-5, passive low frequency (FAS) with LOFAR; deaf above 20-25 kn |
| Maximum listening speed | 25 kn | - | medium | acustica.toml: 688: BQS-13 sphere of the BQQ-5, passive low frequency (FAS) with LOFAR; deaf above 20-25 kn |
| Stern blind sector | 70 ° | - | medium | acustica.toml: 688: BQS-13 sphere of the BQQ-5, passive low frequency (FAS) with LOFAR; deaf above 20-25 kn |
| Mode | active | - | medium | acustica.toml: 688: BQQ-5 active, ~3.5 kHz, SL 220-230 |
| Array | sfera, 4.6 m | - | medium | acustica.toml: 688: BQQ-5 active, ~3.5 kHz, SL 220-230 |
| Maximum listening speed | 25 kn | - | medium | acustica.toml: 688: BQQ-5 active, ~3.5 kHz, SL 220-230 |
| Stern blind sector | 70 ° | - | medium | acustica.toml: 688: BQQ-5 active, ~3.5 kHz, SL 220-230 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637), Trafalgar (Royal Navy), Ohio (SSBN-726).

**Sources:** dossier 01 §2.1 [FAS688] [WP688]; acustica.toml (sensori.bqq5_sfera, bqq5_attivo).

### AN/BQR-15 with the TB-16 array

*Sonars · United States*

![AN/BQR-15 with the TB-16 array](../figure/unita/sonar.tb16_0.png)

The “fat line” towed array of every 688, a subsystem of the BQQ-5: 73 meters of hydrophones, 9 cm across and 1,400 lb, towed on 731 meters of cable; processing belongs to the BQR-15/BQR-23 family, with at least 64 LOFAR channels and a frequency-azimuth display. It is a narrowband instrument: it hears machinery and propeller lines from far away, out to convergence-zone ranges. Below 3 knots it sags, above 15-18 it is deafened by flow noise, while turning it is blind for a few minutes, and every contact has a mirror image. In 1989 the 688I boats begin to add the longer TB-23.

**In the game.** Streaming it takes about a quarter of an hour; on patrol it stays out and is recovered only for fast transits or shallow water. To listen, stay between 3 and 8 knots, sprinting and drifting if needed; turn gently, because above 0.3 degrees per second it goes blind and then takes about 2 minutes to straighten. To resolve the left/right ambiguity turn 20-40 degrees: the true bearing holds, the false one jumps. Ahead, along its own axis, it cannot hear; at 5 knots it rides about 165 meters below the boat, so watch the bottom and never back down with the array out.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | passive | - | medium | acustica.toml: TB-16 towed array, 73 m aperture; unusable above 15-18 kn; blind when turning faster than 0.3 deg/s, then straightens out in 2 min (docs/07 §3.4); endfire toward the boat is blind |
| Array | lineare, 73.0 m | - | medium | acustica.toml: TB-16 towed array, 73 m aperture; unusable above 15-18 kn; blind when turning faster than 0.3 deg/s, then straightens out in 2 min (docs/07 §3.4); endfire toward the boat is blind |
| Maximum listening speed | 17 kn | - | medium | acustica.toml: TB-16 towed array, 73 m aperture; unusable above 15-18 kn; blind when turning faster than 0.3 deg/s, then straightens out in 2 min (docs/07 §3.4); endfire toward the boat is blind |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637), Trafalgar (Royal Navy), Ohio (SSBN-726).

**Sources:** dossier 04 §1.1-1.7, §2.3 and §7 [FAS-TB16] [NC-BQR15] [SBIR-074] [FAS-TB23]; dossier 02 §5.2; dossier 09 §1.1; acustica.toml (sensori.tb16).

### AN/DSQ-28 (Harpoon, TASM)

*Radars · United States*

The Texas Instruments AN/DSQ-28 active radar head, the seeker of the Harpoon (Block 1B and 1C) and the anti-ship Tomahawk. It works in J band, is frequency agile and moves its antenna on two axes. It switches on at a range set before launch or immediately, searching a sector of 45 degrees each side; the anti-ship Tomahawk adds a passive receiver and turns on its seeker only in the final phase. A ship that hears it knows the missile is already close.

**In the game.** When the missile is yours, the head switches on by itself at the chosen range: a late switch-on leaves the enemy less time to react. If you play the other side, a J-band signature that scans a sector and then settles on you is an incoming missile, not a contact.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | J | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 15 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 0.5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 15 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Sources:** dossier 11 §1.6 [DSHARP] [PROC77] and §2; dossier 05 [DS84] [DS109]; emettitori.toml (radar.dsq28).

### AN/SPQ-9

*Radars · United States*

The surface search and fire-control radar of the Spruance and Kidd destroyers: it works in I/J band with a fast rotation and a useful range of 10-20 miles. Exact band, power and period are not published.

**In the game.** On the ESM it has its own signature, one sweep per second, and points to an American destroyer. Precisely because it watches the nearby surface, in a calm sea it sees a periscope at about 4 miles.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 20 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kidd (DDG-993), Spruance (DD-963), Ticonderoga (CG-47).

**Sources:** dossier 11 §1.1 [WPKIDD] [WPSPRU], §2 and §6.1; emettitori.toml (radar.spq9).

### AN/SPS-10/67

*Radars · United States*

The US Navy's G-band surface search radars: the old SPS-10, of 190-280 kW and 43 miles' range, and its replacement the SPS-67, of 280 kW and 56 miles. They are fitted to the Iowa battleships, the Nimitz carriers and the Sacramento replenishment ships. The antenna turns once every 4 seconds; the SPS-67 can also turn once every 2.

**In the game.** In the game the G band belongs to them alone: on the ESM it means a large American ship, almost always the heart of a group. In a calm sea they see a periscope at about 4 miles, and at 1.5 in sea state 4.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | G | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 4 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Iowa (BB-61), Nimitz (CVN-68), Sacramento (AOE-1), Kitty Hawk (CV-63), Knox (FF-1052).

**Sources:** dossier 11 §1.1 [WPSPS10] [WPSPS67] [NAVYSPS67], §2 and §6.1; emettitori.toml (radar.sps10_67).

### AN/SPS-40

*Radars · United States*

The two-dimensional air search radar of the Spruance destroyers and the Sacramento replenishment ships: in B band, between 0.40 and 0.45 GHz, with 200-300 kW and about 250 miles' range against aircraft. The antenna turns at 7.5 or 15 rpm. In the late 1980s the SPS-49 replaces it on some Spruances.

**In the game.** With its wavelength it does not see a periscope, and a snorkel only at a couple of miles: for you it is mostly a signal. On the ESM the B-band signature is unmistakable and means the group has given up radar silence.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | B | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 0.4 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Spruance (DD-963), Sacramento (AOE-1), Knox (FF-1052).

**Sources:** dossier 11 §1.1 [WPSPS40] [WPSPRU], §2, §3.2 and §6.1; emettitori.toml (radar.sps40).

### AN/SPS-43A

*Radars · United States*

The AN/SPS-43A is an air search radar in B band, the long-range search band of the SPS-40. In the game it is carried by the carrier Kitty Hawk as she was in March 1984, together with the three-dimensional SPS-48C and the SPS-10 surface radar. The antenna turns once every 6 seconds, about 30 meters above the sea. Like the other long-wave radars it is built for distant aircraft, not for small objects on the water.

**In the game.** It does not see a periscope, and a snorkel only at a couple of miles: for you it is mostly a telltale. On the ESM the B-band signature is unique, but the receiver can mistake it for the SPS-40; you hear it out to about 19 miles, and it means the carrier group has given up radar silence. The Alfa's Bukhta hears nothing below 2 GHz: for a Soviet boat this radar does not exist.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | B | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 0.4 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kitty Hawk (CV-63).

**Sources:** dossier 11 §0.1, §3.2, §6.1 and §6.3; dossier 35 §1; extracted/navi/kitty_hawk/RAPPORTO.md (LIB-S17, March 1984); libretto.toml [kitty_hawk]; tools/pipeline/emettitori.py (Kitty Hawk fit in 1984); emettitori.toml (radar.sps43, suite.kitty_hawk, esm.bukhta).

### AN/SPS-48

*Radars · United States*

The US Navy's three-dimensional air search radar: in E/F band, with electronic scanning in elevation and more than 250 miles' range. In 1989 it is fitted to the Kidd destroyers, in the SPS-48C version that becomes the SPS-48E between 1988 and 1990 with the New Threat Upgrade, and to the Nimitz carriers.

**In the game.** On the ESM it can be mistaken for the Soviet Head Net, which shares the band. For the periscope it is not very dangerous, about 1.5 miles in a calm sea; when on, it says the group has already been detected or fears an air attack.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | E | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 2.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kidd (DDG-993), Nimitz (CVN-68), Kitty Hawk (CV-63).

**Sources:** dossier 11 §1.1 [WPSPS48] [WPKIDD], §2, §3.2 and §6.1; emettitori.toml (radar.sps48).

### AN/SPS-49

*Radars · United States*

The US Navy's long-range two-dimensional air search radar: in C band, between 0.85 and 0.94 GHz, 360 kW peak and up to 256 miles' range. The antenna turns once every 5 or 10 seconds. It is fitted to the Perry frigates, the Iowa battleships and the Nimitz carriers.

**In the game.** Its ESM signature is clear and easy to identify. Against a periscope it sees little, about a mile in a calm sea and nothing in sea state 4; a snorkel it sees at 4 miles. When on, it marks a group that is no longer hiding.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | C | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 0.8 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Oliver Hazard Perry (FFG-7), Iowa (BB-61), Nimitz (CVN-68), Ticonderoga (CG-47).

**Sources:** dossier 11 §1.1 [WPSPS49], §2, §3.2 and §6.1; emettitori.toml (radar.sps49).

### AN/SPS-55

*Radars · United States*

The surface search radar of the Perry frigates and the Spruance and Kidd destroyers: in I/J band, between 9.05 and 10 GHz, with at least 130 kW and a 1.5-degree beam. The antenna turns once every 3.75 seconds. Even when the group is silent, a ship under attack switches it on to look for the periscope of whoever fired a torpedo at it.

**In the game.** It is the American shipborne radar most dangerous to the periscope: about 5 miles in a calm sea, 2 in sea state 4. On the ESM it is easily mistaken for civilian and Soviet navigation radars. After you fire, expect it to come on.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3.8 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Oliver Hazard Perry (FFG-7), Kidd (DDG-993), Spruance (DD-963), Ticonderoga (CG-47).

**Sources:** dossier 11 §1.1 [FASSPS55], §2, §3.2 and §6.1; emettitori.toml (radar.sps55).

### AN/SPY-1A

*Radars · United States*

The AN/SPY-1A is the radar of the Aegis system on the Ticonderoga-class cruisers: fifteen were in service at the end of 1989, but only the first twelve (CG-47 to CG-58) had it, because from CG-59 Princeton on the ships have the SPY-1B. It has no rotating antenna: four fixed octagonal panels, two on the forward deckhouse and two on the after one above the hangar. On board it works with the SPS-49 air search radar, the SPS-55 surface radar and the SPQ-9. In the game it is in E band, around 2.5 GHz, with the panels at 20 meters; the 1989 game did not have the SPY-1, which arrives with the Enhanced.

**In the game.** On the ESM the game renders it as one pass per second: a unique signature, although by mistake it can be taken for the SPS-48 or the Head Net-C in the same band. NATO ships start with only their navigation radar, so if you hear it the group knows it has been detected or is on alert. You hear it out to about 16 miles. If you play the Alfa it is also a threat: it sees a periscope at about 2 miles in a calm sea and half a mile in sea state 4, a snorkel at 6, and with one pass per second even a 10-second exposure gives it ten chances.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | E | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 2.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Ticonderoga (CG-47).

**Sources:** dossier 32 §2; dossier 11 §1.1 (note), §3.2, §5.3, §6.2 and §6.3; extracted/navi/ticonderoga/RAPPORTO.md; libretto.toml [ticonderoga]; tools/pipeline/emettitori.py (fits of work lots 1 and 2); emettitori.toml (radar.spy1a, suite.ticonderoga); Wikipedia EN “Ticonderoga-class cruiser”; FAS “AN/SPY-1” (accessed December 14, 2026).

### AN/SQS-53

*Sonars · United States*

![AN/SQS-53](../figure/unita/sonar.sqs53_0.png)

The big bow sonar of the American destroyers and cruisers of 1989, such as the Kidd class: it descends from the SQS-26CX and works at about 3-3.5 kHz with a nominal 235 dB source level. In active mode it uses the direct path, bottom bounce and the first convergence zone, around 55 km in deep water; in passive mode it gives true bearings. On the direct path it typically covers 10-20 km. It is the sensor of the carrier group's inner defense, together with the SH-3H helicopters.

**In the game.** You hear its low, powerful ping long before it hears you. Stay outside direct-path range and out of the convergence-zone ring; in shallow water bottom reverberation halves its range. If it finds you, the next step is a helicopter flying down the bearing.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | passive | - | medium | acustica.toml: ship: bow sonar in passive (SQS-53/26); coarse LOFAR (1 Hz, 30 s: ESTIMATE, like first-generation sonobuoys) |
| Array | sfera, 5.0 m | - | medium | acustica.toml: ship: bow sonar in passive (SQS-53/26); coarse LOFAR (1 Hz, 30 s: ESTIMATE, like first-generation sonobuoys) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: ship: bow sonar in passive (SQS-53/26); coarse LOFAR (1 Hz, 30 s: ESTIMATE, like first-generation sonobuoys) |
| Stern blind sector | 60 ° | - | medium | acustica.toml: ship: bow sonar in passive (SQS-53/26); coarse LOFAR (1 Hz, 30 s: ESTIMATE, like first-generation sonobuoys) |
| Mode | active | - | medium | acustica.toml: SQS-53 active, ~3 kHz, nominal SL 235 (02 §1.5) |
| Array | sfera, 5.0 m | - | medium | acustica.toml: SQS-53 active, ~3 kHz, nominal SL 235 (02 §1.5) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: SQS-53 active, ~3 kHz, nominal SL 235 (02 §1.5) |
| Stern blind sector | 60 ° | - | medium | acustica.toml: SQS-53 active, ~3 kHz, nominal SL 235 (02 §1.5) |

**Mounted on:** Ticonderoga (CG-47), Knox (FF-1052), Oliver Hazard Perry (FFG-7), Kidd (DDG-993), Spruance (DD-963).

**Sources:** dossier 01 §4.1 [FASSQS53]; dossier 02 §1.5 [SQS53] and §7.5; dossier 09 §5.1; dossier 17 §8.4; acustica.toml (sensori.sqs53, sqs53_attivo).

### AN/SQS-56

*Sonars · United States*

![AN/SQS-56](../figure/unita/sonar.sqs56_0.png)

The medium-frequency hull sonar of the Oliver Hazard Perry frigates, around 7-8 kHz (the exact frequencies are uncertain) with an estimated 220-225 dB source level. It is a small sonar, with a direct-path range of 5-10 km. On the Perrys of 1989 it matters less than the SQR-19 towed array and the two SH-60B helicopters, to which the ship hands its contacts.

**In the game.** The hull sonar is the lesser threat on a Perry: if you hear its ping the frigate is close. The real danger is its towed array, so stay slow, and its helicopter coming to lay buoys along your bearing.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: FFG-7: SQS-56, 6.8-8.2 kHz (10 kHz band), SL 220-225 |
| Array | sfera, 2.5 m | - | medium | acustica.toml: FFG-7: SQS-56, 6.8-8.2 kHz (10 kHz band), SL 220-225 |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: FFG-7: SQS-56, 6.8-8.2 kHz (10 kHz band), SL 220-225 |
| Stern blind sector | 60 ° | - | medium | acustica.toml: FFG-7: SQS-56, 6.8-8.2 kHz (10 kHz band), SL 220-225 |

**Mounted on:** Oliver Hazard Perry (FFG-7).

**Sources:** dossier 01 §4.1 and §5.9 (LAMPS III); dossier 02 §1.5; dossier 17 §2.1; acustica.toml (sensori.sqs56_attivo).

### AN/SSQ-36 (bathythermograph)

*Sonobuoys · United States*

![AN/SSQ-36 (bathythermograph)](../figure/unita/boa.ssq36_0.png)

The bathythermograph buoy: as it sinks it measures water temperature down to 300-800 meters and radios the profile to the aircraft. From that profile the crew derives the sound speed at each depth, and so where the layer lies and how deep to set the listening buoys. It is dropped at the start of a hunt; a P-3C carries 2-3, an SH-60B 1-2. Not everyone used it: a Viking operator recalls skipping it because it made noise.

**In the game.** A lone splash at the start of a hunt may be a bathythermograph: the aircraft is studying the layer to decide where to listen for you. It has not found you yet, but it is searching here.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | bathythermograph | - | medium | §4.1 [FASSSQ36] |
| Hydrophone depths | 305 / 800 m | - | medium | §4.1 [FASSSQ36] |
| Life | 0 h | - | ESTIMATE | §4.1 [FASSSQ36] |
| Maximum sea state | no limit | - | medium | §4.1 [FASSSQ36] |

**Carried by:** SH-60B Seahawk (LAMPS III), SH-2F Seasprite (LAMPS I), P-3C Orion, S-3A Viking, S-3B Viking.

**Sources:** dossier 17 §4.1 [FASSSQ36]; dossier 17 §2.1, §2.4, §2.5 [TWZS3] and §6.2; dossier 02 §7.6; asw_aereo.toml (boe.ssq36).

### AN/SSQ-41B (LOFAR)

*Sonobuoys · United States*

![AN/SSQ-41B (LOFAR)](../figure/unita/boa.ssq41b_0.png)

The omnidirectional passive (LOFAR) sonobuoy of American anti-submarine aircraft. After splashdown it lowers its hydrophone to about 18 or 300 meters and radios the sound between 10 Hz and 10-20 kHz to the aircraft on one of 31 channels, for 1, 3 or 8 hours. It gives no bearing: it only says that a target is inside its listening circle. In 1989 a P-3C working a SOSUS contact carries 8-12 of them, an SH-60B 2-4; they are used for barriers and for low-frequency machinery lines.

**In the game.** On its own it only places you in a circle a few kilometers wide: the danger comes next, when the aircraft lays DIFAR buoys around it. A string of splashes at regular intervals is an aircraft laying a barrier: slow down and change course.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | medium | §4.1 [FASSSQ41] [HOLLER] |
| Hydrophone depths | 18 / 305 m | - | medium | §4.1 [FASSSQ41] [HOLLER] |
| Life | 1 / 3 / 8 h | - | medium | §4.1 [FASSSQ41] [HOLLER] |
| Indicative range (R50) | 5.6 km | - | ESTIMATE | §4.1 [FASSSQ41] [HOLLER] |
| Maximum sea state | no limit | - | medium | §4.1 [FASSSQ41] [HOLLER] |

**Carried by:** SH-60B Seahawk (LAMPS III), SH-2F Seasprite (LAMPS I), SH-3H Sea King, P-3C Orion, S-3A Viking, S-3B Viking.

**Sources:** dossier 17 §4.1 [FASSSQ41] [HOLLER]; dossier 17 §2.1, §2.4 and §8.3; dossier 02 §7.6; asw_aereo.toml (boe.ssq41b).

### AN/SSQ-47B (active ranging)

*Sonobuoys · United States*

![AN/SSQ-47B (active ranging)](../figure/unita/boa.ssq47b_0.png)

An active buoy that measures range only: it sends a continuous-wave ping every 10 seconds, on a frequency between 13 and 19 kHz, with its transducer at about 18 or 245 meters. It works for about half an hour and gives no bearing, which the aircraft must work out by combining several buoys. In 1989 it is still in the US Navy's inventory, alongside the more modern DICASS.

**In the game.** Its regular, high-pitched ping every 10 seconds is unmistakable: the buoy knows your range but not your bearing. Get out of its circle before the aircraft drops another one.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | active, range only | - | high | §4.1 [HOLLER] |
| Hydrophone depths | 18 / 244 m | - | high | §4.1 [HOLLER] |
| Life | 0 h | - | high | §4.1 [HOLLER] |
| Indicative range (R50) | 1.5 km | - | ESTIMATE | §4.1 [HOLLER] |
| Maximum sea state | no limit | - | high | §4.1 [HOLLER] |

**Carried by:** SH-2F Seasprite (LAMPS I).

**Sources:** dossier 17 §4.1 [HOLLER]; dossier 17 §8.3; asw_aereo.toml (boe.ssq47b).

### AN/SSQ-53B (DIFAR)

*Sonobuoys · United States*

![AN/SSQ-53B (DIFAR)](../figure/unita/boa.ssq53b_0.png)

The passive directional (DIFAR) sonobuoy most used by American anti-submarine aircraft, in production since 1969. After splashdown it lowers a hydrophone to a selected depth and radios to the aircraft both the sound and its direction of arrival, with a bearing error measured at sea of 5-9 degrees. It is laid in patterns, dozens at a time: a P-3C hunting a SOSUS contact carries 40-50.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive directional | - | high | §4.1 [HOLLER] [AAD-DIFAR] |
| Hydrophone depths | 27 / 305 m | - | ESTIMATE | §4.1 [HOLLER] [AAD-DIFAR] |
| Life | 1 / 3 / 8 h | - | high | §4.1 [HOLLER] [AAD-DIFAR] |
| Bearing error (σ) | 7 ° | - | high | §4.1 [HOLLER] [AAD-DIFAR] |
| Indicative range (R50) | 7.4 km | - | ESTIMATE | §4.1 [HOLLER] [AAD-DIFAR] |
| Maximum sea state | 6 | - | ESTIMATE | §4.1 [HOLLER] [AAD-DIFAR] |

**Carried by:** SH-60B Seahawk (LAMPS III), SH-3H Sea King, SH-60F Ocean Hawk, P-3C Orion, S-3A Viking, S-3B Viking.

**Sources:** dossier 17 §4.1 [HOLLER] [AAD-DIFAR]; dossier 17 §2.4 and §6.2.

### AN/SSQ-57A (calibrated)

*Sonobuoys · United States*

![AN/SSQ-57A (calibrated)](../figure/unita/boa.ssq57a_0.png)

A calibrated passive buoy that does not look for submarines but measures the ambient noise level, with its hydrophone at about 27 or 120 meters. The P-3C crew drops it on arrival in the area, together with the bathythermograph, to learn how noisy the sea is and to tune the search. A P-3C load for a SOSUS contact includes 2-4 of them.

**In the game.** It does not hear you, but it means an aircraft is getting ready to hunt right here: listening buoys will follow soon. Now is the time to leave the area, unhurried and quiet.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | calibrated | - | high | §4.1 [HOLLER] |
| Hydrophone depths | 27 / 122 m | - | high | §4.1 [HOLLER] |
| Life | 1 / 3 h | - | ESTIMATE | §4.1 [HOLLER] |
| Maximum sea state | no limit | - | high | §4.1 [HOLLER] |

**Carried by:** P-3C Orion, S-3A Viking, S-3B Viking.

**Sources:** dossier 17 §4.1 [HOLLER]; dossier 17 §2.4 and §6.2; asw_aereo.toml (boe.ssq57a).

### AN/SSQ-62B (DICASS)

*Sonobuoys · United States*

![AN/SSQ-62B (DICASS)](../figure/unita/boa.ssq62b_0.png)

The DICASS is the command-activated directional active buoy of American aircraft and helicopters: it transmits only when the aircraft orders it, on one of four frequencies between 6.5 and 9.5 kHz, with CW or FM pulses. It measures range, bearing and Doppler, enough to give attack data even with a single buoy. It starts at about 27 meters and can be sent down to 120 or 457 meters, but never back up; in all it has 100 seconds of transmission. A P-3C carries 8-10, an SH-60B 4-6, and they are laid in a diamond around the last fix for final localization.

**In the game.** A DICASS ping means the attack is close: the MAD pass and the Mk 46 torpedo come next. You hear it at about 20 km while the buoy detects you at 2: take the bearing, open the range, change depth and have decoys ready.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | active directional | - | high | §4.1 [FASSSQ62] [U62G] |
| Hydrophone depths | 27 / 122 / 457 m | - | high | §4.1 [FASSSQ62] [U62G] |
| Life | 0 h | - | ESTIMATE | §4.1 [FASSSQ62] [U62G] |
| Bearing error (σ) | 5 ° | - | ESTIMATE | §4.1 [FASSSQ62] [U62G] |
| Indicative range (R50) | 1.8 km | - | ESTIMATE | §4.1 [FASSSQ62] [U62G] |
| Maximum sea state | no limit | - | high | §4.1 [FASSSQ62] [U62G] |

**Carried by:** SH-60B Seahawk (LAMPS III), SH-3H Sea King, SH-60F Ocean Hawk, P-3C Orion, S-3A Viking, S-3B Viking.

**Sources:** dossier 17 §4.1 [FASSSQ62] [U62G]; dossier 17 §6.1, §6.2 and §8.3; dossier 02 §1.5; asw_aereo.toml (boe.ssq62b).

### AN/SSQ-77A (VLAD)

*Sonobuoys · United States*

![AN/SSQ-77A (VLAD)](../figure/unita/boa.ssq77a_0.png)

The VLAD is a DIFAR buoy with its hydrophones arranged in a vertical array, in service since 1981. The array gains 10-15 dB against shipping noise, which arrives almost horizontally, so it hears better in deep, busy waters. It listens at about 150 or 300 meters for 1, 4 or 8 hours and, like every DIFAR, also gives the bearing of the sound. A P-3C working a SOSUS contact carries 4-6.

**In the game.** Merchant noise will not hide you: the VLAD filters it out. Two directional buoys with crossing bearings fix your position, so after the splashes change course and depth and drop below 8 knots.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive directional | - | high | §4.1 [HOLLER] [FASSSQ77] |
| Hydrophone depths | 152 / 305 m | - | high | §4.1 [HOLLER] [FASSSQ77] |
| Life | 1 / 4 / 8 h | - | high | §4.1 [HOLLER] [FASSSQ77] |
| Bearing error (σ) | 7 ° | - | ESTIMATE | §4.1 [HOLLER] [FASSSQ77] |
| Indicative range (R50) | 9.3 km | - | ESTIMATE | §4.1 [HOLLER] [FASSSQ77] |
| Maximum sea state | no limit | - | high | §4.1 [HOLLER] [FASSSQ77] |

**Carried by:** P-3C Orion, S-3B Viking.

**Sources:** dossier 17 §4.1 [HOLLER] [FASSSQ77]; dossier 17 §2.4; asw_aereo.toml (boe.ssq77a).

### AN/WLR-8(V)2

*ESM · United States*

The AN/WLR-8(V)2 is the 688's tactical ESM receiver, with units kept in a pool and moved from boat to boat. It covers from 50 MHz to J band, that is up to about 18-20 GHz, with seven superheterodyne receivers scanning the bands in sequence or together; a modification with instantaneous frequency measurement brings intercept probability close to 100% in SHF. The antennas are on the Type 18 search periscope and on a dedicated mast. Because the radar signal reaches it one way only, it hears an aircraft radar out to the horizon, 5-20 times farther than that radar can see a periscope.

**In the game.** It works only with an antenna out of the water, the Type 18 or the ESM mast. Each sweep of the beam gives band and bearing; after two or three sweeps it proposes the radar's identity, and a rising amplitude says it is closing. If the risk turns to “caution” keep exposures under 10 seconds; at probable counter-detection lower everything and go deep; an aircraft radar appearing at 40-90 miles leaves you only a few minutes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band covered | 0.05-20 GHz | - | medium | emettitori.toml (dossier 11 §2) |
| Intercept probability | 95 % | - | ESTIMATE | emettitori.toml (dossier 11 §2) |
| Bearing error (I/J band) | 5 ° | - | ESTIMATE | emettitori.toml (dossier 11 §2) |

**Sources:** dossier 11 §4.1 [FASWLR8] [FAS688], §4.3, §4.4 and §6.3; dossier 01 §2.1 [FAS688]; dossier 02 §7.7; emettitori.toml (esm.wlr8).

### AN/WLR-9 (acoustic intercept receiver)

*Sonars · United States*

![AN/WLR-9 (acoustic intercept receiver)](../figure/unita/sonar.wlr9_0.png)

The AN/WLR-9 is the 688's acoustic intercept receiver: it does not search for targets, but warns when someone uses an active sonar or when an acoustic homing torpedo's seeker starts searching. It also picks up transients such as tube doors opening and launches. It works because the ping reaches the target with one-way loss only: the boat usually hears it from 1.5-3 times the range at which the sonar can detect it, against helicopters even 7-12 times. In the 1989 sonar room it was a warning lamp with an alarm.

**In the game.** It works on its own: on the alarm, read bearing and frequency, which tell you who is looking for you. Around 3 kHz is a large ship, 6.5-9.5 kHz a DICASS, around 10 kHz a helicopter's dipping sonar, 13-19 kHz every 10 seconds an SSQ-47B, 20-30 kHz a torpedo seeker: in that case decoys and evasion at once.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | passive | - | medium | acustica.toml: WLR-9: active ping intercept (counter-detection, 02 §5.3); wide-aperture hydrophones, no array gain (06 §2: ESTIMATE) |
| Array | scafo, 0.3 m | - | medium | acustica.toml: WLR-9: active ping intercept (counter-detection, 02 §5.3); wide-aperture hydrophones, no array gain (06 §2: ESTIMATE) |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: WLR-9: active ping intercept (counter-detection, 02 §5.3); wide-aperture hydrophones, no array gain (06 §2: ESTIMATE) |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637), Trafalgar (Royal Navy), Ohio (SSBN-726), Type 206 (U 13-30), Nacken (A14).

**Sources:** dossier 01 §2.1 [FAS688], §3.3 and §7.1; dossier 02 §1.5 and §5.3; dossier 05 §5.1 [WP688]; dossier 17 §8.3; dossier 19 §2.3 [APL]; acustica.toml (sensori.wlr9).

### Bukhta

*ESM · Soviet Union*

“Bukhta” is the name of the ESM set of the Soviet Alfa and Akula submarines; sources do not even agree on its type, some giving it as a radar and others as ESM. Band and sensitivity are unknown: the game estimates 2-18 GHz, a warning in I/J band and a coarse bearing, with intercept probability and error worse than the WLR-8's. In the game every Soviet submarine carries it.

**In the game.** A Soviet boat at periscope depth hears your BPS-15 radar well beyond the range at which the radar sees it: switch it on rarely and only when needed. If you play the Alfa it is your own ESM, used like the WLR-8 but less accurate.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band covered | 2.00-18 GHz | - | medium | emettitori.toml (dossier 11 §2) |
| Intercept probability | 70 % | - | ESTIMATE | emettitori.toml (dossier 11 §2) |
| Bearing error (I/J band) | 7.5 ° | - | ESTIMATE | emettitori.toml (dossier 11 §2) |

**Sources:** dossier 11 §1.5 and §4.2 [DSRM705] [WPAKULA]; dossier 11 §4.3 and §6.3; emettitori.toml (esm.bukhta, esm_di).

### CH84 (attack)

*Periscopes · United Kingdom*

![CH84 (attack)](../figure/unita/periscopio.ch84_0.png)

![CH84 (attack)](../figure/unita/periscopio.ch84_1.png)

The attack periscope of the British Trafalgar class, by Barr & Stroud: together with the CK34 it was presented as one of the first electronic periscopes, in 1983. Compared with its CH83 predecessor it has an image intensifier, TV and thermal camera as standard, a wider tube and optics that damp vibration. Magnifications and fields are not known; the game uses 1.5× and 6× like the other periscopes of the period.

**In the game.** In 1989 it is the only periscope with a thermal camera: at night a Trafalgar sees better than any other boat in the game. If you play the Alfa against a British boat, darkness does not protect you.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (32°), 6.0× (8°) | - | ESTIMATE | §3 [RNS] |
| Elevation | -10° to +60.0° | - | ESTIMATE | §3 [RNS] |
| Rangefinder | split-image stadimeter | - | medium | §3 [RNS] |
| Viewing modes | day, image intensifier, TV, thermal | - | medium | §3 [RNS] |
| ESM in the head | no | - | medium | §3 [RNS] |
| Radar cross-section (1 m exposed) | 0.3 m² | - | ESTIMATE | §3 [RNS] |
| Raise time | 6 s | - | ESTIMATE | §3 [RNS] |
| Damage speed | 15 kn | - | ESTIMATE | §3 [RNS] |

**Mounted on:** Trafalgar (Royal Navy).

**Sources:** dossier 20 §1, §3 [RNS] and §8.3; periscopi.toml (periscopi.ch84).

### CK34 (search)

*Periscopes · United Kingdom*

![CK34 (search)](../figure/unita/periscopio.ck34_0.png)

![CK34 (search)](../figure/unita/periscopio.ck34_1.png)

The search periscope of the Trafalgars, by Barr & Stroud: binocular, with the “Morthoe” ESM in the head, a camera, low-light TV and a heated window. Remote control would come only with the CH85 and CK35 pair of the Upholders. Magnifications and dimensions are not known; a more recent account describes a huge head full of sensors, perhaps a later fit.

**In the game.** Like the Type 18, it listens for radars while raised and pays for it with a large head: more radar echo and more feather than the attack periscope. A Trafalgar at periscope depth, around 18 meters, will hear you if you switch on your radar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (32°), 6.0× (8°) | - | ESTIMATE | §3 [RNS] (Jane's) |
| Elevation | -10° to +60.0° | - | ESTIMATE | §3 [RNS] (Jane's) |
| Rangefinder | split-image stadimeter | - | low | §3 [RNS] (Jane's) |
| Viewing modes | day, low light, TV | - | low | §3 [RNS] (Jane's) |
| ESM in the head | yes | - | low | §3 [RNS] (Jane's) |
| Radar cross-section (1 m exposed) | 1.5 m² | - | ESTIMATE | §3 [RNS] (Jane's) |
| Raise time | 8 s | - | ESTIMATE | §3 [RNS] (Jane's) |
| Damage speed | 15 kn | - | ESTIMATE | §3 [RNS] (Jane's) |

**Mounted on:** Trafalgar (Royal Navy).

**Sources:** dossier 20 §3 [RNS] [SD] and §5; periscopi.toml (periscopi.ck34).

### Calypso II (DRUA 33)

*Radars · Germany*

The Calypso II (DRUA 33) is the navigation radar of the Bundesmarine's Type 206A submarines, and in the game the whole Type 206 class carries it, the small Baltic boats: in 1989 there are eighteen, and three have already completed conversion to the 206A version. It works in I band, with one sweep every 3 seconds and the antenna about 7 meters above the water. In the game it sees ships out to about 10 miles.

**In the game.** Like the other AI submarine radars it stays off unless the mission switches it on. On the ESM it is an I-band navigation signature like many others, heard only out to about 10 miles; if the bearing leads to no ship, there is probably a boat at periscope depth. It does not see the periscope head, but it does see a surfaced boat.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 10 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Type 206 (U 13-30).

**Sources:** dossier 32 §5; dossier 11 §3.4 and §6.3; tools/pipeline/emettitori.py (Type 206A fit); emettitori.toml (radar.calypso, suite.type206); libretto.toml [type206].

### DR-2000U

*ESM · Germany*

The DR-2000U is the Thomson-CSF ESM receiver of the Bundesmarine's Type 206A submarines, fitted together with the SARIE. Its performance is not public: the game estimates it halfway between the American WLR-8 and the Soviet Bukhta. It covers 2 to 18 GHz, with an intercept probability of 0.8 per pass and a bearing error of about 6 degrees in I/J band and 10 in E-H; the antenna is 1.5 meters above the water. In the game every Type 206 uses it.

**In the game.** It is the ESM of an AI boat: it works only when the 206 has its periscope head or mast up, and on hostile radars it gives a bearing-only contact. If you play the Alfa and the 206 is on the other side, it hears your Snoop farther away than your radar can see it: use it sparingly. Like the Bukhta it is deaf below 2 GHz, so it does not hear the B, C and D-band air search radars.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band covered | 2.00-18 GHz | - | medium | emettitori.toml (dossier 11 §2) |
| Intercept probability | 80 % | - | ESTIMATE | emettitori.toml (dossier 11 §2) |
| Bearing error (I/J band) | 6 ° | - | ESTIMATE | emettitori.toml (dossier 11 §2) |

**Sources:** dossier 32 §5; dossier 11 §4.2, §4.3 and §6.3; tools/pipeline/emettitori.py (Type 206A: DR-2000U with SARIE, Seaforces and Los Barcos de Eugenio; performance ESTIMATE); emettitori.toml (esm.dr2000, esm_di); engine/missioni/src/missione.cpp (AI ESM).

### DRBV 22

*Radars · Norway*

The DRBV 22 is the air search radar of the Norwegian Oslo frigates, five ships of 1966-67 built to a design derived from the American Dealey class. It sits on the forward superstructure, alongside a Decca navigation radar and the Mk 91 fire-control director. In the game it works in D band, around 1.5 GHz, with one sweep every 4 seconds and the antenna at 30 meters.

**In the game.** On the ESM it is a unique D-band signature, one pass every 4 seconds, rarely mistaken for the Top Plate or the Type 967/968. The WLR-8 hears it out to about 19 miles; the Alfa's Bukhta does not, because it lies below 2 GHz. Against the periscope it sees one mile in a calm sea and nothing in sea state 4, a snorkel at 4 miles: to see you the Oslo needs its navigation radar, and to hit you its sonar and the Terne III.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | D | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 1.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 4 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Oslo (F300).

**Sources:** dossier 35 §1; dossier 11 §6.1 and §6.3; extracted/navi/oslo/RAPPORTO.md; libretto.toml [oslo]; tools/pipeline/emettitori.py (Oslo fit); emettitori.toml (radar.drbv22, suite.oslo, esm.bukhta).

### Don-2 / Don Kay / Palm Frond

*Radars · Soviet Union*

The navigation radars of Soviet ships: the Don-2 and Don Kay (“Volga”) on Kara, Krivak II and Koni, the Palm Frond (MR-212 “Vaygach”) on Kirov and Slava. They work in I band, around 9.4 GHz, and turn once every 2.5-3 seconds. Soviet ships keep them on almost all the time, and anti-submarine groups add their air search radars.

**In the game.** On the ESM they are easily mistaken for civilian radars: it takes a few sweeps to tell a merchant from a warship. Against the periscope they are among the most dangerous shipborne radars, about 4 miles in a calm sea and 1.5 in sea state 4: keep exposures short.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kara (Project 1134B), Kirov (Project 1144), Slava (Project 1164), Krivak II (Project 1135M), Koni (Project 1159), Soviet large freezer trawler (BMRT), Udaloy (Project 1155), Grisha III (Project 1124M), Ugra (Project 1886).

**Sources:** dossier 11 §1.2 [RW1134B] [QSL] [WPNATO], §2, §3.4 and §6.1; emettitori.toml (radar.nav_sov).

### Head Net-C / Strut Curve

*Radars · Soviet Union*

The MR-310A “Angara-A” radar, NATO name Head Net-C: air and surface search for the Kara cruisers and Krivak II frigates, with a range of about 200 km. Sources disagree on the band, E/F for some, L for others. In the game the same entry covers the Strut Curve (MR-302 “Rubka”) of the Koni frigates. Against a periscope it sees little: it is built for aircraft.

**In the game.** On the ESM it reveals a Soviet escort or anti-submarine group, which keeps it on almost all the time. It can be confused with the American SPS-48, which shares the band. Against the periscope it is not very dangerous, about 1.5 miles in a calm sea, but the ship carrying it also has navigation radars better suited to seeing you.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | E | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 2.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kara (Project 1134B), Krivak II (Project 1135M), Koni (Project 1159), Udaloy (Project 1155), Grisha III (Project 1124M), Ugra (Project 1886).

**Sources:** dossier 11 §1.2 [RW1134B] [RW1135] [MPHEAD] [RTHEAD], §2, §3.4 and §6.1; emettitori.toml (radar.head_net_c).

### Initsiativa-2B

*Radars · Soviet Union*

The centimetric X-band radar of the Be-12 “Mail” amphibian, the anti-submarine aircraft for the zone close to the Soviet coast. The Be-12 uses it to survey the surface before laying buoys, which it drops from 500 meters after a radar check from 2,000, to read the buoys' transponders and to aim. It always flies in pairs and in the Barents it operates from Safonovo.

**In the game.** On the ESM it shows up intermittently but often, and it resembles the other X-band airborne radars. It is the least capable anti-submarine radar in the game: in a calm sea it sees a periscope at about 3.5 miles. If you hear it, expect buoys in the water and a low MAD pass.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 4 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 3.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 50 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Be-12 Mail.

**Sources:** dossier 17 §3.3 [ART-Be12], §5 and §8.2; emettitori.toml (radar.initsiativa2b).

### Initsiativa-2K “Short Horn”

*Radars · Soviet Union*

The radar of the Ka-25PL “Hormone-A”, part of the “Baikal” system: centimetric X band, 55 kW peak. Soviet data credit it with ships and large aircraft out to 220 km and a periscope at 10-20 km. The NATO name is uncertain: some sources call it Puff Ball, while the CIA in 1972 called it Short Horn. In search-and-attack pairs the attack helicopter uses the radar to reach the point marked by its partner.

**In the game.** It stays on throughout the search legs and goes off when the helicopter hovers with its dipping sonar: if the signal disappears, it may be listening right above you. On the ESM it is easily confused with a navigation radar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 4 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 60 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Ka-25PL Hormone-A.

**Sources:** dossier 11 §1.4 [RWKA25] [MPPUFF], §3.4 and §5.1; dossier 17 §1 [CIA72] and §3.1; emettitori.toml (radar.initsiativa2k).

### Initsiativa-2KM

*Radars · Soviet Union*

The radar of the Ka-27PL “Helix-A”, the anti-submarine helicopter that entered service in 1981 with the “Osminog” system. From an altitude of 100-500 meters it sees a 250 m² target beyond 25 km and a 2 m² target beyond 5 km. It is embarked in groups on the aircraft-carrying cruisers Kiev and Minsk, and singly or in small numbers on Udaloy, Kirov and Slava; the Sovremenny embarks a Ka-27, but which version is not certain.

**In the game.** Like the Ka-25's it stays on in flight and falls silent when the helicopter stops to lower its sonar. The Ka-27 rarely uses active sonar: if the radar goes off and then you hear a ping, it probably already has a contact.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 4 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 60 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Ka-27PL Helix-A.

**Sources:** dossier 17 §3.2 [RW-Ka27] [ART-Ka27] and §8.2; emettitori.toml (radar.initsiativa2km); Wikipedia EN “Sovremenny-class destroyer”; ru.wikipedia, Project 956 (one Ka-27, version not given).

### Korshun

*Radars · Soviet Union*

The radar of the “Korshun-K” search-and-attack system of the Tu-142M “Bear-F”, the Northern Fleet's long-range anti-submarine aircraft, flying from Kipelovo toward the North Atlantic and the Norwegian Sea. It sits in a radome under the fuselage and changes frequency from one pulse to the next, which makes it hard to identify. The Tu-142M also carries an ELINT receiver: it can in turn hear a submarine's radar.

**In the game.** On the ESM identification is slow and often stays generic, “X-band ASW airborne radar”. It is kept on for long periods, minutes at a time; when it goes off, the aircraft is working with buoys and MAD. Do not switch on the BPS-15 with a Bear in the area.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 100 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Tu-142MK Bear-F.

**Sources:** dossier 11 §1.4 [RWTU142] [MPWETEYE] and §3.4; dossier 17 §3.5 [ART-Tu142] [RW-Tu142] and §8.2; emettitori.toml (radar.korshun).

### MG-332 “Titan-2”

*Sonars · Soviet Union*

![MG-332 “Titan-2”](../figure/unita/sonar.titan2_0.png)

The low- and medium-frequency hull sonar of the Soviet Kara and Krivak anti-submarine ships, and of the Slava in its Titan-2T version; the dossier calls it MG-332 and gives the MGK-335 designation to the Platina. It works around 3-8 kHz at 220-235 dB (figures not published); on the Karas and Krivaks it is paired with the Vega variable-depth sonar, lowered down to 100 meters. The game estimates a direct-path range of 8-15 km. The ships use it in search-and-attack groups of 2-4 units in line abreast, alternating active search and fast runs.

**In the game.** A line of pinging Soviet ships is a hunting group: you hear it from far off, so stay outside its direct-path range. The layer is not enough: the Vega can listen beneath it. If they get you, expect RBU rockets, SS-N-14 missiles or a helicopter.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: Soviet ships: MG-332 Titan-2 and similar, 3-8 kHz |
| Array | sfera, 4.0 m | - | medium | acustica.toml: Soviet ships: MG-332 Titan-2 and similar, 3-8 kHz |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: Soviet ships: MG-332 Titan-2 and similar, 3-8 kHz |
| Stern blind sector | 60 ° | - | medium | acustica.toml: Soviet ships: MG-332 Titan-2 and similar, 3-8 kHz |

**Mounted on:** Grisha III (Project 1124M), Krivak II (Project 1135M), Kara (Project 1134B), Slava (Project 1164), Kirov (Project 1144), Koni (Project 1159).

**Sources:** dossier 01 §4.2 [WPKara] [WPSlava] and §7.3; dossier 02 §1.5 and §7.4; acustica.toml (sensori.titan2_attivo).

### MGAB (explosive source)

*Sonobuoys · Soviet Union*

![MGAB (explosive source)](../figure/unita/boa.mgab_0.png)

The MGABs (in OZ, LZ and SZ versions) are 100-800 gram explosive sources that the Tu-142M drops to bounce an echo off the submarine toward RGB-15 buoys. They detonate at 25, 150 or 400 meters; the spiral SZ version produces a train of bangs at 4 Hz. An aircraft can carry up to 240, and a fix takes 2-3 shots at the same spot 3-4 minutes apart. By the Soviets' own account, the explosions stripped the search of all secrecy.

**In the game.** Single explosions or a rapid train of bangs: a Tu-142 is hunting you by echo. After the first shot you have 3-4 minutes before the next: use them to get away from the spot.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | explosive source | - | high | §4.2 [ART-Tu142] |
| Hydrophone depths | 25 / 150 / 400 m | - | high | §4.2 [ART-Tu142] |
| Life | 0 h | - | high | §4.2 [ART-Tu142] |
| Maximum sea state | no limit | - | high | §4.2 [ART-Tu142] |

**Carried by:** Tu-142MK Bear-F.

**Sources:** dossier 17 §4.2 [ART-Tu142]; dossier 17 §3.5, §6.6 and §8.3; asw_aereo.toml (boe.mgab).

### Mk 92 CAS

*Radars · United States*

The combined search and tracking radar of the Mk 92 fire-control system on the Oliver Hazard Perry frigates, derived from the Dutch WM-25, working together with the STIR illuminator. Its band, probably I/J, and its range, estimated at 20-30 miles, are not confirmed by open sources.

**In the game.** It rotates very fast, one sweep per second, and in the game it has a signature of its own: on the ESM it points to a Perry ready to fire. Against a periscope it sees about 4 miles in a calm sea; if you hear it, the frigate is on alert.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 25 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Oliver Hazard Perry (FFG-7).

**Sources:** dossier 11 §1.1 [FASMK92], §2 and §6.1; emettitori.toml (radar.mk92_cas).

### Peel Pair / Plank Shave

*Radars · Soviet Union*

The surface radar of the Nanuchka III missile corvettes, in I/J band, between 8 and 10 GHz. In the game the entry also covers the Plank Shave (“Garpun”), in service from 1979, which besides searching designates targets for the missiles and has a passive channel. Designation for the SS-N-9s, however, comes from another radar, the Band Stand.

**In the game.** On the ESM it resembles a navigation radar: a Nanuchka can pass for a fishing boat. Against the periscope it rates like Soviet navigation radars, about 4 miles in a calm sea.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Nanuchka I (Project 1234).

**Sources:** dossier 11 §1.2 [MPPEEL] [MPPLANK] [WPNAN], §2 and §6.1; emettitori.toml (radar.peel_pair).

### RGB-1

*Sonobuoys · Soviet Union*

![RGB-1](../figure/unita/boa.rgb1_0.png)

The omnidirectional passive buoy of the Il-38, which carries 144 of them; the Tu-142 also uses it. An array of five hydrophones goes down to 35 or 70 meters, then the buoy waits and switches on by itself when it hears something; a radar transponder lets the aircraft find it again. In 1965 trials it detected a diesel submarine at 6-8 knots, in sea state 1-2, at 1.7-4 km. Up to 30% were already faulty on the ground.

**In the game.** Il-38s lay linear barriers of RGB-1s: when one reacts, the aircraft immediately lays a barrier of directional RGB-2s around you. After a string of splashes slow down and change course, because the next barrier will fall ahead of the course they estimate for you.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | high | §4.2 [ART-Il38] [RW-Il38] |
| Hydrophone depths | 35 / 70 m | - | high | §4.2 [ART-Il38] [RW-Il38] |
| Life | 3 h | - | ESTIMATE | §4.2 [ART-Il38] [RW-Il38] |
| Indicative range (R50) | 2.8 km | - | high | §4.2 [ART-Il38] [RW-Il38] |
| Maximum sea state | no limit | - | high | §4.2 [ART-Il38] [RW-Il38] |

**Carried by:** Il-38 May.

**Sources:** dossier 17 §4.2 [ART-Il38] [RW-Il38]; dossier 17 §3.4 and §6.6; asw_aereo.toml (boe.rgb1).

### RGB-15

*Sonobuoys · Soviet Union*

![RGB-15](../figure/unita/boa.rgb15_0.png)

A broadband passive buoy of the Tu-142M, between 2 and 5,000 Hz, lasting 2 hours; the aircraft carries 44. On its own it hears little, 0.5-1 km, and it is used to replace RGB-75s in the field. Its real job is to receive the echo of MGAB explosive charges: in that role range rises to 5-10 km. In 1987 the method was found to detect nothing in the Barents Sea.

**In the game.** On its own it is no serious threat. It becomes one when the explosions start: the echo off your hull reaches it from kilometers away, so move away from where the charges fall.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | high | §4.2 [ART-Tu142] |
| Hydrophone depths | 150 m | - | ESTIMATE | §4.2 [ART-Tu142] |
| Life | 2 h | - | high | §4.2 [ART-Tu142] |
| Indicative range (R50) | 0.8 km | - | high | §4.2 [ART-Tu142] |
| Maximum sea state | no limit | - | high | §4.2 [ART-Tu142] |

**Carried by:** Tu-142MK Bear-F.

**Sources:** dossier 17 §4.2 [ART-Tu142]; dossier 17 §3.5 and §6.6; asw_aereo.toml (boe.rgb15).

### RGB-2

*Sonobuoys · Soviet Union*

![RGB-2](../figure/unita/boa.rgb2_0.png)

The directional passive buoy of the Il-38 and the Be-12N: a 13-element antenna at 20 meters rotates at 8 rpm and gives the bearing of the sound with a 5-7 degree error. It lasts 40-45 minutes and hears a quiet diesel submarine at 1.5-2 km. It is laid after an omnidirectional buoy has reacted, as a precision barrier; the Il-38 carries 10.

**In the game.** RGB-2s arrive when you have already been heard: they give the bearing, and two buoys are enough to locate you. They last less than an hour and hear out to a couple of kilometers: slipping away quietly is often enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive directional | - | high | §4.2 [ART-Il38] [ART-Be12N] |
| Hydrophone depths | 20 m | - | high | §4.2 [ART-Il38] [ART-Be12N] |
| Life | 1 h | - | high | §4.2 [ART-Il38] [ART-Be12N] |
| Bearing error (σ) | 6 ° | - | high | §4.2 [ART-Il38] [ART-Be12N] |
| Indicative range (R50) | 1.8 km | - | high | §4.2 [ART-Il38] [ART-Be12N] |
| Maximum sea state | no limit | - | high | §4.2 [ART-Il38] [ART-Be12N] |

**Carried by:** Il-38 May.

**Sources:** dossier 17 §4.2 [ART-Il38] [ART-Be12N]; dossier 17 §3.4 and §6.6; asw_aereo.toml (boe.rgb2).

### RGB-25

*Sonobuoys · Soviet Union*

![RGB-25](../figure/unita/boa.rgb25_0.png)

The Tu-142M's directional passive buoy, with a hydrophone that goes down to 150 meters; the search-and-attack load includes 10. Open sources say little about its performance. In 1987 the same commission that failed the RGB-75 judged it ineffective in sea states 3-5.

**In the game.** If a Tu-142 lays directional buoys near you it wants your bearing: change course and depth. In sea state 3 or higher it is of little use.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive directional | - | high | §4.2 [ART-Tu142] |
| Hydrophone depths | 150 / 50 m | - | ESTIMATE | §4.2 [ART-Tu142] |
| Life | 1 h | - | ESTIMATE | §4.2 [ART-Tu142] |
| Bearing error (σ) | 6 ° | - | ESTIMATE | §4.2 [ART-Tu142] |
| Indicative range (R50) | 2 km | - | ESTIMATE | §4.2 [ART-Tu142] |
| Maximum sea state | 2 | - | high | §4.2 [ART-Tu142] |

**Carried by:** Tu-142MK Bear-F.

**Sources:** dossier 17 §4.2 [ART-Tu142]; dossier 17 §3.5; asw_aereo.toml (boe.rgb25).

### RGB-55A (active)

*Sonobuoys · Soviet Union*

![RGB-55A (active)](../figure/unita/boa.rgb55a_0.png)

The command-activated omnidirectional active buoy of the Tu-142M, which carries 10. It transmits on four frequencies for an hour at most and detects a submarine at about 5 km, measuring its range with a 75-100 meter error, plus Doppler. In 1987 it proved unable to detect anything in the Barents Sea.

**In the game.** A ping from a nearby buoy: the Tu-142 wants your range for an attack. You hear it long before the buoy hears you: take the bearing and move away.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | active omnidirectional | - | high | §4.2 [ART-Tu142] |
| Hydrophone depths | 150 m | - | ESTIMATE | §4.2 [ART-Tu142] |
| Life | 1 h | - | high | §4.2 [ART-Tu142] |
| Indicative range (R50) | 5 km | - | high | §4.2 [ART-Tu142] |
| Maximum sea state | no limit | - | high | §4.2 [ART-Tu142] |

**Carried by:** Tu-142MK Bear-F.

**Sources:** dossier 17 §4.2 [ART-Tu142]; dossier 17 §3.5 and §8.3; asw_aereo.toml (boe.rgb55a).

### RGB-75 (infrasonic)

*Sonobuoys · Soviet Union*

![RGB-75 (infrasonic)](../figure/unita/boa.rgb75_0.png)

The Tu-142M's infrasonic buoy: it listens continuously between 2 and 60 Hz for up to 5 hours, hunting the lowest lines of submarines. The aircraft carries 66 and lays them in fields with a 10-20 km mesh. Its real range was at most 1 km against a slow target, but 15-20 km at 12 knots; in 1987 a commission judged it ineffective in sea states 3-5. In 1983 it took 4 RGB-75s for each hour of tracking.

**In the game.** It hears propeller lines at very low frequency: against a 688 at 8 knots it reaches under one kilometer, at 12 knots about 3, at 20 knots tens of kilometers. Inside a Tu-142 field keep your speed below 8 knots.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | high | §4.2 [ART-Tu142] |
| Hydrophone depths | 150 m | - | ESTIMATE | §4.2 [ART-Tu142] |
| Life | 5 h | - | high | §4.2 [ART-Tu142] |
| Indicative range (R50) | 1 km | - | high | §4.2 [ART-Tu142] |
| Maximum sea state | 2 | - | high | §4.2 [ART-Tu142] |

**Carried by:** Tu-142MK Bear-F.

**Sources:** dossier 17 §4.2 [ART-Tu142]; dossier 17 §3.5, §6.6 and §8.4; asw_aereo.toml (boe.rgb75).

### RGB-NM “Chinara”

*Sonobuoys · Soviet Union*

![RGB-NM “Chinara”](../figure/unita/boa.rgb_nm_0.png)

The “Chinara” omnidirectional passive buoy of the Be-12 and of the Ka-25 and Ka-27 helicopters, which carry up to 36. With its hydrophone at 20 meters it listens between 7 and 10 kHz and transmits only when the signal crosses a threshold, for the operator to judge by ear; it ignores peaks shorter than 10-15 seconds and can wait up to 6 hours. Range runs from 0.2 to 5 km (the CIA estimated 2.7 km against a noisy target) and above sea state 3 it becomes useless. In 1966 28% were faulty; later reliability rose to 0.7-0.8.

**In the game.** It only hears close in and at high frequency: slow and quiet, you can pass a few kilometers away without tripping it. Above sea state 3 it is nearly deaf.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | high | §4.2 [ART-Be12] [CIA72] |
| Hydrophone depths | 20 m | - | high | §4.2 [ART-Be12] [CIA72] |
| Life | 6 h | - | high | §4.2 [ART-Be12] [CIA72] |
| Indicative range (R50) | 2.7 km | - | high | §4.2 [ART-Be12] [CIA72] |
| Maximum sea state | 3 | - | high | §4.2 [ART-Be12] [CIA72] |

**Carried by:** Ka-25PL Hormone-A, Be-12 Mail.

**Sources:** dossier 17 §4.2 [ART-Be12] [CIA72]; dossier 17 §3.1 and §3.2; asw_aereo.toml (boe.rgb_nm).

### RGB-NM-1 “Zheton”

*Sonobuoys · Soviet Union*

![RGB-NM-1 “Zheton”](../figure/unita/boa.rgb_nm1_0.png)

The “Zheton” is the improved version of the Chinara, used by the same Be-12, Ka-25 and Ka-27. It works the same way, an omnidirectional passive buoy with a threshold and aural listening between 7 and 10 kHz, but the hydrophone depth is chosen on the ground from 20, 40 or 100 meters. It has the same limits: a few kilometers of range and no use above sea state 3.

**In the game.** As with the Chinara, low speed and a few kilometers of distance are usually enough. A buoy that reacts immediately draws a barrier of more buoys ahead of your course: if you hear a series being laid, change course decisively.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | passive omnidirectional | - | high | §4.2 [ART-Be12] [CIA72] |
| Hydrophone depths | 20 / 40 / 100 m | - | high | §4.2 [ART-Be12] [CIA72] |
| Life | 6 h | - | high | §4.2 [ART-Be12] [CIA72] |
| Indicative range (R50) | 2.7 km | - | high | §4.2 [ART-Be12] [CIA72] |
| Maximum sea state | 3 | - | high | §4.2 [ART-Be12] [CIA72] |

**Carried by:** Ka-27PL Helix-A.

**Sources:** dossier 17 §4.2 [ART-Be12] [CIA72]; dossier 17 §6.6; asw_aereo.toml (boe.rgb_nm1).

### RLB “Poplavok-1A” (radar beacon)

*Sonobuoys · Soviet Union*

![RLB “Poplavok-1A” (radar beacon)](../figure/unita/boa.rlb_0.png)

The “Poplavok-1A” is not an acoustic buoy but a radar beacon: it floats and answers radar to mark a point. The Ka-25 drops it from no higher than 200 meters and carries 3; it works for about 20 minutes. In search-and-attack pairs the search helicopter marks the contact's position this way, and the armed one homes on it by radar.

**In the game.** It does not hear you: it tells the armed helicopter where the search helicopter found you. If you hear its splash after a dip, the attack is on its way: leave the spot quickly.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Function | radar beacon | - | high | §4.2 [RW-Ka25] |
| Hydrophone depths | 0 m | - | high | §4.2 [RW-Ka25] |
| Life | 0 h | - | high | §4.2 [RW-Ka25] |
| Maximum sea state | no limit | - | high | §4.2 [RW-Ka25] |

**Carried by:** Ka-25PL Hormone-A.

**Sources:** dossier 17 §4.2 [RW-Ka25]; dossier 17 §3.1; asw_aereo.toml (boe.rlb).

### Sea Giraffe 50HC

*Radars · Sweden*

The Sea Giraffe 50HC is the search radar of the Swedish Stockholm-class corvettes, Stockholm and Malmö of 1985, which pair it with a navigation radar and the 9LV200 fire-control director. In the 1980s it sits on top of a slender mast; the enclosed tower will come with the 2000-2002 modernization. In the game it is an air search radar in G band, around 5 GHz, with one sweep every second and a half and the antenna at 22 meters.

**In the game.** On the ESM it is a unique signature that means a Swedish corvette: the American SPS-10/67 is also in G band, but it turns much more slowly. You hear it out to about 17 miles. It turns fast and sees a periscope at about 2 miles in a calm sea, half a mile in sea state 4, a snorkel at 6: near a Stockholm hunting with its VDS, raise the periscope seldom and briefly.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | G | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1.5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Stockholm (K11).

**Sources:** dossier 35 §1 and §2; dossier 11 §6.1 and §6.3; extracted/navi/stockholm/RAPPORTO.md; libretto.toml [stockholm]; tools/pipeline/emettitori.py (Stockholm fit); emettitori.toml (radar.sea_giraffe, suite.stockholm).

### Seaspray Mk 1

*Radars · United Kingdom*

The Seaspray is the radar the Lynx carries in its nose: a surface search radar in I/J band, designed to find small targets on the sea, such as fast attack craft, and to guide Sea Skua missiles against them. It is the sensor that turns the Lynx into a small flying warship against light units, and it also watches the surface during the submarine hunt.

**In the game.** On ESM it sounds like an I-band helicopter radar, with a recognizable signature, switched on in cycles. It is built for small targets: in the game it sees the periscope head at about 7 km in sea state 2 and at under 3 km in sea state 4, the snorkel out to about 18 km (estimates, a little below the SH-60B's APS-124). If you hear it, lower the periscope and the snorkel mast: it means a Lynx from a Type 22 is airborne.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 50 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Lynx HAS.3.

**Sources:** dossier 38 §2 [Wikipedia Westland Lynx] [Seaspray]; emettitori.toml (radar.seaspray: ranges ESTIMATE).

### Snoop Tray / Snoop Pair

*Radars · Soviet Union*

The family of Soviet submarine surface radars, in I band, mounted on a mast: from Snoop Tray (RLK-101 “Albatros”) to Snoop Pair (MRK-50 “Kaskad”), in use from the Whiskeys of the early 1950s onward. Victor III, Charlie II, Oscar and Typhoon carry them; the diesel Kilo and Foxtrot have similar versions. The Alfa and Akula mount the “Chibis”, which the game treats the same way. Sources match names to classes inconsistently.

**In the game.** A Soviet submarine on patrol almost never switches on its radar: if you hear it on the ESM, there is a boat at periscope depth or surfaced within about ten miles. The signal gives you a bearing without your having to make any noise.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 11 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Victor III (Project 671RTM), Akula I (Project 971), Oscar II (Project 949A), Typhoon (Project 941), Kilo (Project 877), Alfa (Project 705), Charlie II (Project 670M), Foxtrot (Project 641), Delta III (Project 667BDR), Sierra I (Project 945), Victor I (Project 671).

**Sources:** dossier 11 §1.5 [MPSNOOP] [WPORANGE] [NAVYP387] [DSRM705], §3.4 and §6.1; emettitori.toml (radar.snoop).

### Terma (navigation radar)

*Radars · Sweden*

The Terma is the navigation radar of the Swedish Näcken submarines (A14), three boats of 1980-81, on top of the mast. It works in I band, with one sweep every 3 seconds and the antenna about 7 meters above the water. It is used for navigation and for a quick look at the surface: in the game it sees ships out to about 10 miles.

**In the game.** In the game an AI submarine starts in radar silence and switches it on only if the mission calls for it: hearing it is rare. On the ESM it blends in with the other I-band navigation radars, and with the antenna so low you only hear it out to about 10 miles; a bearing where there is no ship suggests a boat at periscope depth. It does not see your periscope head, but it sees ships and a surfaced boat.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 3 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 10 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Nacken (A14).

**Sources:** dossier 35 §1; dossier 11 §3.4 and §6.3; extracted/navi/nacken/RAPPORTO.md; libretto.toml [nacken]; tools/pipeline/emettitori.py (Näcken fit); emettitori.toml (radar.terma, suite.nacken).

### Top Plate (Fregat-M)

*Radars · Soviet Union*

Top Plate is the NATO reporting name for the MR-710/750 “Fregat-M/MA” three-dimensional air search radar, of the same family as the Top Steer (MR-700 “Fregat”). It works in D/E band, with the antenna turning once every 5 or 10 seconds (12 or 6 rpm) and a range of 150-300 km against aircraft. In 1989 it is on the newest Soviet units: on Frunze and Kalinin it sits on the after mast, and the game fits it to the Udaloys, in D band around 1.5 GHz, with one sweep every 5 seconds and the antenna at 35 meters.

**In the game.** On the ESM the signature is unique: one pass every 5 seconds in D band means an Udaloy, which keeps it on from the start like every Soviet ship on search. Rarely, the receiver mistakes it for the other D-band radar, the Type 967/968 or the DRBV 22. Below 2 GHz the WLR-8 intercepts a little less reliably, but with the antenna at 35 meters you hear it out to about 20 miles. Against the periscope it sees little, one mile in a calm sea and nothing in sea state 4, a snorkel at 4 miles: what sees you is the ship's navigation radar and its Polinom sonar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | D | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 1.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Udaloy (Project 1155).

**Sources:** dossier 11 §1.2 [WPSLAVA] [RTTOP], §2, §3.4, §6.1 and §6.3; dossier 01 §7.4; extracted/navi/kirov/RAPPORTO.md (Frunze and Kalinin); emettitori.toml (radar.top_plate, suite.udaloy, esm.wlr8).

### Top Sail / Top Pair / Top Steer

*Radars · Soviet Union*

The big three-dimensional air search radars of the major Soviet units: the Top Sail (MR-600 “Voskhod”) of the Kara cruisers, in D band with about 300 km of range; the Top Pair (MR-800), which joins a Top Sail and a Big Net back to back, and the Top Steer (MR-700 “Fregat”) of the Kirov and the Slavas. In the game they are a single entry.

**In the game.** On the ESM the signature is unique and slow, one sweep every 6-10 seconds: there is a Soviet cruiser on the horizon. It does little harm to the periscope, about a mile in a calm sea, but the ship also carries navigation and fire-control radars.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | C | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 0.8 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 8 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Kara (Project 1134B), Kirov (Project 1144), Slava (Project 1164).

**Sources:** dossier 11 §1.2 [RW1134B] [QSL] [MPTOPSAIL] [WPSLAVA] [RTTOP], §2 and §6.1; emettitori.toml (radar.top_sail).

### Type 1006

*Radars · United Kingdom*

The Type 1006 is a Kelvin Hughes I-band navigation and surface search radar. In the game the Type 22 frigates carry it, with the antenna at 20 meters and one sweep every 2.5 seconds, and it is the radar the ship keeps on even in quiet transit. The recognition book also lists it on the Trafalgar submarines, which in the game however use the BPS-15 model.

**In the game.** On the ESM it blends in with the other I-band navigation radars, civilian and Soviet included, and the receiver sometimes shows only the generic class. You hear it out to about 15 miles. If you play the Alfa it is the Type 22's most dangerous radar: it sees a periscope at about 4 miles in a calm sea, one and a half in sea state 4, a snorkel at 9. When the bearing matches a British frigate, keep your exposures short.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 2.5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Type 22 Broadsword (Batch 1), Type 22 Boxer (Batch 2).

**Sources:** dossier 11 §1.5, §2, §6.1 and §6.3; libretto.toml [type22] [trafalgar]; tools/pipeline/emettitori.py (fits of work lots 1 and 2); emettitori.toml (radar.tipo1006, suite.type22).

### Type 18 (search)

*Periscopes · United States*

![Type 18 (search)](../figure/unita/periscopio.type18_0.png)

![Type 18 (search)](../figure/unita/periscopio.type18_1.png)

The search periscope of the 688 and Sturgeon classes, built by Kollmorgen from 1975: a large head with three magnifications (1.5, 6 and 12×), low-light mode, TV and photo cameras, and ESM antennas to listen for radars while raised. For that very reason it is more exposed than the Type 2 attack periscope: a larger radar cross-section and a bigger feather. In 1989 its TV was almost certainly black and white.

**In the game.** At the Periscope station select the Type 18 and raise it (8 seconds). Magnifications cycle through 1.5, 6 and 12×; at night switch to low light; the photo key puts the image in the mission log. Keep it up briefly and slow: above 6 knots the feather shows and the image shakes; beyond 15 knots it risks damage.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (32°), 6.0× (8°), 12.0× (4°) | - | medium | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Elevation | -10° to +60.0° | - | medium | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Rangefinder | split-image stadimeter | - | medium | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Viewing modes | day, low light, TV | - | medium | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| ESM in the head | yes | - | medium | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Radar cross-section (1 m exposed) | 1.5 m² | - | ESTIMATE | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Raise time | 8 s | - | ESTIMATE | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |
| Damage speed | 15 kn | - | ESTIMATE | §2.1 [PAT] [K18] [NSL2] [NOVA-P] |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637).

**Sources:** dossier 20 §2.1 [PAT] [K18] [NSL2] [NOVA-P] and §8.1; periscopi.toml (periscopi.type18).

### Type 2 (attack)

*Periscopes · United States*

![Type 2 (attack)](../figure/unita/periscopio.type2_0.png)

The attack periscope of the 688 and Sturgeon classes: it is the same design described in the US Navy's 1946 manual, updated and still in service in the 1990s. The head is very slim, little more than 6 centimeters in the 1959 2D version, and makes little feather and little radar echo. It has two magnifications, 1.5× with a 32-degree field and 6× with 8, the split-image stadimeter and a line of sight that elevates to 74.5 degrees, in effect the whole sky. It has neither night vision nor ESM.

**In the game.** At the Periscope station select the Type 2 and raise it (6 seconds). For an air search make three sweeps in low power, at the 14- and 44-degree stops and at maximum elevation; for range bring the ghost image's waterline onto the masthead and read the stadimeter. At night it sees only what is lit. It is the periscope for the last stage of an attack: exposures of about ten seconds, below 6 knots.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (32°), 6.0× (8°) | - | high | §2.1 [PSM] [NSL2] [NOVA-P] |
| Elevation | -10° to +74.5° | - | high | §2.1 [PSM] [NSL2] [NOVA-P] |
| Rangefinder | split-image stadimeter | - | high | §2.1 [PSM] [NSL2] [NOVA-P] |
| Viewing modes | day | - | high | §2.1 [PSM] [NSL2] [NOVA-P] |
| ESM in the head | no | - | high | §2.1 [PSM] [NSL2] [NOVA-P] |
| Radar cross-section (1 m exposed) | 0.2 m² | - | ESTIMATE | §2.1 [PSM] [NSL2] [NOVA-P] |
| Raise time | 6 s | - | ESTIMATE | §2.1 [PSM] [NSL2] [NOVA-P] |
| Damage speed | 15 kn | - | ESTIMATE | §2.1 [PSM] [NSL2] [NOVA-P] |

**Mounted on:** Los Angeles (SSN-688, Flight I), Sturgeon (SSN-637).

**Sources:** dossier 20 §2.1 [PSM] [NSL2] [NOVA-P] [KOL], §7 and §8.1; periscopi.toml (periscopi.type2).

### Type 967/968

*Radars · United Kingdom*

The Type 967/968 is the surveillance radar of the Royal Navy's Type 22 frigates, on top of the forward tower; the same ship carries the two Type 910s, forward and aft, and the Sea Wolf missiles. Both series of the class carry it, Batch 1 and Batch 2. In the game it is an air search radar in D band, around 1.5 GHz, with one sweep every 2 seconds and the antenna at 22 meters.

**In the game.** On the ESM it is a unique D-band signature, one pass every 2 seconds, rarely mistaken for the Top Plate or the DRBV 22. The WLR-8 hears it out to about 17 miles; the Alfa's Bukhta, which starts at 2 GHz, does not hear it at all, which is a problem, because against a periscope it reaches about a mile and a half in a calm sea, half a mile in sea state 4, and it sees a snorkel at 5. As on other NATO ships, it comes on when the group knows it has been detected.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | D | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 1.5 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 2 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Type 22 Broadsword (Batch 1), Type 22 Boxer (Batch 2).

**Sources:** dossier 32 §4; dossier 11 §3.2, §6.2 and §6.3; extracted/navi/type22/RAPPORTO.md; extracted/navi/type22b2/RAPPORTO.md; libretto.toml [type22] [type22b2]; tools/pipeline/emettitori.py (fits of work lots 1 and 2); emettitori.toml (radar.tipo967, suite.type22, suite.type22b2, esm.bukhta).

### VGS-2 “Oka”

*Sonars · Soviet Union*

![VGS-2 “Oka”](../figure/unita/sonar.vgs2_0.png)

The “Oka” dipping sonar of the Ka-25PL, the Soviet anti-submarine helicopter that preceded the Ka-27, still aboard Kresta IIs, Karas and Moskvas and some Kievs in 1985-1991. The cable is 125 meters and range reaches about 6 km; the CIA estimated at least 5.5 km active and up to 2.3 km passive, with an accuracy of about 100 yards and 1 degree. It was judged unusable at night and in bad weather, and its cycle was about a third slower than the Ka-27's.

**In the game.** Slower and shallower than the VGS-3, and idle at night and in heavy seas. About a quarter of an hour passes between dips: that is your moment to get away.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: VGS-2 (Ka-25): ESTIMATE |
| Array | sfera, 0.5 m | - | medium | acustica.toml: VGS-2 (Ka-25): ESTIMATE |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: VGS-2 (Ka-25): ESTIMATE |
| Mode | passive | - | medium | acustica.toml: VGS-2 passive: ESTIMATE |
| Array | sfera, 0.5 m | - | medium | acustica.toml: VGS-2 passive: ESTIMATE |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: VGS-2 passive: ESTIMATE |

**Mounted on:** Ka-25PL Hormone-A.

**Sources:** dossier 17 §3.1 [RW-Ka25] [CIA72] [ART-Ka27]; dossier 17 §6.5; asw_aereo.toml (sonar_immersione.vgs2); acustica.toml (sensori.vgs2).

### VGS-3 “Ros'-V”

*Sonars · Soviet Union*

![VGS-3 “Ros'-V”](../figure/unita/sonar.vgs3_0.png)

The “Ros'-V” dipping sonar of the Ka-27PL, in service from 1981 as part of the “Osminog” system. The body goes down to 150 meters, forms its beams electronically and has passive listening, echo, stepped active search and tracking modes. In a 1977 Black Sea trial it found a diesel submarine at 8 km passively and 7 km by echo; its frequency remains unknown. Active mode was rarely used because it gave the helicopter away, and at night it was not dipped at all. In 1987, in the Mediterranean, a group of Ka-27s tracked two foreign submarines for 11 hours.

**In the game.** By day the Ka-27s listen silently, in groups, 3-10 minutes per dip and then a 4-6 km jump: against them, what counts is being slow and quiet. If you hear their ping they have a contact or a suspicion: move away and change depth. At night they do not dip, and that is the time to slip through.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Mode | active | - | medium | acustica.toml: VGS-3 (Ka-27PL): active only with a contact (17 §6.5); frequency and SL ESTIMATE |
| Array | sfera, 0.5 m | - | medium | acustica.toml: VGS-3 (Ka-27PL): active only with a contact (17 §6.5); frequency and SL ESTIMATE |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: VGS-3 (Ka-27PL): active only with a contact (17 §6.5); frequency and SL ESTIMATE |
| Mode | passive | - | medium | acustica.toml: VGS-3 passive: one sweep <= 30 s over 3-10 min (17 §6.5); bands ESTIMATE |
| Array | sfera, 0.6 m | - | medium | acustica.toml: VGS-3 passive: one sweep <= 30 s over 3-10 min (17 §6.5); bands ESTIMATE |
| Maximum listening speed | 30 kn | - | medium | acustica.toml: VGS-3 passive: one sweep <= 30 s over 3-10 min (17 §6.5); bands ESTIMATE |

**Mounted on:** Ka-27PL Helix-A.

**Sources:** dossier 17 §3.2 [ART-Ka27]; dossier 17 §6.5 and §8.3; asw_aereo.toml (sonar_immersione.vgs3); acustica.toml (sensori.vgs3).

### Wet Eye

*Radars · Soviet Union*

The surface search radar of the Il-38 “May”, part of the “Berkut-38” system, in service since 1959: a radome under the fuselage, full rotation or sectors of 60 and 150 degrees, and a mode that scans a square 20 km on a side. The same radar is on the basic Tu-142. Russian sources judge it archaic; according to the CIA it could detect an exposed mast at 25 miles in the best conditions. The I band is an estimate.

**In the game.** On the ESM it is easily mistaken for the P-3C's APS-115. The Il-38 keeps it on for long stretches, minutes at a time, and also uses it before laying buoys: a frequent signal means the aircraft is preparing a buoy field. In a calm sea it sees a periscope at about 4 miles.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 6 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 4 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 1.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 80 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Il-38 May.

**Sources:** dossier 11 §1.4 [MPWETEYE] [WPIL38] [RWIL38], §3.4 and §6.1; dossier 17 §3.4 [ART-Il38] [CIA72] and §8.2; emettitori.toml (radar.wet_eye).

### civilian navigation radar (X + S)

*Radars · neutral*

The navigation radars of merchant ships: almost always one in X band, and on larger ships and tankers a second in S band. They have modest power, the antenna 25-40 meters above the water and a fast rotation, one sweep every 2.5-3 seconds. They stay on whenever the ship is under way. A merchant's operator is not looking for periscopes, but the screen shows them anyway.

**In the game.** They are the ESM's background noise on busy routes, and Soviet navigation radars, Don-2 and Palm Frond, share the same band: an “I-band navigation radar” contact may be a freighter or a cruiser. They pose little danger to the periscope, about 2 miles in a calm sea.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | I | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 9 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 2.5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 2) | 2 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |
| Periscope detection (R50, sea state 4) | 0.5 nm | - | ESTIMATE | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Hauk (Norwegian fast attack craft), Oslo (F300), Stockholm (K11), Merchant ship (Ravenstvo, Leninskiy Komsomol type), Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk), Tanker (Sea Isle City, 1981), Distant-water trawler (Atlantic Peace, 1987), Bulk carrier, Coastal tanker and chemical tanker, Ro-ro passenger ferry, Ocean-going tug, Diesel-electric icebreaker, Oceanographic research ship, Coastal fishing boat (longliner, gillnetter), Purse seiner.

**Sources:** dossier 11 §1.3, §2 and §6.1-6.4; emettitori.toml (radar.nav_civ).

### fire-control radar

*Radars · United States*

Under this entry the game groups all fire-control and illumination radars: American ones such as the SPG-60, STIR and SPG-51, Soviet ones such as Pop Group, Head Light, Eye Bowl, Top Dome, Front Door, Kite Screech and Bass Tilt. They work in the high bands, from G to K, and do not rotate: they point at a target already detected to guide guns and missiles. They stay off until an engagement begins, and their useful range is 10-40 miles. The Eye Bowl of the Krivaks and the Kirov guides the SS-N-14 anti-submarine missile.

**In the game.** A fire-control radar switched on means an engagement in progress: on the ESM it is a threat alarm, not a mere contact. If the beam is pointed at you, you are already detected, whatever the range; lower everything and go deep.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | J | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 15 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 1 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 30 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Mounted on:** Oliver Hazard Perry (FFG-7), Kidd (DDG-993), Spruance (DD-963), Iowa (BB-61), Kara (Project 1134B), Kirov (Project 1144), Slava (Project 1164), Krivak II (Project 1135M), Koni (Project 1159), Nanuchka I (Project 1234), Hauk (Norwegian fast attack craft), Oslo (F300), Stockholm (K11), Knox (FF-1052), Ticonderoga (CG-47), Type 22 Broadsword (Batch 1), Type 22 Boxer (Batch 2), Udaloy (Project 1155), Grisha III (Project 1124M), Ugra (Project 1886).

**Sources:** dossier 11 §1.1-1.2, §2 and §6.1-6.3; emettitori.toml (radar.fc).

### Granit seeker

*Radars · Soviet Union*

The active radar head of the P-700 Granit (SS-N-19), the big anti-ship missile of the Oscars and the Kirov. It can also home on the source of electronic jamming. It switches on in the final phase of flight; sources describe a networked salvo in which one missile climbs to search and designate while the others fly low, but the same literature warns that there are doubts about this mechanism. The J band is an estimate.

**In the game.** For the 688 it is an alarm: a J-band seeker signature means a Granit salvo is already flying toward the ships you are escorting. By then the launcher is somewhere below you: look for it with the sonar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Band | J | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Frequency | 15 GHz | - | medium | emettitori.toml (dossier 11 §1 and §6.4) |
| Rotation period | 0.5 s | - | low | emettitori.toml (dossier 11 §1 and §6.4) |
| Range against a large ship | 15 nm | - | low | emettitori.toml (dossier 11 §1 and §6.4) |

**Sources:** dossier 11 §1.6 [WPGRANIT] and §2; dossier 05 §3.3 [RWP700] [WPGranit]; emettitori.toml (radar.granit).

### «Lebed'-11/21» (del comandante)

*Periscopes · Soviet Union*

![«Lebed'-11/21» (del comandante)](../figure/unita/periscopio.lebed_0.png)

![«Lebed'-11/21» (del comandante)](../figure/unita/periscopio.lebed_1.png)

The “Lebed-11” and “Lebed-21” are the commander's, that is attack, periscopes of the Soviet third-generation submarines: the Akula I has one or the other, the Typhoon the Lebed-21. They accompany the “Signal-3” television periscope. Magnifications, field and head are not published; in the game they have a slim head, two magnifications and a night intensifier.

**In the game.** It is the hardest Soviet head to see: little feather and little radar echo. An Akula attacking you looks through this one, for about ten seconds every few minutes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 [APA] [RW-971] |
| Elevation | -10° to +45.0° | - | ESTIMATE | §4.1 [APA] [RW-971] |
| Rangefinder | graduated reticle | - | medium | §4.1 [APA] [RW-971] |
| Viewing modes | day, image intensifier | - | ESTIMATE | §4.1 [APA] [RW-971] |
| ESM in the head | no | - | medium | §4.1 [APA] [RW-971] |
| Radar cross-section (1 m exposed) | 0.3 m² | - | ESTIMATE | §4.1 [APA] [RW-971] |
| Raise time | 6 s | - | ESTIMATE | §4.1 [APA] [RW-971] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 [APA] [RW-971] |

**Mounted on:** Akula I (Project 971), Typhoon (Project 941).

**Sources:** dossier 20 §4.1-4.2 [APA] [RW-971] and §8.3; periscopi.toml (periscopi.lebed).

### «Signal-3» (universale TV)

*Periscopes · Soviet Union*

![«Signal-3» (universale TV)](../figure/unita/periscopio.signal3_0.png)

![«Signal-3» (universale TV)](../figure/unita/periscopio.signal3_1.png)

The “Signal-3” is the universal television periscope of the Soviet third-generation nuclear submarines: Akula I, Oscar II and Typhoon. It is paired with a commander's periscope, the “Lebed” or the PZNS-10. Its role is known, its optics are not; for the game it has two magnifications, a night intensifier and TV.

**In the game.** An enemy search head is large, so it is visible to your periscope and radar by the same rules that apply to you. The Soviets raise the radar warning antenna first: if you switch on the BPS-15, they know.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |
| Elevation | -15° to +60.0° | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |
| Rangefinder | graduated reticle | - | medium | §4.1 [APA] [RW-971] [RW-949] |
| Viewing modes | day, image intensifier, TV | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |
| ESM in the head | no | - | medium | §4.1 [APA] [RW-971] [RW-949] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |
| Raise time | 8 s | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 [APA] [RW-971] [RW-949] |

**Mounted on:** Akula I (Project 971), Oscar II (Project 949A), Typhoon (Project 941).

**Sources:** dossier 20 §4.1-4.2 [APA] [RW-971] [RW-949] and §8.3; periscopi.toml (periscopi.signal3).

### «Signal» (universale, sistema TV-1)

*Periscopes · Soviet Union*

![«Signal» (universale, sistema TV-1)](../figure/unita/periscopio.signal_0.png)

![«Signal» (universale, sistema TV-1)](../figure/unita/periscopio.signal_1.png)

The “Signal” is the Alfa's only periscope: universal and automated, in service since 1972, it is part of the TV-1 television system. The commander sees the outside on a screen at his console and moves the periscope remotely; a vertical camera in the sail shows the sky even with the periscope lowered. Once the periscope froze in the Arctic and the boat navigated by radar alone. Optical data are not known: the cooled night channel existed on Soviet periscopes from 1965 and is plausible here too.

**In the game.** With the Alfa, at the Periscope station, raise the Signal (8 seconds): magnifications 1.5× and 6×, and at night the intensifier with its yellow-green image. Range is estimated with the reticle, choosing the target's height and counting divisions: it is less precise than the American stadimeter. Soviet procedure calls for the radar warning antenna first and then the periscope, at low speed.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Elevation | -15° to +60.0° | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Rangefinder | graduated reticle | - | medium | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Viewing modes | day, image intensifier, TV | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| ESM in the head | no | - | medium | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Raise time | 8 s | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 §4.4 [APA] [DS705] [SOB] [KOL705] |

**Mounted on:** Alfa (Project 705).

**Sources:** dossier 20 §4.1 and §4.4 [APA] [DS705] [SOB] [KOL705] [MM], §7 and §8.2; periscopi.toml (periscopi.signal).

### MT-70 (complesso TV)

*Periscopes · Soviet Union*

![MT-70 (complesso TV)](../figure/unita/periscopio.mt70_0.png)

The MT-70 is the television system of the Soviet second-generation nuclear submarines, the Victor III (MT-70-10) and Charlie II: a camera for watching the surface and the ice. In good weather it works down to a depth of about fifty meters, looking at the surface and the ice from below. It may be the same system called “Kefal”.

**In the game.** By day and in good weather a Victor III or Charlie II can watch the surface and sky without raising anything: you will not see its periscope, but it can see a silhouette on the surface. Against them do not rely on the sea being clear of masts.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.0× (30°) | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |
| Elevation | -10° to +30.0° | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |
| Rangefinder | graduated reticle | - | medium | §4.1 §4.2 [APA] [PAV] |
| Viewing modes | TV | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |
| ESM in the head | no | - | medium | §4.1 §4.2 [APA] [PAV] |
| Radar cross-section (1 m exposed) | 0.5 m² | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |
| Raise time | 8 s | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 §4.2 [APA] [PAV] |

**Mounted on:** Victor III (Project 671RTM), Charlie II (Project 670M).

**Sources:** dossier 20 §4.1-4.2 [APA] [PAV] and §8.3; periscopi.toml (periscopi.mt70).

### PZNG-10M (zenitale e di navigazione)

*Periscopes · Soviet Union*

![PZNG-10M (zenitale e di navigazione)](../figure/unita/periscopio.pzng10m_0.png)

![PZNG-10M (zenitale e di navigazione)](../figure/unita/periscopio.pzng10m_1.png)

The zenithal and navigation periscope of the Victor III, accompanied by the periscope of the MT-70-10 television system. Its role is known, its optics are not. For scale, wartime Soviet zenithal periscopes had 1.5× and 6× with 40 and 10 degree fields and looked straight up, with a bigger head than the commander's.

**In the game.** Before raising the periscope a Soviet boat sweeps with passive sonar and raises the radar warning antenna; then it exposes a large head, which in a calm sea your radar and periscope can catch.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 [APA] |
| Elevation | -15° to +90.0° | - | ESTIMATE | §4.1 [APA] |
| Rangefinder | graduated reticle | - | medium | §4.1 [APA] |
| Viewing modes | day, image intensifier | - | ESTIMATE | §4.1 [APA] |
| ESM in the head | no | - | medium | §4.1 [APA] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 [APA] |
| Raise time | 8 s | - | ESTIMATE | §4.1 [APA] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 [APA] |

**Mounted on:** Victor III (Project 671RTM).

**Sources:** dossier 20 §4.1-4.2 [APA] [PAT-RU], §7 [SPR74] and §8.3; periscopi.toml (periscopi.pzng10m).

### PZNG-8 (zenitale e di navigazione)

*Periscopes · Soviet Union*

![PZNG-8 (zenitale e di navigazione)](../figure/unita/periscopio.pzng8_0.png)

The zenithal and navigation periscope of the Foxtrots, their second after the PK-8.5 attack periscope. Its optics are not known; for scale, wartime zenithal periscopes had 1.5× and 6× and looked straight up, with a bigger head than the commander's. In the game it is daylight only.

**In the game.** It is the periscope a Foxtrot uses to watch the sky, and its large head is easier to see than the attack one. The diesel boat must then recharge on the snorkel, which radar detects at 12-15 miles against 4-5 for a periscope.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 §4.2 [APA] |
| Elevation | -15° to +90.0° | - | ESTIMATE | §4.1 §4.2 [APA] |
| Rangefinder | graduated reticle | - | medium | §4.1 §4.2 [APA] |
| Viewing modes | day | - | medium | §4.1 §4.2 [APA] |
| ESM in the head | no | - | medium | §4.1 §4.2 [APA] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 §4.2 [APA] |
| Raise time | 8 s | - | ESTIMATE | §4.1 §4.2 [APA] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 §4.2 [APA] |

**Mounted on:** Foxtrot (Project 641).

**Sources:** dossier 20 §4.1-4.2 [APA] and §5 [RW-OBN]; periscopi.toml (periscopi.pzng8).

### PZNG-8M (zenitale e di navigazione)

*Periscopes · Soviet Union*

![PZNG-8M (zenitale e di navigazione)](../figure/unita/periscopio.pzng8m_0.png)

![PZNG-8M (zenitale e di navigazione)](../figure/unita/periscopio.pzng8m_1.png)

The PZNG-8M version of the zenithal and navigation periscope, fitted to the Kilos alongside the PK-8.5 attack periscope. Its optics are not published; in the game, compared with the Foxtrot's PZNG-8, it has a night intensifier.

**In the game.** At night a Kilo looks through the big periscope, so it exposes the more visible head. From the Soviet point of view a snorkel head is detected by radar at 12-15 miles, a periscope at 4-5: the best moment to find a Kilo is while it is charging its batteries.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 §4.2 [APA] |
| Elevation | -15° to +90.0° | - | ESTIMATE | §4.1 §4.2 [APA] |
| Rangefinder | graduated reticle | - | medium | §4.1 §4.2 [APA] |
| Viewing modes | day, image intensifier | - | ESTIMATE | §4.1 §4.2 [APA] |
| ESM in the head | no | - | medium | §4.1 §4.2 [APA] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 §4.2 [APA] |
| Raise time | 8 s | - | ESTIMATE | §4.1 §4.2 [APA] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 §4.2 [APA] |

**Mounted on:** Kilo (Project 877).

**Sources:** dossier 20 §4.1-4.2 [APA] and §5 [RW-OBN]; periscopi.toml (periscopi.pzng8m).

### PZNS-10 (universale, zenitale)

*Periscopes · Soviet Union*

![PZNS-10 (universale, zenitale)](../figure/unita/periscopio.pzns10_0.png)

![PZNS-10 (universale, zenitale)](../figure/unita/periscopio.pzns10_1.png)

The PZNS-10 descends from the first Soviet universal periscope, the PZNS that entered service in 1965 on second-generation boats, with a cooled intensifier in the night channel. The meaning of the designation is not certain: probably zenithal and navigation. It is fitted to the Charlie II, with the MT-70 TV system, and in the PZNS-10S version to the Oscar II as the commander's periscope.

**In the game.** It looks up to the zenith and has an intensifier at night: a Charlie II or Oscar at periscope depth also sees aircraft, even in darkness. The head is large: your periscope and radar can find it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 §4.2 [APA] [MM] |
| Elevation | -15° to +90.0° | - | ESTIMATE | §4.1 §4.2 [APA] [MM] |
| Rangefinder | graduated reticle | - | medium | §4.1 §4.2 [APA] [MM] |
| Viewing modes | day, image intensifier | - | medium | §4.1 §4.2 [APA] [MM] |
| ESM in the head | no | - | medium | §4.1 §4.2 [APA] [MM] |
| Radar cross-section (1 m exposed) | 1 m² | - | ESTIMATE | §4.1 §4.2 [APA] [MM] |
| Raise time | 8 s | - | ESTIMATE | §4.1 §4.2 [APA] [MM] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 §4.2 [APA] [MM] |

**Mounted on:** Charlie II (Project 670M), Oscar II (Project 949A).

**Sources:** dossier 20 §4.1-4.2 [APA] [MM] [RW-949]; periscopi.toml (periscopi.pzns10).

### PK-8,5 (d'attacco)

*Periscopes · Soviet Union*

![PK-8,5 (d'attacco)](../figure/unita/periscopio.pk85_0.png)

The PK-8.5 is the commander's, that is attack, periscope of the Soviet Kilo and Foxtrot diesel submarines, paired with the PZNG-8 zenithal and navigation periscope. Its optics are not published; in the game it has a slim head and two magnifications, daylight only. Like other Soviet periscopes it measures range with a graduated reticle, not with a split image.

**In the game.** A slim head, little feather: a Kilo lying in wait is hard to see when it looks. In the game this periscope is blind at night, and the Kilo looks through the PZNG-8M, which has an intensifier.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Magnifications (field) | 1.5× (40°), 6.0× (10°) | - | ESTIMATE | §4.1 [APA] [KP] |
| Elevation | -10° to +45.0° | - | ESTIMATE | §4.1 [APA] [KP] |
| Rangefinder | graduated reticle | - | medium | §4.1 [APA] [KP] |
| Viewing modes | day | - | medium | §4.1 [APA] [KP] |
| ESM in the head | no | - | medium | §4.1 [APA] [KP] |
| Radar cross-section (1 m exposed) | 0.2 m² | - | ESTIMATE | §4.1 [APA] [KP] |
| Raise time | 6 s | - | ESTIMATE | §4.1 [APA] [KP] |
| Damage speed | 15 kn | - | ESTIMATE | §4.1 [APA] [KP] |

**Mounted on:** Kilo (Project 877), Foxtrot (Project 641).

**Sources:** dossier 20 §4.1-4.3 [APA] [KP]; periscopi.toml (periscopi.pk85).
<!-- fine: unita_sensori -->
