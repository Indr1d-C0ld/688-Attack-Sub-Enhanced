# 13. Aircraft and helicopters

The entries for the simulation's antisubmarine aircraft, from the game's Encyclopedia.

<!-- generato: unita_aerei -->
### Be-12 Mail

*Aircraft · Soviet Union*

![Be-12 Mail](../figure/unita/aereo.be12_0.png)

![Be-12 Mail](../figure/unita/aereo.be12_1.png)

Beriev's gull-winged amphibian is the Soviet near-zone hunter, from the Barents Sea to the Sea of Okhotsk and the Mediterranean: 450 km/h cruise, a 500 km tactical radius with 3 hours on station and up to 80 sonobuoys. It relied heavily on the magnetometer, hand-flown at 70-100 m altitude and 300-320 km/h: between 1968 and 1982 up to 30% of detections came from MAD, though with almost no classification. Buoys were laid from 500 m: a checkerboard field of 60-70 buoys covered 5,000 km² with a probability of 0.5-0.6, while MAD alone over 2,500 km² gave just 0.01-0.02. Once it had a contact it chased it with barriers laid ahead of the target's course and dropped the torpedo right on the buoy that responded, because omnidirectional buoys gave positions that were too inaccurate. The 1976 Be-12N added the RGB-2 directional buoy and a data link with ships and helicopters; it always flew in pairs, and in 1989 the Be-12s of all fleets made 29 detections.

**In the game.** It comes in pairs and searches low with the magnetometer: at depth the strip in which it can find you narrows. Its buoys hear only a few km out and are useless above sea state 3, so in rough seas it is nearly deaf; after a contact it lays barriers ahead of your course, so change course sharply. It lands on the water only in calm seas, up to sea state 3.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 30.2 m | - | medium | extracted/navi/be12/RAPPORTO.md |
| Span | 29.8 m | - | medium | extracted/navi/be12/RAPPORTO.md |
| Maximum speed | 245 kn | - | medium | extracted/navi/be12/RAPPORTO.md |
| Radar | Initsiativa-2B | - | high | asw_aereo.toml: §3.3 §6.6 [ART-Be12] [ART-Be12N] |
| Search altitude | 85 m | - | high | asw_aereo.toml: §3.3 §6.6 [ART-Be12] [ART-Be12N] |
| Time on station (base) | 5.5 h | - | high | asw_aereo.toml: §3.3 §6.6 [ART-Be12] [ART-Be12N] |

**Sensors:** Initsiativa-2B.

**Buoys:** RGB-NM “Chinara”.

**Weapons:** AT-1M.

**Markers:** OMAB-25-12D/-8N.

**Sources:** dossier 17 §3.3 [ART-Be12] [ART-Be12N]; dossier 17 §4.2; dossier 17 §5.6; dossier 17 §6.3 and §6.6; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.be12].

![Beriev Be-12 Chayka 25 yellow (10071687574).jpg](../figure/foto/aereo.be12_0.jpg)

*Photo: [Beriev Be-12 Chayka 25 yellow (10071687574).jpg](https://commons.wikimedia.org/wiki/File:Beriev_Be-12_Chayka_25_yellow_(10071687574).jpg), Alan Wilson, CC BY-SA 2.0.*

### Hkp 4 (Vertol 107)

*Helicopters · Sweden*

The Hkp 4 is the Boeing Vertol 107-II of the Swedish Air Force and Navy; the naval Hkp 4B has flown since 1973, followed by the 4C. It has two three-bladed tandem rotors of 15.24 meters and reaches 137 knots; it operates from shore bases and from destroyers. For submarine hunting it lowers the HS-73 dipping sonar, credited by the sources with a range of 5.6 km, and it has a nose radar. It carries two Tp 42 400 mm lightweight torpedoes, in the Tp 422 helicopter version, which is dropped without a parachute, or up to six Sjunkbomb 51 depth charges, considered weak. Open sources on this helicopter are few and of low confidence.

**In the game.** In the game it lays no sonobuoys: it reaches the spot, hovers at 15 meters, lowers the HS-73 to 100 meters, listens for one to two minutes and pings at 10 kHz three or four times, once every 8 seconds. If it does not find you it jumps about 5.6 km, or 3.7 km when it is chasing you, and during the jump you hear the two rotors, a line at about 13 Hz. In the game the Tp 42 acquires at 500 meters active and 800 passive, dives to 200 meters and works even in only 15 meters of water: shallow water does not save you. It also flies at night and up to sea state 5, and they usually come in pairs, one with torpedoes and one with depth charges.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 13.7 m | - | medium | extracted/navi/hkp4/RAPPORTO.md |
| Span | 15.2 m | - | medium | extracted/navi/hkp4/RAPPORTO.md |
| Maximum speed | 137 kn | - | medium | extracted/navi/hkp4/RAPPORTO.md |
| Radar | — | - | low | asw_aereo.toml: 35 [AEROSEUM-HKP4] [AVROSYS-HKP4] |
| Search altitude | 50 m | - | low | asw_aereo.toml: 35 [AEROSEUM-HKP4] [AVROSYS-HKP4] |
| Time on station (base) | 2.5 h | - | low | asw_aereo.toml: 35 [AEROSEUM-HKP4] [AVROSYS-HKP4] |
| Dipping sonar | HS-73 | - | low | asw_aereo.toml: 35 [AEROSEUM-HKP4] [AVROSYS-HKP4] |

**Weapons:** Tp 42 (Tp 422).

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 35 §1, §2, §3 and §5 [AEROSEUM-HKP4] [AVROSYS-HKP4]; extracted/navi/hkp4/RAPPORTO.md; data/motore/asw_aereo.toml [mezzi.hkp4] [sonar_immersione.hs73]; acustica.toml (sensori.hs73, emissioni.hs73, transitori.elicottero_hkp4); siluri.toml [siluri.tp42].

![Hkp 4B 01.jpg](../figure/foto/elicottero.hkp4_0.jpg)

*Photo: [Hkp 4B 01.jpg](https://commons.wikimedia.org/wiki/File%3AHkp_4B_01.jpg), Towpilot, CC BY-SA 3.0.*

### Il-38 May

*Aircraft · Soviet Union*

![Il-38 May](../figure/unita/aereo.il38_0.png)

![Il-38 May](../figure/unita/aereo.il38_1.png)

The long-range ASW patrol aircraft of Soviet Naval Aviation, with the “Berkut-38” system and the “Wet Eye” search radar under the fuselage. The requirement called for a 2,200 km radius with at least 3 hours on station; between 1969 and 1981 it flew more than 4,000 sorties, averaging about 6 hours each, and detected 172 foreign submarines. The typical load is 144 RGB-1 omnidirectional sonobuoys, 10 RGB-2 directional sonobuoys, 10 bombs and 2 torpedoes; the magnetometer is used at 100 m altitude by day and 200 m by night, with the aircraft hand-flown. It did not listen at long range like the P-3C: it laid a barrier of RGB-1s and, when a buoy crossed its detection threshold 1-4 km from the boat, the computer worked out course and speed and called for a precision barrier of RGB-2s. A Soviet evaluation center rated it 8 to 10 times less effective at search than the P-3C; its regiments were based at Severomorsk in the North and at Nikolayevka in the Pacific.

**In the game.** It gives itself away with the Berkut radar, switched on in short but frequent bursts before laying buoys and to aim; a series of splashes at regular intervals means it is laying a barrier. Its buoys hear only a few km: a slow, quiet boat away from the barrier often slips past unnoticed, and going deep narrows the strip in which the magnetometer can find it. Up to sea state 5, buoys and MAD work well; from sea state 6 they perform worse.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 39.6 m | - | medium | extracted/navi/il38/RAPPORTO.md |
| Span | 37.4 m | - | medium | extracted/navi/il38/RAPPORTO.md |
| Maximum speed | 351 kn | 330 kn | medium | dossier 01 §5.6 [RWIl38] |
| Radar | Wet Eye | - | high | asw_aereo.toml: §3.4 §6.6 [ART-Il38] [RW-Il38] |
| Search altitude | 1,000 m | - | high | asw_aereo.toml: §3.4 §6.6 [ART-Il38] [RW-Il38] |
| Time on station (base) | 10.3 h | - | high | asw_aereo.toml: §6.8 (7 h at 1000 km, 3 h at 2200 km) |

**Sensors:** Wet Eye.

**Buoys:** RGB-1, RGB-2.

**Weapons:** AT-2M.

**Markers:** OMAB-25-12D/-8N.

**Sources:** dossier 17 §3.4 [ART-Il38] [RW-Il38]; dossier 17 §1 (Il-38 load); dossier 17 §6.3 and §6.6; dossier 17 §8.2-8.3; dossier 11 §1.4 [MPWETEYE]; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.il38].

![Air-to-air right underside view of the Soviet I1-38 May aircraft. (SUBSTANDARD) - DPLA - d20ef6e5055d46d43429a51deee0cb0a.jpeg](../figure/foto/aereo.il38_0.jpg)

*Photo: [Air-to-air right underside view of the Soviet I1-38 May aircraft. (SUBSTANDARD) - DPLA - d20ef6e5055d46d43429a51deee0cb0a.jpeg](https://commons.wikimedia.org/wiki/File:Air-to-air_right_underside_view_of_the_Soviet_I1-38_May_aircraft._(SUBSTANDARD)_-_DPLA_-_d20ef6e5055d46d43429a51deee0cb0a.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![Ilyushin Il-38 from below Apr 1987.JPEG](../figure/foto/aereo.il38_1.jpg)

*Photo: [Ilyushin Il-38 from below Apr 1987.JPEG](https://commons.wikimedia.org/wiki/File:Ilyushin_Il-38_from_below_Apr_1987.JPEG), USN, pubblico dominio.*

![Ilyushin Il-38 side view 1986.JPEG](../figure/foto/aereo.il38_2.jpg)

*Photo: [Ilyushin Il-38 side view 1986.JPEG](https://commons.wikimedia.org/wiki/File:Ilyushin_Il-38_side_view_1986.JPEG), Unknown author, pubblico dominio.*

### Ka-25PL Hormone-A

*Helicopters · Soviet Union*

![Ka-25PL Hormone-A](../figure/unita/elicottero.ka25_0.png)

![Ka-25PL Hormone-A](../figure/unita/elicottero.ka25_1.png)

The shipborne ASW helicopter that preceded the Ka-27, with Kamov's coaxial rotors and the “Baikal” system; in 1985-1991 it remains aboard the Kresta IIs, the Karas, Moskva and Leningrad and, in part, Kiev and Minsk, with a 200 km radius and about 2 hours of flight. The VGS-2 “Oka” dipping sonar is lowered on a 125 m cable: according to the CIA it found a submarine at over 5.5 km in active mode but only out to 2.3 km in passive, and it was judged unusable at night and in bad weather. The Initsiativa-2K radar, whose NATO reporting name is uncertain, sees large ships out to 220 km and a periscope at 10-20 km. It carries either 36 RGB-NM passive sonobuoys or its weapon (the AT-1M torpedo, later the APR-2, or depth charges), plus 3 radar-beacon buoys and 4 markers. That is why they worked in pairs: the search helicopter marked the spot with a radar-beacon buoy and the attack helicopter homed on it by radar.

**In the game.** It comes in pairs: one searches and marks the spot, the other comes in to drop, so the first to find you is not the one that strikes. Its dipping cycle is slower than the Ka-27's and it does not dip at night; its radar is on in flight and almost off in the hover, and spots a raised periscope at 10-20 km. It flies normally up to sea state 4, with difficulty at sea state 5, and from sea state 6 or in thunderstorms it stays on deck.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 9.8 m | - | medium | extracted/navi/ka25/RAPPORTO.md |
| Span | 15.7 m | - | medium | extracted/navi/ka25/RAPPORTO.md |
| Maximum speed | 119 kn | in the 1989 game: 105 kn | high | dossier 01 §5.1 [RWKa25] |
| Radar | Initsiativa-2K «Short Horn» | - | medium | asw_aereo.toml: §3.1 [RW-Ka25] [AW-Ka25] [ART-Ka27] |
| Search altitude | 150 m | - | medium | asw_aereo.toml: §3.1 [RW-Ka25] [AW-Ka25] [ART-Ka27] |
| Time on station (base) | 1.3 h | - | medium | asw_aereo.toml: §3.1 [RW-Ka25] [AW-Ka25] [ART-Ka27] |
| Dipping sonar | VGS-2 «Oka» | - | medium | asw_aereo.toml: §3.1 [RW-Ka25] [AW-Ka25] [ART-Ka27] |

**Sensors:** Initsiativa-2K “Short Horn”, VGS-2 “Oka”.

**Buoys:** RGB-NM “Chinara”, RLB “Poplavok-1A” (radar beacon).

**Markers:** OMAB-25-12D/-8N.

**Weapons:** AT-1M.

**Sources:** dossier 17 §3.1 [RW-Ka25] [AW-Ka25] [CIA72] [AI79]; dossier 17 §1 (Ka-25) [CIA-REG86]; dossier 17 §4.2 (RLB); dossier 17 §6.5; dossier 17 §8.2; dossier 11 §1.4 [RWKA25]; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.ka25].

![Ka-2583.jpg](../figure/foto/elicottero.ka25_0.jpg)

*Photo: [Ka-2583.jpg](https://commons.wikimedia.org/wiki/File:Ka-2583.jpg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![Soviet Ka-25 Hormone-C helicopter.JPEG](../figure/foto/elicottero.ka25_1.jpg)

*Photo: [Soviet Ka-25 Hormone-C helicopter.JPEG](https://commons.wikimedia.org/wiki/File:Soviet_Ka-25_Hormone-C_helicopter.JPEG), SK3 Bob Marsh, pubblico dominio.*

![Ka-25 Kiev2.jpg](../figure/foto/elicottero.ka25_2.jpg)

*Photo: [Ka-25 Kiev2.jpg](https://commons.wikimedia.org/wiki/File:Ka-25_Kiev2.jpg), Аимаина хикари, CC0.*

![Ka-25 Kiev1.jpg](../figure/foto/elicottero.ka25_3.jpg)

*Photo: [Ka-25 Kiev1.jpg](https://commons.wikimedia.org/wiki/File:Ka-25_Kiev1.jpg), Аимаина хикари, CC0.*

### Ka-27PL Helix-A

*Helicopters · Soviet Union*

![Ka-27PL Helix-A](../figure/unita/elicottero.ka27_0.png)

![Ka-27PL Helix-A](../figure/unita/elicottero.ka27_1.png)

The Soviet Navy's shipborne anti-submarine helicopter from 1981, with Kamov's typical coaxial rotors: no tail rotor, hence a minimal footprint on deck. The “Osminog” system includes the VGS-3 dipping sonar, which can be lowered to 150 meters, 36 sonobuoys, the Initsiativa radar and a towed magnetometer. In a 1977 trial the sonar detected a diesel submarine at 8 km in passive listening; its active ping, however, was rarely used, because it gave the helicopter away.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 11.3 m | - | medium | extracted/navi/ka27/RAPPORTO.md |
| Span | 15.9 m | - | medium | extracted/navi/ka27/RAPPORTO.md |
| Maximum speed | 157 kn | 120 kn | medium | dossier 01 §5.2 [RWKa27] |
| Radar | Initsiativa-2KM | - | medium | asw_aereo.toml: §3.2 §6.5 [ART-Ka27] [RW-Ka27] |
| Search altitude | 100 m | - | medium | asw_aereo.toml: §3.2 §6.5 [ART-Ka27] [RW-Ka27] |
| Time on station (base) | 2 h | - | medium | asw_aereo.toml: §6.8 (1.5 h at 100 km, 1 h at 200 km) |
| Dipping sonar | VGS-3 «Ros'-V» | - | medium | asw_aereo.toml: §3.2 §6.5 [ART-Ka27] [RW-Ka27] |

**Sensors:** Initsiativa-2KM, VGS-3 “Ros'-V”.

**Buoys:** RGB-NM-1 “Zheton”.

**Markers:** OMAB-25-12D/-8N.

**Weapons:** APR-2 Yastreb-M.

**Sources:** dossier 17 §3.2 [ART-Ka27] [RW-Ka27].

![A Russian Helix KA-27.jpg](../figure/foto/elicottero.ka27_0.jpg)

*Photo: [A Russian Helix KA-27.jpg](https://commons.wikimedia.org/wiki/File:A_Russian_Helix_KA-27.jpg), Jason R. Zalasky, U.S. Navy, pubblico dominio.*

### Lynx HAS.3

*Helicopters · United Kingdom*

The Westland Lynx HAS.2 and HAS.3 is the Royal Navy's frigate helicopter of the 1980s: the Type 22s carry two. It takes over the Wasp's role under the MATCH concept: the ship detects the submarine with its sonar and directs the helicopter, which carries the weapon to the spot. British Lynxes have neither dipping sonar nor sonobuoys; they have the Seaspray radar in the nose, the magnetometer to pinpoint the contact before the attack and, from the HAS.3 on, the “Orange Crop” ESM. Against submarines they carry two torpedoes, Mk 46 or Stingray, or two depth charges; against ships, four Sea Skua missiles. In 1989 the Royal Navy has just under eighty, many of them HAS.2s converted to HAS.3 standard with Gem 42 engines.

**In the game.** It does not search for you on its own: it waits for its frigate's contact, flies over it and searches for you with the magnetometer in low passes; then it drops the Stingray. On ESM its Seaspray shows as an I-band helicopter radar, switched on at intervals like the SH-60B's: if you hear it, the Lynx is airborne and the Type 22 already has you. Below the layer and far from the ship the MAD will not find you: the danger is staying close and shallow. Speed and endurance figures for the HAS.3 are not published: the game uses a 125-knot cruise, an estimate.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 13.2 m | - | medium | extracted/navi/lynx/RAPPORTO.md |
| Span | 12.8 m | - | medium | extracted/navi/lynx/RAPPORTO.md |
| Maximum speed | 125 kn | - | medium | extracted/navi/lynx/RAPPORTO.md |
| Radar | Seaspray Mk 1 | - | medium | asw_aereo.toml: 38 [WP-LYNX] [NAVYLOOKOUT] [REVELL-HAS3] |
| Search altitude | 152.4 m | - | medium | asw_aereo.toml: 38 [WP-LYNX] [NAVYLOOKOUT] [REVELL-HAS3] |
| Time on station (base) | 2 h | - | medium | asw_aereo.toml: 38 [WP-LYNX] [NAVYLOOKOUT] [REVELL-HAS3] |

**Sensors:** Seaspray Mk 1.

**Weapons:** Sting Ray Mod 0, Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 38 §1, §2 and §4 [Wikipedia Westland Lynx] [Navy Lookout] [Revell HAS.3 kit sheet]; extracted/navi/lynx/RAPPORTO.md; classi.toml [lynx]; emettitori.toml (radar.seaspray, intermittente.lynx).

![SeaLynxHAS3 CV-59 1988.jpeg](../figure/foto/elicottero.lynx_0.jpg)

*Photo: [SeaLynxHAS3 CV-59 1988.jpeg](https://commons.wikimedia.org/wiki/File%3ASeaLynxHAS3_CV-59_1988.jpeg), PH1 Caffaro, USN, pubblico dominio.*

### P-3C Orion

*Aircraft · United States*

![P-3C Orion](../figure/unita/aereo.p3c_0.png)

![P-3C Orion](../figure/unita/aereo.p3c_1.png)

The maritime patrol aircraft of the US Navy and its allies, derived from the Electra airliner. In 1989 it flies in the Update II and III versions, with the APS-115 radar, the ASQ-81 magnetometer in the tail and up to 87 sonobuoys. A mission lasts about 9 hours, up to 13 with one engine shut down; 500 miles out it stays on station for about 5 hours. In the GIUK gap, together with the submarines, it kept Soviet boats under watch with continuous 4-hour shifts on station.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 35.6 m | - | medium | extracted/navi/p3c/RAPPORTO.md |
| Span | 30.4 m | - | medium | extracted/navi/p3c/RAPPORTO.md |
| Maximum speed | 411 kn | in the 1989 game: 330 kn | high | dossier 01 §5.5 [FASP3] |
| Radar | AN/APS-115 | - | medium | asw_aereo.toml: §2.4 §6.2 [FASP3] [HARP3] [HOLLER] |
| Search altitude | 457.2 m | - | medium | asw_aereo.toml: §2.4 §6.2 [FASP3] [HARP3] [HOLLER] |
| Time on station (base) | 8.1 h | - | medium | asw_aereo.toml: §6.8 [CALC] on [FASP3] |

**Sensors:** AN/APS-115.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-41B (LOFAR), AN/SSQ-77A (VLAD), AN/SSQ-62B (DICASS), AN/SSQ-36 (bathythermograph), AN/SSQ-57A (calibrated).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame), Mk 58 (two candles), Mk 84 SUS (sound signal).

**Sources:** dossier 17 §2.4 [FASP3] [HARP3] [AGC13H] [HOLLER]; dossier 11 §1.4 [WPAPS].

![Orion.usnavy.750pix.jpg](../figure/foto/aereo.p3c_0.jpg)

*Photo: [Orion.usnavy.750pix.jpg](https://commons.wikimedia.org/wiki/File:Orion.usnavy.750pix.jpg), SGT. GARY COPPAGE, pubblico dominio.*

![US Navy 030130-N-0226M-001 A P-3C Orion patrol aircraft takes off from Naval Air Station North Island.jpg](../figure/foto/aereo.p3c_1.jpg)

*Photo: [US Navy 030130-N-0226M-001 A P-3C Orion patrol aircraft takes off from Naval Air Station North Island.jpg](https://commons.wikimedia.org/wiki/File:US_Navy_030130-N-0226M-001_A_P-3C_Orion_patrol_aircraft_takes_off_from_Naval_Air_Station_North_Island.jpg), U.S. Navy photo by Senior Chief Photographer’s Mate Mahlon K. Miller, pubblico dominio.*

![A left side view of a P-3 Orion aircraft in-flight during exercise Gallant Eagle '88 - DPLA - 734a0e2a703aba9df74a1dc291550d8a.jpeg](../figure/foto/aereo.p3c_2.jpg)

*Photo: [A left side view of a P-3 Orion aircraft in-flight during exercise Gallant Eagle '88 - DPLA - 734a0e2a703aba9df74a1dc291550d8a.jpeg](https://commons.wikimedia.org/wiki/File:A_left_side_view_of_a_P-3_Orion_aircraft_in-flight_during_exercise_Gallant_Eagle_'88_-_DPLA_-_734a0e2a703aba9df74a1dc291550d8a.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![P-3C VP-44 in flight over New England 1980s.JPEG](../figure/foto/aereo.p3c_3.jpg)

*Photo: [P-3C VP-44 in flight over New England 1980s.JPEG](https://commons.wikimedia.org/wiki/File:P-3C_VP-44_in_flight_over_New_England_1980s.JPEG), USN, Public domain.*

### S-3A Viking

*Aircraft · United States*

![S-3A Viking](../figure/unita/aereo.s3a_0.png)

![S-3A Viking](../figure/unita/aereo.s3a_1.png)

The Viking is the twin-jet ASW aircraft of US carriers: each embarks a squadron of 8-10, responsible for the middle and outer zones around the group, while helicopters hold the inner zone. The S-3A carries the APS-116 radar, a FLIR, the ALR-47 ESM, the ASQ-81 magnetometer on a retractable boom, 60 sonobuoy chutes and 4 Mk 46 torpedoes, as well as mines and the B57 nuclear bomb. It transits at high altitude at about 345 knots and stays on station about 5 hours without refueling, with a crew of four. In practice a sortie lasted one deck cycle, about 2 hours: the radar made one or two sweeps and then went silent, and a field of 12 DIFARs was laid with hydrophone depths alternating between 90 and 200 feet, above and below the layer. In 1989 it is the Viking of the Pacific carriers; the Atlantic carriers are switching to the S-3B.

**In the game.** It arrives fast and from far away on a contact already reported: the telltales are the splashes of a string of sonobuoys and, on ESM, a radar that makes a couple of sweeps and goes silent; an almost continuous hum means periscope mode, and then the periscope must come down. Its field listens above and below the layer, so changing depth is not enough: better to open the range slowly. It has no propellers and sonar can barely hear it; operating from the carrier it flies poorly in sea state 6 and not at all in sea state 7 or in thunderstorms.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 16.3 m | - | medium | extracted/navi/s3a/RAPPORTO.md |
| Span | 20.9 m | - | medium | extracted/navi/s3a/RAPPORTO.md |
| Maximum speed | 350 kn | - | medium | extracted/navi/s3a/RAPPORTO.md |
| Radar | AN/APS-116 | - | medium | asw_aereo.toml: §2.5 [WPS3] [TWZS3] [USNIS3] |
| Search altitude | 457.2 m | - | medium | asw_aereo.toml: §2.5 [WPS3] [TWZS3] [USNIS3] |
| Time on station (base) | 5 h | - | medium | asw_aereo.toml: §2.5 [WPS3] [TWZS3] [USNIS3] |

**Sensors:** AN/APS-116.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-41B (LOFAR), AN/SSQ-62B (DICASS), AN/SSQ-36 (bathythermograph), AN/SSQ-57A (calibrated).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame), Mk 58 (two candles), Mk 84 SUS (sound signal).

**Sources:** dossier 17 §2.5 [WPS3] [TWZS3] [USNIS3]; dossier 17 §1 (S-3 in 1989) [FASS3]; dossier 17 §5.3; dossier 17 §8.2-8.3; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.s3a].

![S-3A Viking of VS-33 in flight 1985.JPEG](../figure/foto/aereo.s3a_0.jpg)

*Photo: [S-3A Viking of VS-33 in flight 1985.JPEG](https://commons.wikimedia.org/wiki/File:S-3A_Viking_of_VS-33_in_flight_1985.JPEG), USN, pubblico dominio.*

![Lockheed S-3A Viking of VS-31 in flight over the Mediterranean Sea on 21 May 1983 (6417630).jpg](../figure/foto/aereo.s3a_1.jpg)

*Photo: [Lockheed S-3A Viking of VS-31 in flight over the Mediterranean Sea on 21 May 1983 (6417630).jpg](https://commons.wikimedia.org/wiki/File:Lockheed_S-3A_Viking_of_VS-31_in_flight_over_the_Mediterranean_Sea_on_21_May_1983_(6417630).jpg), U.S. Navy, pubblico dominio.*

### S-3B Viking

*Aircraft · United States*

![S-3B Viking](../figure/unita/aereo.s3b_0.png)

![S-3B Viking](../figure/unita/aereo.s3b_1.png)

The upgraded Viking, operational from July 1988 with squadron VS-30: East Coast S-3As are converted between 1987 and 1991, West Coast ones only in 1992-94. The sensors change: APS-137 ISAR radar, ALR-76 ESM, ARR-78 sonobuoy receiver and AN/UYS-1 processor, plus the Harpoon missile. The APS-137 has a periscope mode in which the antenna turns at 300 rpm with 2,000 pulses per second, a 2.4° beam and one-foot resolution. The airframe, the 60 sonobuoy chutes, the 4 Mk 46s and the roughly 5 hours on station are unchanged from the S-3A: in 1989 it is the Viking of the Atlantic carriers.

**In the game.** Its periscope mode sounds on ESM like an almost continuous hum, modulated 5 times a second: it is the signature of the periscope hunter, and a boat that keeps its periscope up gets seen. In the game its crew is more experienced than the S-3A's, with fewer errors in laying buoys; for the rest, sea-state limits included, the S-3A entry applies.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 16.3 m | - | medium | extracted/navi/s3b/RAPPORTO.md |
| Span | 20.9 m | - | medium | extracted/navi/s3b/RAPPORTO.md |
| Maximum speed | 350 kn | - | medium | extracted/navi/s3b/RAPPORTO.md |
| Radar | AN/APS-137 ISAR | - | medium | asw_aereo.toml: §2.5 [FASS3] [TWZS3] |
| Search altitude | 457.2 m | - | medium | asw_aereo.toml: §2.5 [FASS3] [TWZS3] |
| Time on station (base) | 5 h | - | medium | asw_aereo.toml: §2.5 [FASS3] [TWZS3] |

**Sensors:** AN/APS-137 ISAR.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-41B (LOFAR), AN/SSQ-77A (VLAD), AN/SSQ-62B (DICASS), AN/SSQ-36 (bathythermograph), AN/SSQ-57A (calibrated).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame), Mk 58 (two candles), Mk 84 SUS (sound signal).

**Sources:** dossier 17 §2.5 [FASS3] [TWZS3]; dossier 17 §1 (S-3B from 1988) [FASS3] [WPS3]; dossier 17 §8.2; dossier 11 §1.4 [APL97]; data/motore/asw_aereo.toml [mezzi.s3b].

![S-3A Viking of VS-33 in flight 1985.JPEG](../figure/foto/aereo.s3b_0.jpg)

*Photo: [S-3A Viking of VS-33 in flight 1985.JPEG](https://commons.wikimedia.org/wiki/File:S-3A_Viking_of_VS-33_in_flight_1985.JPEG), USN, pubblico dominio.*

![Lockheed S-3A Viking of VS-31 in flight over the Mediterranean Sea on 21 May 1983 (6417630).jpg](../figure/foto/aereo.s3b_1.jpg)

*Photo: [Lockheed S-3A Viking of VS-31 in flight over the Mediterranean Sea on 21 May 1983 (6417630).jpg](https://commons.wikimedia.org/wiki/File:Lockheed_S-3A_Viking_of_VS-31_in_flight_over_the_Mediterranean_Sea_on_21_May_1983_(6417630).jpg), U.S. Navy, pubblico dominio.*

### SH-2F Seasprite (LAMPS I)

*Helicopters · United States*

The Kaman SH-2F Seasprite is the LAMPS Mk I helicopter, a “remote sensor” for the escorts: it flies from Knox frigates and, before LAMPS III arrived, also from Kidds, Spruances and the early Perrys. It has no dipping sonar: it carries about 15 sonobuoys, passive SSQ-41s and range-only active SSQ-47s, the LN-66HP surface radar and the towed ASQ-81 magnetometer, while its two external pylons hold two Mk 46s, or one Mk 46 and a fuel tank. The helicopter does not process the buoy audio: it passes it to the ship over the AN/ASK-22 data link, and the ship sends the results back. The sources give it about 120 knots cruising, 140 maximum and 3.5-4.5 hours of endurance. It is a “reactive” asset: it waits until the ship already has a contact, lays a buoy field down the bearing and refines the position with MAD before dropping the Mk 46.

**In the game.** In the game it has no radar your ESM can hear, so it arrives silently, and it takes off from the Knox only up to sea state 4. It carries 9 SSQ-41B buoys, 5 SSQ-47Bs and a bathythermograph: with the omnidirectional buoys alone it only knows you are near, and the error drops below 2 miles when two buoys hear you at once. Then it lays a square of SSQ-47Bs, with corners 970 meters from the center, pinging at 16 kHz every 10 seconds: with three ranges it fixes you and passes low with the MAD, at about 45 meters, before the Mk 46. When you hear those pings, get out of the square, because the buoy ranges you only within 1.5 km; and remember that it stays on station about two and a half hours, minus one hour for every 50 miles from the ship.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 16 m | - | medium | extracted/navi/sh2f/RAPPORTO.md |
| Span | 13.4 m | - | medium | extracted/navi/sh2f/RAPPORTO.md |
| Maximum speed | 120 kn | - | medium | extracted/navi/sh2f/RAPPORTO.md |
| Radar | — | - | medium | asw_aereo.toml: §2.1b [FASSH2] [GSSH2] [ACSH2F] |
| Search altitude | 304.8 m | - | medium | asw_aereo.toml: §2.1b [FASSH2] [GSSH2] [ACSH2F] |
| Time on station (base) | 2.5 h | - | medium | asw_aereo.toml: §2.1b (endurance 3.5-4.5 h in the sources, ESTIMATE) |

**Buoys:** AN/SSQ-41B (LOFAR), AN/SSQ-47B (active ranging), AN/SSQ-36 (bathythermograph).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 37 §1 and §2 [HOLLER]; dossier 17 §2.1b [FASSH2] [GSSH2] [ACSH2F]; extracted/navi/sh2f/RAPPORTO.md; data/motore/asw_aereo.toml [mezzi.sh2f]; acustica.toml (emissioni.ssq47b); engine/missioni/src/missione_antisom_navi.cpp (elicottero_di).

![Kaman SH-2F Seasprite of HSL-33 in flight on 18 April 1988 (6430152).jpg](../figure/foto/elicottero.sh2f_0.jpg)

*Photo: [Kaman SH-2F Seasprite of HSL-33 in flight on 18 April 1988 (6430152).jpg](https://commons.wikimedia.org/wiki/File%3AKaman_SH-2F_Seasprite_of_HSL-33_in_flight_on_18_April_1988_%286430152%29.jpg), PH2 Harnar, U.S. Navy, pubblico dominio.*

### SH-3H Sea King

*Helicopters · United States*

![SH-3H Sea King](../figure/unita/elicottero.sh3h_0.png)

![SH-3H Sea King](../figure/unita/elicottero.sh3h_1.png)

In 1989 Sikorsky's Sea King is the ASW helicopter of US carriers: a squadron of 6 per ship, with 2 aircraft always in the inner zone, 10-15 miles ahead of the group and on its flanks. Its main sensor is the AQS-13B dipping sonar, active on three frequencies around 10 kHz with at least 211 dB at high power, but also usable passive and as an underwater telephone; it also has a magnetometer, 12 sonobuoy chutes and 2 Mk 46 torpedoes or the B57 nuclear bomb. The official profile calls for a hover at 40 feet with 15 minutes of active transmission, then a 10-mile jump and another dip, six times, in just under three and a half hours of flight. It performs best within 3,000 yards of the submarine, and when chasing a contact the cycle drops to 4-6 minutes. At 40 °C it cannot hold a hover and cannot dip, and even at normal temperatures its weight limits it to 3 dips instead of 6.

**In the game.** Its cycle is recognizable: the transducer's splash, 1-3 minutes of silence, a ping every 6-10 seconds, then silence again and another splash 5-10 miles further on. The ping is heard at about 27 km while the echo finds you only at 3-4 km: there is time to take the bearing and slip away during the jump. In sea states 4-5 it works poorly; with waves over 10 feet or from sea state 6 it cannot dip.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 16.7 m | - | medium | extracted/navi/sh3h/RAPPORTO.md |
| Span | 18.9 m | - | medium | extracted/navi/sh3h/RAPPORTO.md |
| Maximum speed | 122 kn | 114 kn | high | dossier 17 §1 and §2.2 [RUDZIS] |
| Radar | — | - | high | asw_aereo.toml: §2.2 §6.4 [RUDZIS] [MILAQS13B] |
| Search altitude | 45.7 m | - | high | asw_aereo.toml: §2.2 §6.4 [RUDZIS] [MILAQS13B] |
| Time on station (base) | 3 h | - | high | asw_aereo.toml: §6.8 [CALC] from [RUDZIS] |
| Dipping sonar | AN/AQS-13B | - | high | asw_aereo.toml: §2.2 §6.4 [RUDZIS] [MILAQS13B] |

**Sensors:** AN/AQS-13B.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-62B (DICASS), AN/SSQ-41B (LOFAR).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 17 §2.2 [RUDZIS] [MILAQS13B]; dossier 17 §5.3; dossier 17 §6.4 and §6.8; dossier 17 §8.3; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.sh3h].

![Sikorsky SH-3H Sea King of HS-17 in flight in 1990.jpeg](../figure/foto/elicottero.sh3h_0.jpg)

*Photo: [Sikorsky SH-3H Sea King of HS-17 in flight in 1990.jpeg](https://commons.wikimedia.org/wiki/File:Sikorsky_SH-3H_Sea_King_of_HS-17_in_flight_in_1990.jpeg), Don S. Montgomery, USN (Ret.), pubblico dominio.*

![SH-3H Sea King of HS-17 in flight over the Med in April 1986.jpeg](../figure/foto/elicottero.sh3h_1.jpg)

*Photo: [SH-3H Sea King of HS-17 in flight over the Med in April 1986.jpeg](https://commons.wikimedia.org/wiki/File:SH-3H_Sea_King_of_HS-17_in_flight_over_the_Med_in_April_1986.jpeg), PH2 Knepp, USN, pubblico dominio.*

### SH-60B Seahawk (LAMPS III)

*Helicopters · United States*

![SH-60B Seahawk (LAMPS III)](../figure/unita/elicottero.sh60b_0.png)

![SH-60B Seahawk (LAMPS III)](../figure/unita/elicottero.sh60b_1.png)

The LAMPS III helicopter of Perry frigates, Spruance and Kidd destroyers and Ticonderoga cruisers, one or two per ship, acts as a “remote sensor”: the ship detects the submarine at long range, in the second or third convergence zone, and the helicopter flies down the bearing to localize it, classify it and, if ordered, attack it. The Hawk Link data link relays buoy audio and radar and ESM data to the ship in real time, and the acoustic analysis is done aboard the ship. It has 25 sonobuoy launch tubes, the APS-124 radar, the ALQ-142 ESM, the ASQ-81 magnetometer towed at about 180 feet and 2 Mk 46 Mod 5 torpedoes; in 1989 it has no FLIR. It stays on station about 3 hours at 50 miles from the ship and one hour at 150; ahead of a carrier group it must sanitize a belt about 30 miles wide. In heavy seas the waves silence the buoys and break the radio link with the ship, and the helicopter is often diverted to surface surveillance.

**In the game.** If a frigate has heard you at long range, the helicopter hurries down the bearing, lays DIFAR and DICASS buoys around the datum, then makes a low pass with the magnetometer and drops a Mk 46. It has no dipping sonar: on ESM it is identified by its X-band radar, turning at up to 120 rpm. It flies normally up to sea state 4, at sea state 5 it is at the limit for deck landing, and from sea state 7 or in thunderstorms it stays on deck.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 19.8 m | - | medium | extracted/navi/sh60b/RAPPORTO.md |
| Span | 16.4 m | - | medium | extracted/navi/sh60b/RAPPORTO.md |
| Maximum speed | 146 kn | in the 1989 game: 125 kn | medium | dossier 01 §5.3 [WPSH60] |
| Radar | AN/APS-124 | - | medium | asw_aereo.toml: §2.1 [GAOALFS] [SIKS70B] [FASSH60] [NHHCSH60B] |
| Search altitude | 304.8 m | - | medium | asw_aereo.toml: §2.1 [GAOALFS] [SIKS70B] [FASSH60] [NHHCSH60B] |
| Time on station (base) | 4 h | - | medium | asw_aereo.toml: §6.8 [NHHCSH60B] [CALC] |

**Sensors:** AN/APS-124.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-62B (DICASS), AN/SSQ-41B (LOFAR), AN/SSQ-36 (bathythermograph).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 17 §2.1 [NAVSRC] [FASSH60] [GAOALFS] [SBIRMAD] [NHHCSH60B] [WPSH60]; dossier 17 §5.3 [SIKS70B]; dossier 17 §8.2; dossier 11 §1.4 [ARMSAPS124]; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.sh60b].

![A right side view of the Navy's first operational Mark III LAMPS (Light Airborne Multi-Purpose System) SH-60B Seahawk helicopter hovering over the flight d](../figure/foto/elicottero.sh60b_0.jpg)

*Photo: [A right side view of the Navy's first operational Mark III LAMPS (Light Airborne Multi-Purpose System) SH-60B Seahawk helicopter hovering over the flight d](https://commons.wikimedia.org/wiki/File:A_right_side_view_of_the_Navy%27s_first_operational_Mark_III_LAMPS_(Light_Airborne_Multi-Purpose_System)_SH-60B_Seahawk_helicopter_hovering_over_the_flight_deck_of_the_guided_missile_-_DPLA_-_addbbdbf36762014f926292090212754.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An SH-60B helicopter from Helicopter Light Anti-Submarine Squadron 42 conducts an in-flight helicopter refueling operation with the guided missile frigate](../figure/foto/elicottero.sh60b_1.jpg)

*Photo: [An SH-60B helicopter from Helicopter Light Anti-Submarine Squadron 42 conducts an in-flight helicopter refueling operation with the guided missile frigate](https://commons.wikimedia.org/wiki/File:An_SH-60B_helicopter_from_Helicopter_Light_Anti-Submarine_Squadron_42_conducts_an_in-flight_helicopter_refueling_operation_with_the_guided_missile_frigate_USS_HALYBURTON_(FFG_40)_du_-_DPLA_-_471f09ca4d65c63d2b69f450396aab0a.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An SH-60B Sea Hawk helicopter of Light Helicopter Squadron 38 (HSL-38) detachment assigned to the destroyer USS CONOLLY (DD-979) is shown in-flight just af](../figure/foto/elicottero.sh60b_2.jpg)

*Photo: [An SH-60B Sea Hawk helicopter of Light Helicopter Squadron 38 (HSL-38) detachment assigned to the destroyer USS CONOLLY (DD-979) is shown in-flight just af](https://commons.wikimedia.org/wiki/File:An_SH-60B_Sea_Hawk_helicopter_of_Light_Helicopter_Squadron_38_(HSL-38)_detachment_assigned_to_the_destroyer_USS_CONOLLY_(DD-979)_is_shown_in-flight_just_after_takeoff_from_the_ship_-_DPLA_-_1de2a5aef8c1a5b18229700972dcb87d.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![PH1(AC) Chuck Dutkiewicz ....A Light Helicopter Anti-submarine Squadron 43 (HSL-43) SH-60B Sea Hawk helicopter releases a sonobuoy from its dispenser while](../figure/foto/elicottero.sh60b_3.jpg)

*Photo: [PH1(AC) Chuck Dutkiewicz ....A Light Helicopter Anti-submarine Squadron 43 (HSL-43) SH-60B Sea Hawk helicopter releases a sonobuoy from its dispenser while](https://commons.wikimedia.org/wiki/File:PH1(AC)_Chuck_Dutkiewicz_....A_Light_Helicopter_Anti-submarine_Squadron_43_(HSL-43)_SH-60B_Sea_Hawk_helicopter_releases_a_sonobuoy_from_its_dispenser_while_taking_part_in_an_anti-su_-_DPLA_-_5ad37d8d881bb985fd931de583a047eb.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An air-to-air left front view of an SH-60B Seahawk light airborne multi-purpose system (LAMPS III) helicopter from Light Helicopter Anti-submarine Squadron](../figure/foto/elicottero.sh60b_4.jpg)

*Photo: [An air-to-air left front view of an SH-60B Seahawk light airborne multi-purpose system (LAMPS III) helicopter from Light Helicopter Anti-submarine Squadron](https://commons.wikimedia.org/wiki/File:An_air-to-air_left_front_view_of_an_SH-60B_Seahawk_light_airborne_multi-purpose_system_(LAMPS_III)_helicopter_from_Light_Helicopter_Anti-submarine_Squadron_(HSL-41)_-_DPLA_-_d99916165908b6c517b55ced32fb7fc8.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### SH-60F Ocean Hawk

*Helicopters · United States*

![SH-60F Ocean Hawk](../figure/unita/elicottero.sh60f_0.png)

![SH-60F Ocean Hawk](../figure/unita/elicottero.sh60f_1.png)

The SH-60 version for the carrier's inner zone: it carries the AQS-13F dipping sonar, with a 1,575-foot cable, a longer pulse, a faster reel and more power than the Sea King's AQS-13B. It dips the sonar from a hover at about 60 feet, has 6 free-fall sonobuoy tubes and a crew of 4; it has neither radar nor magnetometer, and drops Mk 46 torpedoes. It entered service on June 22, 1989, but only with the HS-10 training squadron: as an operational helicopter it is an anachronism in 1989.

**In the game.** It appears only in missions from 1990 onward; before that the carrier uses the SH-3H. It hunts like the Sea King, but lowers and recovers its sonar faster and takes the transducer down to about 440 m (ESTIMATE): hiding below the layer helps less. In sea states 4-5 it works poorly; with waves over 10 feet or from sea state 6 it cannot dip.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 19.8 m | - | medium | extracted/navi/sh60f/RAPPORTO.md |
| Span | 16.4 m | - | medium | extracted/navi/sh60f/RAPPORTO.md |
| Maximum speed | 125 kn | - | medium | extracted/navi/sh60f/RAPPORTO.md |
| Radar | — | - | medium | asw_aereo.toml: §2.3 [WPAQS13] [SIKS70B] [WPSH60] |
| Search altitude | 45.7 m | - | medium | asw_aereo.toml: §2.3 [WPAQS13] [SIKS70B] [WPSH60] |
| Time on station (base) | 3.5 h | - | medium | asw_aereo.toml: §2.3 [WPAQS13] [SIKS70B] [WPSH60] |
| Dipping sonar | AN/AQS-13F | - | medium | asw_aereo.toml: §2.3 [WPAQS13] [SIKS70B] [WPSH60] |

**Sensors:** AN/AQS-13F.

**Buoys:** AN/SSQ-53B (DIFAR), AN/SSQ-62B (DICASS).

**Weapons:** Mk 46 Mod 5.

**Markers:** Mk 25 (smoke and flame).

**Sources:** dossier 17 §2.3 [WPAQS13] [SIKS70B]; dossier 17 §1 (SH-60F) [WPSH60]; dossier 21 §7.1; data/motore/asw_aereo.toml [mezzi.sh60f].

![A right side view of the Navy's first operational Mark III LAMPS (Light Airborne Multi-Purpose System) SH-60B Seahawk helicopter hovering over the flight d](../figure/foto/elicottero.sh60f_0.jpg)

*Photo: [A right side view of the Navy's first operational Mark III LAMPS (Light Airborne Multi-Purpose System) SH-60B Seahawk helicopter hovering over the flight d](https://commons.wikimedia.org/wiki/File:A_right_side_view_of_the_Navy%27s_first_operational_Mark_III_LAMPS_(Light_Airborne_Multi-Purpose_System)_SH-60B_Seahawk_helicopter_hovering_over_the_flight_deck_of_the_guided_missile_-_DPLA_-_addbbdbf36762014f926292090212754.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An SH-60B helicopter from Helicopter Light Anti-Submarine Squadron 42 conducts an in-flight helicopter refueling operation with the guided missile frigate](../figure/foto/elicottero.sh60f_1.jpg)

*Photo: [An SH-60B helicopter from Helicopter Light Anti-Submarine Squadron 42 conducts an in-flight helicopter refueling operation with the guided missile frigate](https://commons.wikimedia.org/wiki/File:An_SH-60B_helicopter_from_Helicopter_Light_Anti-Submarine_Squadron_42_conducts_an_in-flight_helicopter_refueling_operation_with_the_guided_missile_frigate_USS_HALYBURTON_(FFG_40)_du_-_DPLA_-_471f09ca4d65c63d2b69f450396aab0a.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An SH-60B Sea Hawk helicopter of Light Helicopter Squadron 38 (HSL-38) detachment assigned to the destroyer USS CONOLLY (DD-979) is shown in-flight just af](../figure/foto/elicottero.sh60f_2.jpg)

*Photo: [An SH-60B Sea Hawk helicopter of Light Helicopter Squadron 38 (HSL-38) detachment assigned to the destroyer USS CONOLLY (DD-979) is shown in-flight just af](https://commons.wikimedia.org/wiki/File:An_SH-60B_Sea_Hawk_helicopter_of_Light_Helicopter_Squadron_38_(HSL-38)_detachment_assigned_to_the_destroyer_USS_CONOLLY_(DD-979)_is_shown_in-flight_just_after_takeoff_from_the_ship_-_DPLA_-_1de2a5aef8c1a5b18229700972dcb87d.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![PH1(AC) Chuck Dutkiewicz ....A Light Helicopter Anti-submarine Squadron 43 (HSL-43) SH-60B Sea Hawk helicopter releases a sonobuoy from its dispenser while](../figure/foto/elicottero.sh60f_3.jpg)

*Photo: [PH1(AC) Chuck Dutkiewicz ....A Light Helicopter Anti-submarine Squadron 43 (HSL-43) SH-60B Sea Hawk helicopter releases a sonobuoy from its dispenser while](https://commons.wikimedia.org/wiki/File:PH1(AC)_Chuck_Dutkiewicz_....A_Light_Helicopter_Anti-submarine_Squadron_43_(HSL-43)_SH-60B_Sea_Hawk_helicopter_releases_a_sonobuoy_from_its_dispenser_while_taking_part_in_an_anti-su_-_DPLA_-_5ad37d8d881bb985fd931de583a047eb.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![An air-to-air left front view of an SH-60B Seahawk light airborne multi-purpose system (LAMPS III) helicopter from Light Helicopter Anti-submarine Squadron](../figure/foto/elicottero.sh60f_4.jpg)

*Photo: [An air-to-air left front view of an SH-60B Seahawk light airborne multi-purpose system (LAMPS III) helicopter from Light Helicopter Anti-submarine Squadron](https://commons.wikimedia.org/wiki/File:An_air-to-air_left_front_view_of_an_SH-60B_Seahawk_light_airborne_multi-purpose_system_(LAMPS_III)_helicopter_from_Light_Helicopter_Anti-submarine_Squadron_(HSL-41)_-_DPLA_-_d99916165908b6c517b55ced32fb7fc8.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Tu-142MK Bear-F

*Aircraft · Soviet Union*

![Tu-142MK Bear-F](../figure/unita/aereo.tu142_0.png)

![Tu-142MK Bear-F](../figure/unita/aereo.tu142_1.png)

The “Bear-F” is the ASW version of Tupolev's big four-engined aircraft with contra-rotating propellers: the Tu-142M and Tu-142MK are the same aircraft, with the “Korshun-K” system accepted into service in 1980. It cruises at about 735 km/h, has an estimated endurance of 14-15 hours and from 1981 reached areas up to 4,200 km from base: Kipelovo for the North Atlantic and the Norwegian Sea, Kamenny Ruchey for the Pacific. Instead of the basic Tu-142's RGB-1s it carries RGB-75 infrasonic, RGB-15 passive, RGB-25 directional and RGB-55A active sonobuoys, explosive echo-ranging charges and 3 torpedoes. The magnetometer atop the fin was so sensitive that every MAD run meant shutting down generators, autopilot, anti-collision beacon and tail turret. In 1983 it took 3 sorties on average for one detection, but after a 1985 exercise with up to 50% false alarms, a 1987 decision admitted that some of the buoys did not work in sea states 3-5 or in the Barents Sea.

**In the game.** Its radar changes frequency with every pulse and is hard to identify on ESM; on the other hand, it hears the boat's radar, so keep yours switched off. Explosions at 25, 150 or 400 m, repeated 2-3 times at the same spot 3-4 minutes apart, mean it is looking for your hull's echo: change depth and move away. The RGB-75s hear a boat at 12 knots at 15-20 km, a slow one at under 1 km, and in sea states 3-5 they perform poorly.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 53.1 m | - | medium | extracted/navi/tu142/RAPPORTO.md |
| Span | 50 m | - | medium | extracted/navi/tu142/RAPPORTO.md |
| Maximum speed | 400 kn | - | medium | extracted/navi/tu142/RAPPORTO.md |
| Radar | Korshun | - | high | asw_aereo.toml: §3.5 §6.6 [ART-Tu142] [RW-Tu142] |
| Search altitude | 600 m | - | high | asw_aereo.toml: §3.5 §6.6 [ART-Tu142] [RW-Tu142] |
| Time on station (base) | 14 h | - | high | asw_aereo.toml: §6.8 (8 h at 2000 km, 2 h at 4000 km) |

**Sensors:** Korshun.

**Buoys:** RGB-75 (infrasonic), RGB-15, RGB-25, RGB-55A (active), MGAB (explosive source).

**Weapons:** AT-2M.

**Markers:** OMAB-25-12D/-8N.

**Sources:** dossier 17 §3.5 [ART-Tu142] [RW-Tu142]; dossier 17 §1 (Tu-142M/MK); dossier 17 §4.2 and §6.6; dossier 17 §8.2-8.3; dossier 11 §1.4 [RWTU142]; data/motore/asw_aereo.toml [mezzi.tu142].

![F-15A 48th FIS intercepting Bear F 1987.jpg](../figure/foto/aereo.tu142_0.jpg)

*Photo: [F-15A 48th FIS intercepting Bear F 1987.jpg](https://commons.wikimedia.org/wiki/File:F-15A_48th_FIS_intercepting_Bear_F_1987.jpg), USAF, pubblico dominio.*

![Tu-142M-1982-DN-SN-82-10842-DPLS.jpg](../figure/foto/aereo.tu142_1.jpg)

*Photo: [Tu-142M-1982-DN-SN-82-10842-DPLS.jpg](https://commons.wikimedia.org/wiki/File:Tu-142M-1982-DN-SN-82-10842-DPLS.jpg), Photographer's Name: Unknown, pubblico dominio.*

![Tu-95 Bear F with open weapons bay 1987.JPEG](../figure/foto/aereo.tu142_2.jpg)

*Photo: [Tu-95 Bear F with open weapons bay 1987.JPEG](https://commons.wikimedia.org/wiki/File:Tu-95_Bear_F_with_open_weapons_bay_1987.JPEG), USN, pubblico dominio.*
<!-- fine: unita_aerei -->
