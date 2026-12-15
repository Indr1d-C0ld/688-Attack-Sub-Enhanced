# 12. Ships

The entries for the simulation's warships and civilian ships, from the game's Encyclopedia.

<!-- generato: unita_navi -->
### Okean-class AGI (LINZA)

*Surface ships · Soviet Union*

![Okean-class AGI (LINZA)](../figure/unita/nave.agi_0.png)

![Okean-class AGI (LINZA)](../figure/unita/nave.agi_1.png)

The game's intelligence collection ship is LINZA, a Soviet unit of the Okean class: side trawlers turned into spy ships, with two masts loaded with antennas, a radar dome on the bridge and antenna wires strung between the masts. About 51 meters long, 760 tons at full load, a single 540 hp diesel: it makes 11 or 12 knots. In September 1986 the US Navy photographed it shadowing NATO ships during exercise Northern Wedding.

**In the game.** It has no anti-submarine weapons, only shoulder-launched anti-aircraft missiles, but it listens: it follows naval groups and exercises, intercepts radio and radar and reports. It moves slowly with its navigation radar on, and when drifting you hear almost nothing but the generator. Under the rules of engagement it is a Soviet Navy ship, not a fishing boat.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 50.8 m | - | low | extracted/navi/agi/RAPPORTO.md |
| Beam | 8.8 m | - | low | extracted/navi/agi/RAPPORTO.md |
| Maximum speed | 11.5 kn | - | low | extracted/navi/agi/RAPPORTO.md |
| Draft | 3.7 m | - | low | extracted/navi/agi/RAPPORTO.md |
| Propeller blades | 4 | - | medium | acustica.toml: ESTIMATE: Okean AGI, 540 hp diesel; drifting, generator only (kit, extracted/navi/agi) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: ESTIMATE: Okean AGI, 540 hp diesel; drifting, generator only (kit, extracted/navi/agi) |

**Sources:** extracted/navi/agi/RAPPORTO.md (classi.toml [agi]; US Navy photo, 1986); acustica.toml (firme.agi).

![Intelligence collection ship LINZA side view.JPEG](../figure/foto/nave.agi_0.jpg)

*Photo: [Intelligence collection ship LINZA side view.JPEG](https://commons.wikimedia.org/wiki/File:Intelligence_collection_ship_LINZA_side_view.JPEG), PH1 Jeff Hilton, pubblico dominio.*

![Soviet Okean class intelligence collection ship LINZA.JPEG](../figure/foto/nave.agi_1.jpg)

*Photo: [Soviet Okean class intelligence collection ship LINZA.JPEG](https://commons.wikimedia.org/wiki/File:Soviet_Okean_class_intelligence_collection_ship_LINZA.JPEG), PH1 Jeff Hilton, pubblico dominio.*

![Okean class intelligence collection ship LINZA -3.JPEG](../figure/foto/nave.agi_2.jpg)

*Photo: [Okean class intelligence collection ship LINZA -3.JPEG](https://commons.wikimedia.org/wiki/File:Okean_class_intelligence_collection_ship_LINZA_-3.JPEG), PH1 Jeff Hilton, pubblico dominio.*

![Soviet intelligence collection ship, 1986.JPEG](../figure/foto/nave.agi_3.jpg)

*Photo: [Soviet intelligence collection ship, 1986.JPEG](https://commons.wikimedia.org/wiki/File:Soviet_intelligence_collection_ship,_1986.JPEG), PH1 Jeff Hilton, pubblico dominio.*

![LINZA observing NATO ships participating in exercise Northern Wedding '86.JPEG](../figure/foto/nave.agi_4.jpg)

*Photo: [LINZA observing NATO ships participating in exercise Northern Wedding '86.JPEG](https://commons.wikimedia.org/wiki/File:LINZA_observing_NATO_ships_participating_in_exercise_Northern_Wedding_%2786.JPEG), PH1 Jeff Hilton, pubblico dominio.*

![LINZA observing NATO ships during Exercise Northern Wedding 86.JPEG](../figure/foto/nave.agi_5.jpg)

*Photo: [LINZA observing NATO ships during Exercise Northern Wedding 86.JPEG](https://commons.wikimedia.org/wiki/File:LINZA_observing_NATO_ships_during_Exercise_Northern_Wedding_86.JPEG), PH1 Jeff Hilton, pubblico dominio.*

### Purse seiner

*Surface ships · neutral*

The purse seiner fishes by encircling: it sets a long net around a school, closes it from below like a purse and hauls it aboard with the winch on its boom. Purse seiners of the 1980s are 30 to 70 meters long and make 12-15 knots, with a medium-speed diesel, a controllable-pitch propeller and a bow thruster. The game's model is a French tuna purse seiner, a “senneur thonier” photographed in 1982: black hull with a high forecastle, white superstructure, a lookout tower with radar and crow's nest, a long boom with the power block and, on top of the bridge, the helicopter for spotting schools. The real ship is longer; the game's class is scaled to 50 meters and about 1,860 tons (estimate). In the game's theaters purse seiners hunt sardines and anchovies in the Gulf of Cadiz and along the Malaga coast, mostly at night, and they also work on the Apulian shelf and, with lamps (light fishing), on the Greek side of the Strait of Otranto.

**In the game.** It is a civilian ship, outside the rules of engagement, with no weapons or sonar. On the fishing grounds it moves slowly, at a few knots, and does not tow a trawl: it does not threaten the towed array as stern trawlers do. At night a fleet of purse seiners is a field of lights, and when fishing it shows the red over white of fishing other than trawling. The controllable-pitch propeller turns at constant revolutions, so shaft and blade lines do not give away the speed; on ESM it has the civilian navigation radar like all the traffic.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 50 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/cianciolo/RAPPORTO.md |
| Beam | 12.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/cianciolo/RAPPORTO.md |
| Maximum speed | 16.5 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/cianciolo/RAPPORTO.md |
| Draft | 5.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/cianciolo/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/cianciolo/RAPPORTO.md (classi.toml [cianciolo]; photo, 1982); notes 26_note/rumore_navi.md §3; notes 26_note/rotte_traffico.md §1.3, §2.3; tools/pipeline/civili.py (TIPI cianciolo); teatri/*.traffico.toml (fishing grounds); acustica.toml (civili.cianciolo); emettitori.toml (suite.cianciolo); luci.toml (classe.cianciolo); docs/27_luci_navigazione.md (rule 26).

![French tuna purse seiner.jpg](../figure/foto/nave.cianciolo_0.jpg)

*Photo: [French tuna purse seiner.jpg](https://commons.wikimedia.org/wiki/File%3AFrench_tuna_purse_seiner.jpg), Jose Cort, pubblico dominio.*

### Soviet large freezer trawler (BMRT)

*Surface ships · Soviet Union*

The BMRT is the large Soviet stern trawler, the ship the USSR used to fish distant banks. The most common type is Project 1288 “Pulkovskiy Meridian”, of which about 113 were built from 1974: about 104 meters long, it has two 3,500 hp diesels at 520 rpm driving a reduction gear and a four-bladed controllable-pitch propeller in a Kort nozzle, and makes 16 knots. Older BMRTs, such as Project 394 and the Atlantik type, are about 84 meters long and make 12-13 knots. The game's model comes from a photograph of a BMRT with side-by-side funnels, taken at Paljassaare in 1992: high forecastle, tiered superstructure, twin masts and the gantry over the ramp; the class is 94.5 meters long and displaces about 4,240 tons (estimate). In 1989 the BMRTs of the Murmansk fleet work the banks off the Murman coast, and others fish blue whiting on the Faroe slope and Alaska pollock in the Sea of Okhotsk, at the edge of the ice.

**In the game.** It is a civilian fishing vessel, outside the rules of engagement, and in the game's traffic it has neither weapons nor sonar. At 2 to 5.5 knots it tows its trawl, which streams astern at three times the water depth, between 300 and 1,500 meters, 2 meters above the bottom: if the tail of your towed array passes close to it, the array is damaged or lost. With the controllable-pitch propeller the shaft turns at constant revolutions and the shaft and blade lines do not give away the speed; the ship's electrical supply is always 50 Hz. On ESM it shows the Soviet navigation radar (Don-2), the same as the Warsaw Pact warships: on its own it does not tell a trawler from an escort.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 94.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/bmrt/RAPPORTO.md |
| Beam | 15.1 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/bmrt/RAPPORTO.md |
| Maximum speed | 17.6 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/bmrt/RAPPORTO.md |
| Draft | 5.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/bmrt/RAPPORTO.md |

**Sensors:** Don-2 / Don Kay / Palm Frond.

**Sources:** extracted/navi/bmrt/RAPPORTO.md (classi.toml [bmrt]; Paljassaare photo, 1992); dossier 26 §1; notes 26_note/rumore_navi.md §3 [korabel.ru] [FAO]; notes 26_note/rotte_traffico.md §5.3, §6.3, §7.3; tools/pipeline/civili.py (TIPI bmrt); acustica.toml (civili.bmrt); emettitori.toml (suite.bmrt); manual C6 §2.9 (nets).

![БМРТ АБ-0122 «Амбарчик» Paljassaare sadamas 92.jpg](../figure/foto/nave.bmrt_0.jpg)

*Photo: [БМРТ АБ-0122 «Амбарчик» Paljassaare sadamas 92.jpg](https://commons.wikimedia.org/wiki/File%3A%D0%91%D0%9C%D0%A0%D0%A2_%D0%90%D0%91-0122_%C2%AB%D0%90%D0%BC%D0%B1%D0%B0%D1%80%D1%87%D0%B8%D0%BA%C2%BB_Paljassaare_sadamas_92.jpg), Jaan Künnap, CC BY-SA 4.0.*

### Grisha III (Project 1124M)

*Surface ships · Soviet Union*

The Project 1124M “Al'batros” anti-submarine corvettes (Grisha III to NATO) are small: 71.1 meters and 1,120 tons at full load. They have three shafts, two diesels on the wing shafts and a gas turbine on the center one: 32 knots with everything, 16 on diesels alone. Under the bow is the “Platina” sonar (“Bull Nose”), with a range of about 15 km, and the “Shelon” dipping sonar (“Elk Tail”) is used with the ship stopped. The armament includes two RBU-6000s forward, four 533 mm tubes, the SA-N-4 surface-to-air missile, a twin 57 mm AK-725 and an AK-630. Doctrine assigns them to coastal waters and to the inner belt of the bastion defense.

**In the game.** In the game it has the standard Soviet ship passive sonar, a 3.5 kHz active set like the Titan-2 (228 dB) and the Shelon: when it stops it lowers it down to 150 meters, below the layer, and listens or pings at 10 kHz. It hunts by sprint and drift: stopped or drifting, then ten minutes of running; it hears worst during the sprint. It fires no torpedoes and attacks with RBU salvoes, which reach about 5 km: stay farther out than that. For a ship this small one heavyweight torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 71.1 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Beam | 10.2 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Maximum speed | 32 kn | - | medium | docs/ricerca/31_firme_lotto1.md |
| Draft | 6.1 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Propeller blades | 4 | - | medium | acustica.toml: 31 §5: CODAG on 3 shafts, small (like Koni) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 31 §5: CODAG on 3 shafts, small (like Koni) |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Head Net-C / Strut Curve, fire-control radar.

**Other typical weapons:** 2 RBU-6000; 4 × 533 mm tubes; SA-N-4 (Osa-M); 1 twin 57 mm AK-725; 1 AK-630.

**Sources:** dossier 31 §5 (ru.wikipedia, Project 1124); dossier 33 §1-3; dossier 36 §3; dossier 03 §C4 (9-10); dossier 01 §6.5 [RWRBU6000]; dossier 07 §6.4; extracted/navi/grisha3/RAPPORTO.md; libretto.toml [grisha3]; acustica.toml (firme.grisha3, suite.grisha3, sensori.titan2_attivo, shelon_vds, shelon_vds_attivo); emettitori.toml (suite.grisha3); classi.toml [grisha3]; engine/missioni/src/missione.cpp (salve_asw_classe).

![MPK-52-1983.jpg](../figure/foto/nave.grisha3_0.jpg)

*Photo: [MPK-52-1983.jpg](https://commons.wikimedia.org/wiki/File%3AMPK-52-1983.jpg), Photographer's Name: Unknown, pubblico dominio.*

### Hauk (Norwegian fast attack craft)

*Surface ships · Norway*

The Norwegian Hauk class fast attack craft (1977-80) are coastal strike boats of 148 tons at full load, 36.5 meters long and drawing only 1.6 meters; two high-speed diesels on two propellers drive them to 34 knots. Their armament is aimed entirely at the surface: a Bofors 40/70 forward, six Penguin anti-ship missiles and two 533 mm tubes for wire-guided torpedoes on the after deck, plus a 20 mm gun according to weak sources. They have no anti-submarine sonar, and their only radars are the navigation set and the fire control set. When hunting intruders in the fjords, Norway uses fast attack craft and frigates together, with an escalation ladder that runs from the signal to surface up to depth charges, while torpedoes remain prohibited.

**In the game.** It cannot hear you: in the game it has no sonar at all, and its navigation radar picks up a periscope at about 3.7 km in sea state 2 and at under a kilometer in sea state 4. The 40 mm Bofors fires at a periscope out to 2 km. It is quiet, 130 dB at 5 knots and 163 at 34, with diesel lines at 30 and 150 Hz. Below periscope depth it has no way to hit you, and a single torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 36.5 m | - | medium | extracted/navi/hauk/RAPPORTO.md |
| Beam | 6.3 m | - | medium | extracted/navi/hauk/RAPPORTO.md |
| Maximum speed | 34 kn | - | medium | extracted/navi/hauk/RAPPORTO.md |
| Draft | 1.6 m | - | medium | extracted/navi/hauk/RAPPORTO.md |
| Propeller blades | 3 | - | medium | acustica.toml: ESTIMATE: Norwegian gunboat Hauk, 36.5 m and 148 t, two high-speed diesels on 2 shafts, 34 knots (kit, extracted/navi/hauk) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: ESTIMATE: Norwegian gunboat Hauk, 36.5 m and 148 t, two high-speed diesels on 2 shafts, 34 knots (kit, extracted/navi/hauk) |

**Sensors:** civilian navigation radar (X + S), fire-control radar.

**Other typical weapons:** 6 Penguin; 2 × 533 mm tubes (wire-guided torpedoes); 1 Bofors 40/70; 20 mm (weak sources).

**Sources:** extracted/navi/hauk/RAPPORTO.md; dossier 35 §1, §2 and §6; dossier 36 §1 and §3 [WP-Hauk]; dossier 23 E12 [CIMSEC]; dossier 07 §6.4; acustica.toml (firme.hauk, suite.hauk empty); emettitori.toml (suite.hauk, radar.nav_civ); artiglieria.toml (classi.hauk, pezzi.bofors40); libretto.toml [hauk].

![Hauk class MTB LOM.JPG](../figure/foto/nave.hauk_0.jpg)

*Photo: [Hauk class MTB LOM.JPG](https://commons.wikimedia.org/wiki/File%3AHauk_class_MTB_LOM.JPG), originally User:Inge edited by WerWil 17:35, 18 April 2007 (UTC), pubblico dominio.*

### Iowa (BB-61)

*Surface ships · United States*

![Iowa (BB-61)](../figure/unita/nave.iowa_0.png)

![Iowa (BB-61)](../figure/unita/nave.iowa_1.png)

The four Iowa class battleships were reactivated between 1982 and 1988 and modernized: 32 Tomahawks in eight armored launchers, 16 Harpoons and four Phalanx were added to the nine 406 mm and twelve 127 mm guns. On 19 April 1989 an explosion wrecked Iowa's turret II. They have no sonar and no anti-submarine weapons; the four-compartment underwater protection was designed for about 317 kg of TNT. In 1988 Wisconsin was the first ship to receive the Phalanx Block 1.

**In the game.** It has no sonar: on its own it cannot hear you, but it always sails escorted. It is among the loudest ships in the game (180 dB at full speed) and can be heard from very far away. Estimates call for 4-8 heavyweight torpedoes to sink it, because its underwater protection is built to withstand charges of that size: prepare a salvo.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 270.4 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 33 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 33 kn | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 11.6 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 4 | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 |

**Sensors:** AN/SPS-10/67, AN/SPS-49, fire-control radar.

**Typical weapons:** UGM-84 Harpoon, UGM-109C Tomahawk TLAM-C.

**Other typical weapons:** 9 × 406 mm; 12 × 127 mm; Tomahawk TASM; 4 Phalanx.

**Sources:** dossier 01 §1 and §4.1; dossier 05 §4.1 [NWPhal]; dossier 07 §6.2 [Navypedia] and §6.4; dossier 11 §1.1 [WPSPS49] [WPSPS67]; acustica.toml (firme.iowa); emettitori.toml (suite.iowa).

![A starboard beam view of the battleship USS IOWA (BB 61) underway during sea trials - DPLA - 4b14533573f35b608882773af4e9a767.jpeg](../figure/foto/nave.iowa_0.jpg)

*Photo: [A starboard beam view of the battleship USS IOWA (BB 61) underway during sea trials - DPLA - 4b14533573f35b608882773af4e9a767.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_beam_view_of_the_battleship_USS_IOWA_(BB_61)_underway_during_sea_trials_-_DPLA_-_4b14533573f35b608882773af4e9a767.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A port bow view of the battleship USS Iowa.jpg](../figure/foto/nave.iowa_1.jpg)

*Photo: [A port bow view of the battleship USS Iowa.jpg](https://commons.wikimedia.org/wiki/File:A_port_bow_view_of_the_battleship_USS_Iowa.jpg), National Museum of the U.S. Navy, pubblico dominio.*

![A starboard bow view of the battleship USS IOWA underway - DPLA - 0c86cecfd99e3f21487abd2c24f16d19.jpeg](../figure/foto/nave.iowa_2.jpg)

*Photo: [A starboard bow view of the battleship USS IOWA underway - DPLA - 0c86cecfd99e3f21487abd2c24f16d19.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_bow_view_of_the_battleship_USS_IOWA_underway_-_DPLA_-_0c86cecfd99e3f21487abd2c24f16d19.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A port quarter view of the battleship USS IOWA (BB-61) underway during NATO Exercise Northern Wedding '86 - DPLA - da69c274312bf4f6447ac72fe4247f70.jpeg](../figure/foto/nave.iowa_3.jpg)

*Photo: [A port quarter view of the battleship USS IOWA (BB-61) underway during NATO Exercise Northern Wedding '86 - DPLA - da69c274312bf4f6447ac72fe4247f70.jpeg](https://commons.wikimedia.org/wiki/File:A_port_quarter_view_of_the_battleship_USS_IOWA_(BB-61)_underway_during_NATO_Exercise_Northern_Wedding_'86_-_DPLA_-_da69c274312bf4f6447ac72fe4247f70.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A starboard beam view of the battleship USS IOWA (BB 61) underway during sea trials - DPLA - 4b14533573f35b608882773af4e9a767.jpeg](../figure/foto/nave.iowa_4.jpg)

*Photo: [A starboard beam view of the battleship USS IOWA (BB 61) underway during sea trials - DPLA - 4b14533573f35b608882773af4e9a767.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_beam_view_of_the_battleship_USS_IOWA_(BB_61)_underway_during_sea_trials_-_DPLA_-_4b14533573f35b608882773af4e9a767.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, Public domain.*

### Kara (Project 1134B)

*Surface ships · Soviet Union*

![Kara (Project 1134B)](../figure/unita/nave.kara_0.png)

![Kara (Project 1134B)](../figure/unita/nave.kara_1.png)

The Project 1134B anti-submarine cruisers (Kara) displace almost 10,000 tons at full load and reach 34 knots on gas turbines. Against submarines they field eight Metel missiles (SS-N-14) with the AT-2U torpedo, two RBU-6000 and two RBU-1000, ten 533 mm tubes loaded with 53-65K and SET-65 torpedoes, and one Ka-25PL helicopter. The sensors are the Titan-2 hull sonar and the Vega variable-depth sonar; air defense relies on the Shtorm and Osa-M systems.

**In the game.** Among Soviet ships it is the most complete threat: Titan-2 active sonar, long-range SS-N-14 missiles, RBUs inside 5 km and the helicopter. The 53-65K is a wake homer, useless against you when submerged, while the SET-65 hunts you with its sonar. In sea state 5 it still holds 28 knots; it takes one or two heavyweight torpedoes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 173.2 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 18.6 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 34 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 6.7 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Top Sail / Top Pair / Top Steer, Head Net-C / Strut Curve, fire-control radar.

**Typical weapons:** AT-2M, 53-65K, SET-65.

**Other typical weapons:** SS-N-14 (Metel), 8 missiles; 2 RBU-6000; 2 RBU-1000; 2 quintuple 533 mm tube mounts; 1 Ka-25PL.

**Sources:** dossier 01 §4.2, §6.1-6.3, §6.5 and §7.3 [WPKara]; dossier 11 §1.2 [RW1134B]; dossier 17 §3.1; dossier 07 §6.4; dossier 21 §7.2; acustica.toml (firme.kara, suite.kara).

![Nikolaev1986b.jpg](../figure/foto/nave.kara_0.jpg)

*Photo: [Nikolaev1986b.jpg](https://commons.wikimedia.org/wiki/File%3ANikolaev1986b.jpg), Photographer's Name: UNKNOWN, pubblico dominio.*

![Nikolaev1977.jpg](../figure/foto/nave.kara_1.jpg)

*Photo: [Nikolaev1977.jpg](https://commons.wikimedia.org/wiki/File%3ANikolaev1977.jpg), Photographer's Name: Unknown, pubblico dominio.*

![A starboard bow view of a Soviet Kara class guided missile cruiser PETROPAVLOVSK (565) shadowing salvage operations for downed Korean Air Lines Flight 007](../figure/foto/nave.kara_2.jpg)

*Photo: [A starboard bow view of a Soviet Kara class guided missile cruiser PETROPAVLOVSK (565) shadowing salvage operations for downed Korean Air Lines Flight 007](https://commons.wikimedia.org/wiki/File%3AA_starboard_bow_view_of_a_Soviet_Kara_class_guided_missile_cruiser_PETROPAVLOVSK_%28565%29_shadowing_salvage_operations_for_downed_Korean_Air_Lines_Flight_007_%28KAL_007%29._The_commercial_-_DPLA_-_92467449ecec4f4686e60ca8ca06f2af.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![Tashkent1985.jpg](../figure/foto/nave.kara_3.jpg)

*Photo: [Tashkent1985.jpg](https://commons.wikimedia.org/wiki/File%3ATashkent1985.jpg), Photographer's Name: UNKNOWN, pubblico dominio.*

### Kidd (DDG-993)

*Surface ships · United States*

![Kidd (DDG-993)](../figure/unita/nave.kidd_0.png)

![Kidd (DDG-993)](../figure/unita/nave.kidd_1.png)

The Kidd class guided-missile destroyers (DDG-993), 9,570 tons at full load, make 33 knots on four LM2500 gas turbines and carry a heavy anti-air battery: two Mk 26 launchers for SM-2MR missiles and ASROC rockets, eight Harpoons, two 127 mm guns and two Phalanx. Against submarines the key assets are the large SQS-53A bow sonar, ASROC, the Mk 32 tubes for the Mk 46 lightweight torpedo and one SH-2F helicopter (LAMPS I). The SQR-19 towed array was only evaluated in 1987: in 1989 the Kidds do not have it. Between 1988 and 1990 the New Threat Upgrade brings the SPS-48E and SPS-49 radars. That they embarked the SH-60B is only an estimate in dossier 17.

**In the game.** In the game it has the SQS-53 sonar, passive and active at about 3.5 kHz, the most powerful of any ship (235 dB): its ping can be heard from very far away and warns you that it is searching for you. Without a towed array it hears poorly astern and when running fast; ASROC and the Mk 46 reach about ten kilometers, so it pays to attack it from long range with the Mk 48. Two heavyweight torpedoes should be enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 171.6 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 16.8 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 33 kn | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 9.6 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2, gas turbines, Prairie-Masker |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2, gas turbines, Prairie-Masker |

**Sensors:** AN/SQS-53, AN/SPS-55, AN/SPQ-9, AN/SPS-48, fire-control radar.

**Typical weapons:** Mk 46 Mod 5, UGM-84 Harpoon.

**Other typical weapons:** ASROC (Mk 26); SM-2MR; 2 × 127 mm Mk 45; 2 Phalanx; 1 SH-2F (LAMPS I).

**Sources:** dossier 01 §4.1 and §8.2; dossier 04 §4 [FI-SQR19] [USNI87]; dossier 11 §1.1 [WPKIDD] [WPSPS48]; dossier 02 §1.5 [SQS53]; dossier 07 §6.4; acustica.toml (firme.kidd, suite.kidd, sensori.sqs53_attivo); emettitori.toml (suite.kidd); dossier 17 §2 (SH-60B on the DDG-993s: ESTIMATE).

![The large harbor tug DAHLONEGA (YTB-770) escorts the guided missile destroyer USS KIDD (DDG-993) as the ship gets underway en route to the Persian Gulf - D](../figure/foto/nave.kidd_0.jpg)

*Photo: [The large harbor tug DAHLONEGA (YTB-770) escorts the guided missile destroyer USS KIDD (DDG-993) as the ship gets underway en route to the Persian Gulf - D](https://commons.wikimedia.org/wiki/File%3AThe_large_harbor_tug_DAHLONEGA_%28YTB-770%29_escorts_the_guided_missile_destroyer_USS_KIDD_%28DDG-993%29_as_the_ship_gets_underway_en_route_to_the_Persian_Gulf_-_DPLA_-_00271fad0f634f0001ca435d808a5a49.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![USS Kidd (DDG-993) 1989.jpg](../figure/foto/nave.kidd_1.jpg)

*Photo: [USS Kidd (DDG-993) 1989.jpg](https://commons.wikimedia.org/wiki/File%3AUSS_Kidd_%28DDG-993%29_1989.jpg), PHAA Cinelli, USN, pubblico dominio.*

![USS Chandler (DDG-996).jpg](../figure/foto/nave.kidd_2.jpg)

*Photo: [USS Chandler (DDG-996).jpg](https://commons.wikimedia.org/wiki/File%3AUSS_Chandler_%28DDG-996%29.jpg), PH2 Tracy Lee Didas, USN, pubblico dominio.*

![USS Kidd (DDG-993) returning to Norfolk in December 1987.JPEG](../figure/foto/nave.kidd_3.jpg)

*Photo: [USS Kidd (DDG-993) returning to Norfolk in December 1987.JPEG](https://commons.wikimedia.org/wiki/File%3AUSS_Kidd_%28DDG-993%29_returning_to_Norfolk_in_December_1987.JPEG), PH2 Alexander C. Hicks, USN, pubblico dominio.*

![A starboard quarter view of the guided missile destroyer USS CHANDLER (DDG 996) underway - DPLA - 8535a29bac7b3c87225283a05f69bc69.jpeg](../figure/foto/nave.kidd_4.jpg)

*Photo: [A starboard quarter view of the guided missile destroyer USS CHANDLER (DDG 996) underway - DPLA - 8535a29bac7b3c87225283a05f69bc69.jpeg](https://commons.wikimedia.org/wiki/File%3AA_starboard_quarter_view_of_the_guided_missile_destroyer_USS_CHANDLER_%28DDG_996%29_underway_-_DPLA_-_8535a29bac7b3c87225283a05f69bc69.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Kirov (Project 1144)

*Surface ships · Soviet Union*

![Kirov (Project 1144)](../figure/unita/nave.kirov_0.png)

![Kirov (Project 1144)](../figure/unita/nave.kirov_1.png)

The Project 1144 nuclear-powered cruisers (Kirov) are giants of about 24,000 tons, 252 meters long and good for 32 knots. The main weapon is 20 P-700 Granit anti-ship missiles (SS-N-19), backed by 96 S-300F anti-air missiles, ten 533 mm tubes and three Ka-25 or Ka-27 helicopters. The three ships of 1989 are not identical: Kirov (1980) has the SS-N-14 and RBUs, Frunze (1984) and Kalinin (1988) the Vodopad-NK (SS-N-16) and the Udav-1 anti-torpedo system. The large Polinom hull sonar can listen in convergence zones.

**In the game.** The loudest Soviet ship in the game (177 dB at full speed): you will hear it before any other, together with its escort. It has active sonar, stand-off anti-submarine weapons and three helicopters; the Granit threatens friendly ships, not you submerged. No ship of this kind has ever been hit: for such a large ship prepare a salvo of heavyweight torpedoes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 252 m | - | low | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 28.5 m | - | low | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 32 kn | - | low | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 9.1 m | - | low | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 (nuclear cruiser) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 (nuclear cruiser) |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Top Sail / Top Pair / Top Steer, fire-control radar.

**Typical weapons:** P-700 Granit (SS-N-19), AT-2M, UMGT-1 Orlan.

**Other typical weapons:** 20 P-700 Granit (SS-N-19); SS-N-14 Metel (Kirov); SS-N-16 Vodopad-NK (Frunze, Kalinin); RBU-6000 and 2 RBU-1000 (Kirov); Udav-1 (Frunze, Kalinin); 10 × 533 mm tubes.

**Sources:** dossier 01 §1, §4.2-4.3, §6.3-6.4 and §7.3 [WPKirov]; dossier 05 §5.5 [WPRBU12000]; dossier 07 §6.3; dossier 17 §3.2; dossier 11 §1.2; acustica.toml (firme.kirov, suite.kirov).

![BCGN Kirov 1983.JPG](../figure/foto/nave.kirov_0.jpg)

*Photo: [BCGN Kirov 1983.JPG](https://commons.wikimedia.org/wiki/File:BCGN_Kirov_1983.JPG), Camera Operator: PH2 BEECH, pubblico dominio.*

![ARKR Kirov 1985 anchored.jpg](../figure/foto/nave.kirov_1.jpg)

*Photo: [ARKR Kirov 1985 anchored.jpg](https://commons.wikimedia.org/wiki/File:ARKR_Kirov_1985_anchored.jpg), USN, pubblico dominio.*

![A starboard quarter view of the Soviet Kirov class nuclear-powered guided missile cruiser Frunze at anchor during a U.S. Navy visit to the city - DPLA - e6](../figure/foto/nave.kirov_2.jpg)

*Photo: [A starboard quarter view of the Soviet Kirov class nuclear-powered guided missile cruiser Frunze at anchor during a U.S. Navy visit to the city - DPLA - e6](https://commons.wikimedia.org/wiki/File:A_starboard_quarter_view_of_the_Soviet_Kirov_class_nuclear-powered_guided_missile_cruiser_Frunze_at_anchor_during_a_U.S._Navy_visit_to_the_city_-_DPLA_-_e69bcfc09cece37f11f18679809ef602.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Kitty Hawk (CV-63)

*Surface ships · United States*

Kitty Hawk (CV-63) is the lead ship of a group of conventionally powered carriers that also includes America (CV-66): 323.6 meters overall, about 81,800 tons at full load, eight boilers and Westinghouse turbines on four shafts for 280,000 shp; the sources give 32-33 knots. It has no sonar: America was the only ship of the class to receive one, the SQS-23, later removed in the early 1980s. It embarks about 85 aircraft and defends itself with Sea Sparrow and Phalanx; in 1984 its radars are the SPS-43A and SPS-48 for air search and the SPS-10 for surface search. On March 21, 1984, in the Sea of Japan during exercise Team Spirit, the Soviet Victor I K-314, which had been trailing it for days and had lost it in bad weather, came up to periscope depth in its path: the carrier struck it, the boat lost a propeller and had to be towed, while the carrier came away with a dent.

**In the game.** It cannot hear you: in the game its sonar suite is empty. On the other hand it is the loudest warship in the library, 158 dB at 5 knots and 183 at 32, with turbine lines at 80 Hz, reduction gear at 160 and pumps at 32: it can be heard from very far away. The danger lies in the group's escorts and helicopters, and in the carrier itself when you come up blind: it draws 11.4 meters, so do not return to periscope depth without knowing where its bow is. The SPS-10 detects a periscope at about 7.4 km in sea state 2; estimates call for 3 to 6 heavyweight torpedoes to sink it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 323.6 m | - | medium | extracted/navi/kitty_hawk/RAPPORTO.md |
| Beam | 39.6 m | - | medium | extracted/navi/kitty_hawk/RAPPORTO.md |
| Maximum speed | 33 kn | - | medium | extracted/navi/kitty_hawk/RAPPORTO.md |
| Draft | 11.4 m | - | medium | extracted/navi/kitty_hawk/RAPPORTO.md |
| Propeller blades | 5 | - | medium | acustica.toml: 35: steam carrier, 8 boilers and 4 shafts, 280,000 shp, 32 knots; above the Nimitz (boilers, blowers, pumps) |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 35: steam carrier, 8 boilers and 4 shafts, 280,000 shp, 32 knots; above the Nimitz (boilers, blowers, pumps) |

**Sensors:** AN/SPS-10/67, AN/SPS-43A, AN/SPS-48.

**Other typical weapons:** Sea Sparrow; Phalanx; air wing of about 85 aircraft.

**Sources:** extracted/navi/kitty_hawk/RAPPORTO.md; dossier 35 §1, §2 and §6; dossier 23 E20 [WP-K314] [NI-K314]; dossier 16 §1.2 and §2.1; dossier 07 §6.4; acustica.toml (firme.kitty_hawk, suite.kitty_hawk empty); emettitori.toml (suite.kitty_hawk, radar.sps10_67); tools/pipeline/emettitori.py (SUITE: the Kitty Hawk in 1984); libretto.toml [kitty_hawk].

![An aerial starboard beam view of the aircraft carrier USS KITTY HAWK (CV 63) underway - DPLA - 6f603b2a3c6b7844547858feeafc59b2.jpg](../figure/foto/nave.kitty_hawk_0.jpg)

*Photo: [An aerial starboard beam view of the aircraft carrier USS KITTY HAWK (CV 63) underway - DPLA - 6f603b2a3c6b7844547858feeafc59b2.jpg](https://commons.wikimedia.org/wiki/File%3AAn_aerial_starboard_beam_view_of_the_aircraft_carrier_USS_KITTY_HAWK_%28CV_63%29_underway_-_DPLA_-_6f603b2a3c6b7844547858feeafc59b2.jpg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Knox (FF-1052)

*Surface ships · United States*

The Knox class anti-submarine frigates (FF-1052) are the most numerous class in the US Navy: in 1989 all 46 are in service. On 134 meters and 4,065 tons they have two 1,200 psi boilers and a single 35,000 shp Westinghouse turbine on one shaft, for 27 knots; steam on a single shaft makes them noisier than gas turbine ships, and it is not confirmed that they have Prairie-Masker. The bow sonar is the large SQS-26CX, active at about 3.5 kHz; part of the class also has the SQS-35 variable-depth sonar, lowered from the stern down to 180 meters, whose fish tows the SQR-18A array. Against submarines they have ASROC and one SH-2F helicopter (LAMPS I) in the after hangar; the rest is a single 127 mm Mk 42 gun, Harpoons and Phalanx.

**In the game.** In the game it has three ears, and the whole class has the VDS. The bow sonar uses the SQS-53 numbers: it listens between 1 and 3.5 kHz and pings at 3.3 kHz every 25 seconds with 235 dB. Astern it lowers the SQS-35 fish down to 180 meters, 30 meters below the layer, and behind it the SQR-18A, which goes down to 360 meters: the layer does not protect you. With the cable out it does not exceed 20 knots and moves in sprints, 5 minutes drifting at 6 knots and 10 running; while running it hears worse. ASROC drops a Mk 46 out to 9 km, the SH-2F takes off up to sea state 4 and the 127 mm fires at a periscope out to 5 km; for a 4,000-ton ship one heavyweight torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 134 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Beam | 14.2 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Maximum speed | 27 kn | - | medium | docs/ricerca/32_firme_lotto2.md |
| Draft | 7.6 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Propeller blades | 5 | - | medium | acustica.toml: 32 §3: steam on one shaft, Prairie-Masker not confirmed |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 32 §3: steam on one shaft, Prairie-Masker not confirmed |

**Sensors:** AN/SQS-53, AN/SPS-10/67, AN/SPS-40, fire-control radar.

**Typical weapons:** Mk 46 Mod 5, UGM-84 Harpoon.

**Other typical weapons:** ASROC; 1 × 127 mm Mk 42; Phalanx; BPDMS (Sea Sparrow); 1 SH-2F (LAMPS I).

**Sources:** dossier 32 §3; dossier 33 §1, §2, §3 and §4; dossier 04 §4 [USNI87] [FAS-SQR18]; dossier 02 §1.5 [SQS26]; dossier 17 §2.1b; dossier 36 §2 and §3 [NW-Mk42]; dossier 07 §6.4; extracted/navi/knox/RAPPORTO.md; acustica.toml (firme.knox, suite.knox, emissioni.sqs53_attivo, schiere.sqs35_vds, schiere.sqr18a); emettitori.toml (suite.knox); artiglieria.toml (classi.knox, pezzi.mk42); engine/missioni/src/missione_antisom_navi.cpp (arma_antisom, elicottero_di) and missione_vds.cpp; libretto.toml [knox].

![USS Knox (FF-1052) underway at sea on 9 December 1981 (6349375).jpeg](../figure/foto/nave.knox_0.jpg)

*Photo: [USS Knox (FF-1052) underway at sea on 9 December 1981 (6349375).jpeg](https://commons.wikimedia.org/wiki/File%3AUSS_Knox_%28FF-1052%29_underway_at_sea_on_9_December_1981_%286349375%29.jpeg), PHCS Steven Harris, U.S. Navy, pubblico dominio.*

### Koni (Project 1159)

*Surface ships · Soviet Union*

![Koni (Project 1159)](../figure/unita/nave.koni_0.png)

![Koni (Project 1159)](../figure/unita/nave.koni_1.png)

The Project 1159 frigates (Koni) were built for export: the Soviet Navy keeps only one, Delfin, used to train foreign crews, while the others serve in the navies of East Germany, Bulgaria, Cuba, Libya, Algeria and Yugoslavia. They are small ships, 1,900 tons and 27 knots with a mixed diesel and gas turbine plant on three shafts. Against submarines they have only the Herkules hull sonar, two RBU-6000 and depth charges; they also carry 20 mines.

**In the game.** A modest threat: its weapons reach about 5 km, although in the game it has the same sonar as the other Soviet ships, and its diesels give it away with low-frequency lines at 14 and 28 Hz. Stay beyond RBU range; a single heavyweight torpedo breaks its back.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 95 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 12.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 27 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 5 m | 4.2 m | medium | dossier 01 §4.2 [WPKoni] |
| Propeller blades | 4 | - | medium | acustica.toml: 01 §3.2 |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Head Net-C / Strut Curve, fire-control radar.

**Other typical weapons:** 2 RBU-6000; depth charges; 20 mines; SA-N-4 (Osa-M).

**Sources:** dossier 01 §1, §4.2, §6.5 and §7.3 [WPKoni]; dossier 07 §6.4; acustica.toml (firme.koni, suite.koni).

![Fragatas-Cubana-356.jpg](../figure/foto/nave.koni_0.jpg)

*Photo: [Fragatas-Cubana-356.jpg](https://commons.wikimedia.org/wiki/File:Fragatas-Cubana-356.jpg), Photographer's Name: Unknown (DefenseImagery.mil), pubblico dominio.*

![Del'fin1982-2.jpg](../figure/foto/nave.koni_1.jpg)

*Photo: [Del'fin1982-2.jpg](https://commons.wikimedia.org/wiki/File:Del'fin1982-2.jpg), Photographer's Name: Unknown (DefenseImagery.mil), pubblico dominio.*

![Del'fin1982-1.jpg](../figure/foto/nave.koni_2.jpg)

*Photo: [Del'fin1982-1.jpg](https://commons.wikimedia.org/wiki/File:Del'fin1982-1.jpg), Photographer's Name: Unknown (DefenseImagery.mil), pubblico dominio.*

![Berlin1982-1.jpg](../figure/foto/nave.koni_3.jpg)

*Photo: [Berlin1982-1.jpg](https://commons.wikimedia.org/wiki/File:Berlin1982-1.jpg), DefenseImagery.mil, pubblico dominio.*

### Krivak II (Project 1135M)

*Surface ships · Soviet Union*

![Krivak II (Project 1135M)](../figure/unita/nave.krivak2_0.png)

![Krivak II (Project 1135M)](../figure/unita/nave.krivak2_1.png)

The Project 1135M frigates (Krivak II to NATO) are anti-submarine ships of about 3,500 tons, driven by gas turbines on two shafts to 32 knots. The main weapon is the quadruple launcher of the Metel system (SS-N-14), which carries an AT-2U torpedo out to about 50 km; added to this are two RBU-6000 ASW rocket launchers, eight 533 mm tubes, two 100 mm guns and mines. Under the bow is the Titan-2 sonar, astern the Vega variable-depth sonar, lowered to 100 meters. They carry no helicopters.

**In the game.** A true hunter: bow sonar in passive and active mode (Titan-2, 228 dB) and the SS-N-14, which reaches you well beyond the range of its RBU-6000s (about 5 km). With no helicopters it depends on its own sonar: approach slowly and fire at it from long range; one heavyweight torpedo is enough for a ship of this size.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 123.5 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 14.1 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 32 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 4.60 m | 7.3 m | medium | dossier 01 §4.2 [WPKrivak] |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 frigates without Masker |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 frigates without Masker |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Head Net-C / Strut Curve, fire-control radar.

**Typical weapons:** AT-2M.

**Other typical weapons:** SS-N-14 (Metel/Rastrub); 2 RBU-6000; 2 quadruple 533 mm tube mounts; mines; 2 × 100 mm AK-100.

**Sources:** dossier 01 §4.2, §6.3, §6.5 and §7.3 [WPKrivak] [RWRBU6000]; dossier 11 §1.2 [RW1135]; dossier 07 §6.4; acustica.toml (firme.krivak2, suite.krivak2, sensori.titan2_attivo).

![Pytlivyy1986.jpg](../figure/foto/nave.krivak2_0.jpg)

*Photo: [Pytlivyy1986.jpg](https://commons.wikimedia.org/wiki/File:Pytlivyy1986.jpg), Photographer's Name: PH2 Don Koralewski, pubblico dominio.*

![Rezvyy1983.JPEG](../figure/foto/nave.krivak2_1.jpg)

*Photo: [Rezvyy1983.JPEG](https://commons.wikimedia.org/wiki/File:Rezvyy1983.JPEG), Photographer's Name: PH2 D. Beech, pubblico dominio.*

![Gordelivyy1985.jpg](../figure/foto/nave.krivak2_2.jpg)

*Photo: [Gordelivyy1985.jpg](https://commons.wikimedia.org/wiki/File:Gordelivyy1985.jpg), Photographer's Name: Unknown, pubblico dominio.*

![Krivak II class frigate, port beam view.jpg](../figure/foto/nave.krivak2_3.jpg)

*Photo: [Krivak II class frigate, port beam view.jpg](https://commons.wikimedia.org/wiki/File:Krivak_II_class_frigate,_port_beam_view.jpg), PH2 PAUL A. VISE, Public domain.*

### Merchant ship (Ravenstvo, Leninskiy Komsomol type)

*Surface ships · neutral*

![Merchant ship (Ravenstvo, Leninskiy Komsomol type)](../figure/unita/nave.mercantile_0.png)

![Merchant ship (Ravenstvo, Leninskiy Komsomol type)](../figure/unita/nave.mercantile_1.png)

The game's merchant ship is Ravenstvo, a Soviet steam-turbine general cargo ship delivered by the Kherson yard in 1963 to the Black Sea Shipping Company of Odessa. It is one of the 25 ships of the Leninskiy Komsomol type (Project 567, 1959-1968), the best-known series of Soviet merchant ships: it also included Cuban Missile Crisis ships such as Metallurg Anosov. Three islands, six holds, twelve electric cranes and two 60-ton heavy derricks, about 16,000 tons deadweight and 18 knots; in 1989 ships like this are still in service.

**In the game.** It has no anti-submarine weapons or sensors, and its always-on navigation radar fills the ESM with harmless signals. Noisy (up to 183 dB), it can mask your approach; if it is a target, it takes one or two heavyweight torpedoes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 169.9 m | - | low | extracted/navi/mercantile/RAPPORTO.md |
| Beam | 21.8 m | - | low | extracted/navi/mercantile/RAPPORTO.md |
| Maximum speed | 18 kn | - | low | extracted/navi/mercantile/RAPPORTO.md |
| Draft | 9 m | - | low | extracted/navi/mercantile/RAPPORTO.md |
| Propeller blades | 4 | - | medium | acustica.toml: 01 §3.2 merchants 175-185 |
| Cavitation onset | 6 kn | - | medium | acustica.toml: 01 §3.2 merchants 175-185 |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/mercantile/RAPPORTO.md (classi.toml [mercantile]); dossier 01 §4.4; dossier 11 §1.3; dossier 07 §5.5 and §6.4; acustica.toml (firme.mercantile).

![Soviet ship Ravenstvo, 1979.JPEG](../figure/foto/nave.mercantile_0.jpg)

*Photo: [Soviet ship Ravenstvo, 1979.JPEG](https://commons.wikimedia.org/wiki/File:Soviet_ship_Ravenstvo,_1979.JPEG), PH2 K. Brewer, pubblico dominio.*

![P-3A VP-44 over USS Barry (DD-933) and Metallurg Anosov during Cuban Missile Crisis 1962.jpg](../figure/foto/nave.mercantile_1.jpg)

*Photo: [P-3A VP-44 over USS Barry (DD-933) and Metallurg Anosov during Cuban Missile Crisis 1962.jpg](https://commons.wikimedia.org/wiki/File:P-3A_VP-44_over_USS_Barry_(DD-933)_and_Metallurg_Anosov_during_Cuban_Missile_Crisis_1962.jpg), U.S. Navy, Public domain.*

### Nanuchka I (Project 1234)

*Surface ships · Soviet Union*

![Nanuchka I (Project 1234)](../figure/unita/nave.nanuchka_0.png)

![Nanuchka I (Project 1234)](../figure/unita/nave.nanuchka_1.png)

The small Project 1234 missile corvettes (Nanuchka I) displace just 660 tons but carry six P-120 Malakhit anti-ship missiles (SS-N-9), with a range of 110-120 km. Three diesels totaling 30,000 hp drive them to 32-35 knots; for self-defense they have Osa-M and a twin 57 mm gun. They have no sonar and no anti-submarine weapons. The Band Stand radar provides target designation for the SS-N-9s.

**In the game.** To you, submerged, it is harmless: in the game it has only passive listening and no anti-submarine weapon, but it threatens friendly ships. On ESM it is recognized by its Peel Pair surface radar. In sea state 6 it seeks shelter and slows down: that is the time to hit it, and one torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 59.3 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 12.6 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 35 kn | 33 kn | medium | dossier 01 §4.2 [WPNanu] |
| Draft | 2.70 m | 3.1 m | medium | dossier 01 §4.2 [WPNanu] |
| Propeller blades | 4 | - | medium | acustica.toml: 01 §3.2 (small) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 (small) |

**Sensors:** Peel Pair / Plank Shave, fire-control radar.

**Other typical weapons:** 6 P-120 Malakhit (SS-N-9); SA-N-4 (Osa-M); 2 × 57 mm AK-257.

**Sources:** dossier 01 §4.2 and §6.4 [WPNanu]; dossier 11 §1.2 and §2 [WPNAN]; dossier 21 §7.2; dossier 07 §6.4; acustica.toml (firme.nanuchka, suite.nanuchka); emettitori.toml (suite.nanuchka).

![Soviet Nanuchka class guided missile corvette.JPEG](../figure/foto/nave.nanuchka_0.jpg)

*Photo: [Soviet Nanuchka class guided missile corvette.JPEG](https://commons.wikimedia.org/wiki/File:Soviet_Nanuchka_class_guided_missile_corvette.JPEG), US Navy (autore non indicato), VIRIN DN-SN-86-00965, NARA 6406073, pubblico dominio.*

![Nanuchka-I DN-SC-88-09637.jpg](../figure/foto/nave.nanuchka_1.jpg)

*Photo: [Nanuchka-I DN-SC-88-09637.jpg](https://commons.wikimedia.org/wiki/File:Nanuchka-I_DN-SC-88-09637.jpg), US military, DN-SC-88-09637, pubblico dominio.*

![Nanuchka class corvette.JPG](../figure/foto/nave.nanuchka_2.jpg)

*Photo: [Nanuchka class corvette.JPG](https://commons.wikimedia.org/wiki/File:Nanuchka_class_corvette.JPG), US military, DN-ST-82-04639, NARA NN33300514, pubblico dominio.*

### Oceanographic research ship

*Surface ships · Soviet Union*

Oceanographic ships work for research institutes and fisheries: they measure the water, sound the bottom with echo sounders and lower instruments from the stern gantry. They are 50 to 100 meters long and make 10-14 knots, with a medium-speed diesel, a reduction gear and a controllable-pitch propeller, or with diesel-electric drive. The game's model is Johan Hjort of the Institute of Marine Research in Bergen, built in 1990: high hull with the shelter deck running to the transom, long three-deck superstructure, lattice mast behind the bridge, funnel with a radome and the A-frame aft. The real ship is 64.4 meters long; the game's class is 75 meters and about 2,450 tons (estimate). The ICES recommendations for quiet research ships date from 1995: in 1989 ships built for silence are still rare.

**In the game.** It is civilian and unarmed, and does not hunt submarines: in the game's traffic it has no sonar. On ships like Johan Hjort the engine dominates below 1 kHz, and with controllable pitch the shaft and blades turn at constant speed and do not reveal the speed. Modern measurements give research ships an average of 167 dB, less than a merchant ship but more than a fishing vessel. On ESM it has the civilian navigation radar like all the traffic; with a 5 meter draft, at periscope depth it can strike the sail.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 75 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/nave_ricerca/RAPPORTO.md |
| Beam | 14.2 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/nave_ricerca/RAPPORTO.md |
| Maximum speed | 15.4 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/nave_ricerca/RAPPORTO.md |
| Draft | 5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/nave_ricerca/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/nave_ricerca/RAPPORTO.md (classi.toml [nave_ricerca]; Adventfjorden photo); dossier 26 §1 (Veirs 2016); notes 26_note/rumore_navi.md §3 and §4 [Eurofleets2] [ICES CRR 209]; tools/pipeline/civili.py (TIPI nave_ricerca); acustica.toml (civili.nave_ricerca); emettitori.toml (suite.nave_ricerca); dossier 16 §2.7.

![Johan Hjort IMG 7563 Adventfjorden.JPG](../figure/foto/nave.nave_ricerca_0.jpg)

*Photo: [Johan Hjort IMG 7563 Adventfjorden.JPG](https://commons.wikimedia.org/wiki/File%3AJohan_Hjort_IMG_7563_Adventfjorden.JPG), Bjoertvedt, CC BY-SA 3.0.*

### Nimitz (CVN-68)

*Surface ships · United States*

![Nimitz (CVN-68)](../figure/unita/nave.nimitz_0.png)

![Nimitz (CVN-68)](../figure/unita/nave.nimitz_1.png)

The Nimitz class nuclear carriers (CVN-68) are the US Navy's largest ships: over 330 meters, about 95,000 tons, two A4W reactors on four shafts and more than 30 knots. They embark an air wing of 85-90 aircraft; for submarine hunting what counts is a squadron of 8-10 S-3 Vikings, covering the middle and outer zones, and six SH-3H helicopters with dipping sonar in the inner zone. In 1989 an Atlantic Fleet carrier may already have S-3Bs with the APS-137 radar. The ship has no sonar and defends itself with Sea Sparrow and Phalanx.

**In the game.** The carrier cannot hear you, but its screen can: dipping-sonar helicopters out to 15-20 miles, escorts and S-3s on sonobuoy fields farther out. Very loud, it can be heard from far away; estimates call for 3-6 heavyweight torpedoes to sink it, so you must slip in quietly under the screen and fire a salvo.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 332.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 40.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 30 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 11.3 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2 carriers/BB 170-180 |

**Sensors:** AN/SPS-10/67, AN/SPS-49, AN/SPS-48.

**Other typical weapons:** Sea Sparrow (Mk 29); 3-4 Phalanx; air wing: S-3 and SH-3H with Mk 46.

**Sources:** dossier 01 §4.1 and §8.2; dossier 17 §1, §2.2, §2.5 [HARPCVW] and §5.3; dossier 07 §6.1 and §6.4; dossier 11 §1.1; acustica.toml (firme.nimitz); emettitori.toml (suite.nimitz).

![A bow view of the nuclear-powered aircraft carrier USS DWIGHT D. EISENHOWER (CVN 69) underway off the coast of St. Thomas, Virgin Islands - DPLA - afe9b912](../figure/foto/nave.nimitz_0.jpg)

*Photo: [A bow view of the nuclear-powered aircraft carrier USS DWIGHT D. EISENHOWER (CVN 69) underway off the coast of St. Thomas, Virgin Islands - DPLA - afe9b912](https://commons.wikimedia.org/wiki/File:A_bow_view_of_the_nuclear-powered_aircraft_carrier_USS_DWIGHT_D._EISENHOWER_(CVN_69)_underway_off_the_coast_of_St._Thomas,_Virgin_Islands_-_DPLA_-_afe9b91218859664d7e31b76bb3079ca.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A starboard quarter view of the nuclear-powered aircraft carrier USS DWIGHT D. EISENHOWER (CVN 69) and the aircraft carrier USS INDENPENDENCE (CV 62) under](../figure/foto/nave.nimitz_1.jpg)

*Photo: [A starboard quarter view of the nuclear-powered aircraft carrier USS DWIGHT D. EISENHOWER (CVN 69) and the aircraft carrier USS INDENPENDENCE (CV 62) under](https://commons.wikimedia.org/wiki/File:A_starboard_quarter_view_of_the_nuclear-powered_aircraft_carrier_USS_DWIGHT_D._EISENHOWER_(CVN_69)_and_the_aircraft_carrier_USS_INDENPENDENCE_(CV_62)_underway._The_INDENPENDENCE_is_-_DPLA_-_72a4fdb119bf58e0f3c4009083cef756.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A port beam view of the nuclear-powered aircraft carrier USS THEODORE ROOSEVELT (CVN 71) underway - DPLA - 11918d1c1f8c8aa489083a5dc10c9b21.jpeg](../figure/foto/nave.nimitz_2.jpg)

*Photo: [A port beam view of the nuclear-powered aircraft carrier USS THEODORE ROOSEVELT (CVN 71) underway - DPLA - 11918d1c1f8c8aa489083a5dc10c9b21.jpeg](https://commons.wikimedia.org/wiki/File:A_port_beam_view_of_the_nuclear-powered_aircraft_carrier_USS_THEODORE_ROOSEVELT_(CVN_71)_underway_-_DPLA_-_11918d1c1f8c8aa489083a5dc10c9b21.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A starboard beam view of the nuclear-powered aircraft carrier USS THEODORE ROOSEVELT (CVN 71) underway - DPLA - da85f279b68fda546efbfe8777a1c8e8.jpeg](../figure/foto/nave.nimitz_3.jpg)

*Photo: [A starboard beam view of the nuclear-powered aircraft carrier USS THEODORE ROOSEVELT (CVN 71) underway - DPLA - da85f279b68fda546efbfe8777a1c8e8.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_beam_view_of_the_nuclear-powered_aircraft_carrier_USS_THEODORE_ROOSEVELT_(CVN_71)_underway_-_DPLA_-_da85f279b68fda546efbfe8777a1c8e8.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A port bow view of the nuclear-powered aircraft carrier CARL VINSON (CVN-70) underway off the coast of Virginia during sea trials prior to commissioning -](../figure/foto/nave.nimitz_4.jpg)

*Photo: [A port bow view of the nuclear-powered aircraft carrier CARL VINSON (CVN-70) underway off the coast of Virginia during sea trials prior to commissioning -](https://commons.wikimedia.org/wiki/File:A_port_bow_view_of_the_nuclear-powered_aircraft_carrier_CARL_VINSON_(CVN-70)_underway_off_the_coast_of_Virginia_during_sea_trials_prior_to_commissioning_-_DPLA_-_22115155fc6cccbf34d341502d3d2117.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Oliver Hazard Perry (FFG-7)

*Surface ships · United States*

![Oliver Hazard Perry (FFG-7)](../figure/unita/nave.perry_0.png)

![Oliver Hazard Perry (FFG-7)](../figure/unita/nave.perry_1.png)

The Oliver Hazard Perry class (FFG-7) frigates were built in large numbers as low-cost escorts for convoys and amphibious groups: two LM2500 gas turbines on a single shaft, 29 knots. They carry the medium-frequency SQS-56 hull sonar and, on the LAMPS III ships, the SQR-19 towed array and two SH-60B helicopters, which are their most dangerous anti-submarine weapon. Their own weapons are the Mk 13 launcher (SM-1 and Harpoon missiles), the 76 mm gun and the Mk 32 tubes for Mk 46 lightweight torpedoes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 135.6 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 13.7 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 29 kn | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 6.7 m | - | high | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 frigates 150-170, Prairie-Masker -10 |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2 frigates 150-170, Prairie-Masker -10 |

**Sensors:** AN/SQS-53, AN/SQS-56, AN/SPS-55, Mk 92 CAS, AN/SPS-49, fire-control radar.

**Sources:** dossier 01 §4.1 (table of US ships); dossier 17 §2.1-2.2 (LAMPS III).

![A port beam view of the guided missile frigate USS NICHOLAS (FFG 47) underway - DPLA - 42a831060da1fe7e805c65ac7202a866.jpeg](../figure/foto/nave.perry_0.jpg)

*Photo: [A port beam view of the guided missile frigate USS NICHOLAS (FFG 47) underway - DPLA - 42a831060da1fe7e805c65ac7202a866.jpeg](https://commons.wikimedia.org/wiki/File:A_port_beam_view_of_the_guided_missile_frigate_USS_NICHOLAS_(FFG_47)_underway_-_DPLA_-_42a831060da1fe7e805c65ac7202a866.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A bow view of the guided missile frigate SIMPSON (FFG 56) underway off the coast of New England prior to its commissioning - DPLA - 56e300e9537b49cca946f41](../figure/foto/nave.perry_1.jpg)

*Photo: [A bow view of the guided missile frigate SIMPSON (FFG 56) underway off the coast of New England prior to its commissioning - DPLA - 56e300e9537b49cca946f41](https://commons.wikimedia.org/wiki/File:A_bow_view_of_the_guided_missile_frigate_SIMPSON_(FFG_56)_underway_off_the_coast_of_New_England_prior_to_its_commissioning_-_DPLA_-_56e300e9537b49cca946f416175d4845.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![A port quarter view of the guided missile frigate ELROD (FFG 55) underway off the coast of New England prior to its commissioning - DPLA - 18734f1a25373448](../figure/foto/nave.perry_2.jpg)

*Photo: [A port quarter view of the guided missile frigate ELROD (FFG 55) underway off the coast of New England prior to its commissioning - DPLA - 18734f1a25373448](https://commons.wikimedia.org/wiki/File:A_port_quarter_view_of_the_guided_missile_frigate_ELROD_(FFG_55)_underway_off_the_coast_of_New_England_prior_to_its_commissioning_-_DPLA_-_18734f1a253734482c608db606c68175.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Oslo (F300)

*Surface ships · Norway*

The five Norwegian Oslo class frigates (1966-67) come from a design derived from the American Dealeys: about 1,750 tons at full load and 96.6 meters long, one steam turbine with two boilers on a single shaft, 20,000 shp and 25 knots. Against submarines they have the SQS-36 hull sonar and the Terne III ASW rocket launcher ahead of the bridge; against aircraft and ships, Sea Sparrow, Penguin missiles and twin 76 mm mounts. In 1989 three ships out of five still carry two twin mounts, while Trondheim and Narvik have already replaced one with a Bofors 40/70 and Stavanger does so in June. The new TSM 2633 sonar, hull-mounted and variable depth, arrives between 1987 and 1991, but it is not known which ships already had it in 1989. In late April 1983, at the mouth of the Hardangerfjord, Norwegian frigates fired rockets and depth charges at a suspected submarine and found only an oil slick.

**In the game.** In the game it listens with the SQS-36, passive between 3.5 and 10 kHz, and pings at 13 kHz and 218 dB every 15 seconds: a high-frequency sonar, less powerful than the American ones. It has no torpedoes and no helicopter; the Terne III fires only between 425 and 1,600 meters, with six salvos in all, and the twin 76 mm mounts hit a periscope out to 4 km. Stay beyond 2 km and below periscope depth: outside that band it has no way to hit you. It is easy to hear, 140 dB at 5 knots with the turbine at 98 Hz and the reduction gear at 196, and one torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 96.6 m | - | medium | extracted/navi/oslo/RAPPORTO.md |
| Beam | 11.2 m | - | medium | extracted/navi/oslo/RAPPORTO.md |
| Maximum speed | 25 kn | - | medium | extracted/navi/oslo/RAPPORTO.md |
| Draft | 5.5 m | - | medium | extracted/navi/oslo/RAPPORTO.md |
| Propeller blades | 5 | - | medium | acustica.toml: 35: Norwegian frigate (modified Dealey), 1,760 t, steam turbine on 1 shaft, 20,000 shp, 25 knots |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 35: Norwegian frigate (modified Dealey), 1,760 t, steam turbine on 1 shaft, 20,000 shp, 25 knots |

**Sensors:** DRBV 22, civilian navigation radar (X + S), fire-control radar.

**Other typical weapons:** Terne III; 2 twin 76 mm/50 Mk 33 (one twin mount and a Bofors 40/70 on Trondheim and Narvik); Sea Sparrow (Mk 29); 6 Penguin; 6 × 324 mm tubes.

**Sources:** extracted/navi/oslo/RAPPORTO.md; dossier 35 §1 and §2; dossier 36 §1 and §3 [NP-Oslo]; dossier 23 E12 [CSM83N] [CIMSEC]; dossier 07 §6.4; acustica.toml (firme.oslo, suite.oslo, sensori.sqs36, sensori.sqs36_attivo, emissioni.sqs36_attivo); emettitori.toml (suite.oslo); artiglieria.toml (classi.oslo, pezzi.mk33); engine/missioni/src/missione.cpp (fascia_lanciarazzi, salve_asw_classe); libretto.toml [oslo].

![Frigate knm trondheim.jpg](../figure/foto/nave.oslo_0.jpg)

*Photo: [Frigate knm trondheim.jpg](https://commons.wikimedia.org/wiki/File%3AFrigate_knm_trondheim.jpg), OS2 John Bouvia, USN, pubblico dominio.*

### Coastal fishing boat (longliner, gillnetter)

*Surface ships · neutral*

The coastal fishing boat is the smallest fishing vessel in the traffic: longliners, which set long lines loaded with hooks, and boats with gillnets, fixed on the bottom close inshore. They are 15 to 45 meters long and make 9-12 knots with a high-speed diesel and a reduction gear. The game's model is the Argentine longliner Argenova XXI: high forecastle, deckhouse and wheelhouse forward, tower mast with antennas, knuckle-boom crane amidships and a gantry aft; the class is 30 meters and about 360 tons (estimate). Boats like these are found in almost every theater: gillnets in Kiel Bay and around Bornholm, Faroese longliners on the islands' shelf and Spaniards on the Gran Sol, the Japanese boats of Nemuro around Kunashir.

**In the game.** It is civilian, small and outside the rules of engagement. At work it moves slowly or almost stops, and it is hard to hear: modern measurements give fishing vessels an average of 164 dB, with a very wide spread, and the high-speed diesel puts its lines higher than those of merchant ships. In the game it does not tow a trawl and does not catch the towed array. The danger is collision: at periscope depth any ship can strike the sail, and a boat like this can easily go unheard. On ESM it has the civilian navigation radar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 30 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/peschereccio_costiero/RAPPORTO.md |
| Beam | 7.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/peschereccio_costiero/RAPPORTO.md |
| Maximum speed | 13.2 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/peschereccio_costiero/RAPPORTO.md |
| Draft | 3 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/peschereccio_costiero/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/peschereccio_costiero/RAPPORTO.md (classi.toml [peschereccio_costiero]; Argenova XXI photo); dossier 26 §1 (Veirs 2016); notes 26_note/rumore_navi.md §3; notes 26_note/rotte_traffico.md §0, §3.3, §4.4, §6.3, §7.3; tools/pipeline/civili.py (TIPI peschereccio_costiero); acustica.toml (civili.peschereccio_costiero); emettitori.toml (suite.peschereccio_costiero); dossier 16 §2.7.

![Longliner Argenova-XXI.jpg](../figure/foto/nave.peschereccio_costiero_0.jpg)

*Photo: [Longliner Argenova-XXI.jpg](https://commons.wikimedia.org/wiki/File%3ALongliner_Argenova-XXI.jpg), GeSHaFish, CC BY-SA 3.0.*

### Distant-water trawler (Atlantic Peace, 1987)

*Surface ships · neutral*

![Distant-water trawler (Atlantic Peace, 1987)](../figure/unita/nave.peschereccio_0.png)

![Distant-water trawler (Atlantic Peace, 1987)](../figure/unita/nave.peschereccio_1.png)

The game's deep-sea trawler is Atlantic Peace, a 1987 stern trawler: blue hull with a white band, high forecastle, bridge forward and, aft, the gantry over the stern ramp down which the net goes into the sea. 57 meters long and 13 in beam, about 2,000 tons at full load, one diesel on a controllable-pitch propeller: 14 knots. Ships like this fished in the Norwegian Sea and the Barents Sea, where the submarines patrolled.

**In the game.** It is a civilian ship, outside the rules of engagement. Between 2 and 5 knots it is at work: it tows the trawl at nearly full power, with its warps vibrating and its winches running, and makes a lot of noise. The danger is the net, hundreds of meters astern: in the 1980s British submarines snagged about fifteen, and in 1990 Antares sank with four men. Keep clear of its wake.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 57 m | - | low | extracted/navi/peschereccio/RAPPORTO.md |
| Beam | 13 m | - | low | extracted/navi/peschereccio/RAPPORTO.md |
| Maximum speed | 14 kn | - | low | extracted/navi/peschereccio/RAPPORTO.md |
| Draft | 5 m | - | low | extracted/navi/peschereccio/RAPPORTO.md |
| Propeller blades | 0 | - | medium | acustica.toml: ESTIMATE: stern trawler, 4000 hp diesel, controllable pitch; working at 2-5.5 kn (kit, extracted/navi/peschereccio) |
| Cavitation onset | 6 kn | - | medium | acustica.toml: ESTIMATE: stern trawler, 4000 hp diesel, controllable pitch; working at 2-5.5 kn (kit, extracted/navi/peschereccio) |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/peschereccio/RAPPORTO.md (classi.toml [peschereccio]; CC0 photo, 2012); dossier 16 §1.3 [WP-Antares]; acustica.toml (firme.peschereccio).

![Trawler Atlantic Peace (5).jpg](../figure/foto/nave.peschereccio_0.jpg)

*Photo: [Trawler Atlantic Peace (5).jpg](https://commons.wikimedia.org/wiki/File:Trawler_Atlantic_Peace_(5).jpg), Tvabutzku1234, CC0.*

![Trawler Atlantic Peace (4).jpg](../figure/foto/nave.peschereccio_1.jpg)

*Photo: [Trawler Atlantic Peace (4).jpg](https://commons.wikimedia.org/wiki/File:Trawler_Atlantic_Peace_(4).jpg), Tvabutzku1234, CC0.*

![Trawler Atlantic Peace (1).jpg](../figure/foto/nave.peschereccio_2.jpg)

*Photo: [Trawler Atlantic Peace (1).jpg](https://commons.wikimedia.org/wiki/File:Trawler_Atlantic_Peace_(1).jpg), Tvabutzku1234, CC0.*

### Tanker (Sea Isle City, 1981)

*Surface ships · neutral*

![Tanker (Sea Isle City, 1981)](../figure/unita/nave.petroliera_0.png)

![Tanker (Sea Isle City, 1981)](../figure/unita/nave.petroliera_1.png)

The game's tanker is Sea Isle City, built in 1981 by Mitsubishi for the Kuwait Oil Tanker Company: a medium-size crude carrier, almost 97,000 tons deadweight, with superstructure and machinery aft. In 1987 it was reflagged under the US flag for Operation Earnest Will, and on 16 October of that year an Iranian Silkworm missile hit its bridge. In the Gulf “Tanker War” (1980-88) tankers made up 61% of the ships attacked, but fewer than a quarter of those hit were lost.

**In the game.** Unarmed and without sonar, it is the loudest ship in the game (up to 186 dB): its roar can mask a submarine sailing close by. Loaded, it is very hard to sink (2-4 heavyweight torpedoes), because crude weighs almost as much as water; in ballast, its vapor-filled tanks can explode.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 231.8 m | - | medium | extracted/navi/petroliera/RAPPORTO.md |
| Beam | 44 m | - | medium | extracted/navi/petroliera/RAPPORTO.md |
| Maximum speed | 16 kn | in the 1989 game: 15 kn | low | dossier 01 §4.4 |
| Draft | 14 m | - | medium | extracted/navi/petroliera/RAPPORTO.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 tankers 180-190 |
| Cavitation onset | 6 kn | - | medium | acustica.toml: 01 §3.2 tankers 180-190 |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/petroliera/RAPPORTO.md (classi.toml [petroliera]); dossier 07 §5.1-5.3 [CSIS] [Strauss]; dossier 07 §6.4; dossier 01 §4.4; acustica.toml (firme.petroliera).

![MV Sea Isle City 1987.jpg](../figure/foto/nave.petroliera_0.jpg)

*Photo: [MV Sea Isle City 1987.jpg](https://commons.wikimedia.org/wiki/File:MV_Sea_Isle_City_1987.jpg), PH2 Tolliver (USN), pubblico dominio.*

### Coastal tanker and chemical tanker

*Surface ships · neutral*

Coastal tankers, product tankers and chemical tankers carry fuels and chemicals between refineries and ports; together with the large tankers, tank ships are between 15 and 25% of through traffic in the 1980s. From 60 to 180 meters long, they make 12-15 knots on a single propeller, with a slow-speed two-stroke diesel or, as in the game, a medium-speed diesel with a reduction gear. The game's class is 120 by 19.2 meters, with a 7.5 meter draft and about 12,100 tons (estimate). The game's model comes from a photograph of a small product tanker, Pegasus, brought to the class dimensions: forecastle and foremast, the low deck with the catwalk and the cargo piping, the manifold crane, and aft the four-deck superstructure with the radar mast and the funnel.

**In the game.** It is civilian and unarmed, with no sonar, and one of the commonest ships on the shipping lanes. Measured chemical tankers have their energy below 100 Hz and are a little louder than other tank ships above 500 Hz. In the damage model it is a tanker, divided into 19 watertight cells. With a 7.5 meter draft, at periscope depth it can strike the sail; on ESM it has the civilian navigation radar like all the traffic.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 120 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/petroliera_costiera/RAPPORTO.md |
| Beam | 19.2 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/petroliera_costiera/RAPPORTO.md |
| Maximum speed | 16.5 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/petroliera_costiera/RAPPORTO.md |
| Draft | 7.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/petroliera_costiera/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/petroliera_costiera/RAPPORTO.md (classi.toml [petroliera_costiera]; modeled on the Pegasus); notes 26_note/rumore_navi.md §1.5 [McKenna 2012] and §3; notes 26_note/rotte_traffico.md §0; tools/pipeline/civili.py (TIPI petroliera_costiera); acustica.toml (civili.petroliera_costiera); emettitori.toml (suite.petroliera_costiera); manual E2 (ship hulls); dossier 16 §2.7.

![Tanker Pegasus.jpg](../figure/foto/nave.petroliera_costiera_0.jpg)

*Photo: [Tanker Pegasus.jpg](https://commons.wikimedia.org/wiki/File%3ATanker_Pegasus.jpg), Tvabutzku1234, CC0.*

### Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk)

*Surface ships · neutral*

![Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk)](../figure/unita/nave.cargo_0.png)

![Container ship (Cpl. Louis J. Hauge Jr., ex Estelle Maersk)](../figure/unita/nave.cargo_1.png)

The game's container ship is Cpl. Louis J. Hauge Jr. (T-AK 3000), formerly Estelle Maersk: one of five container and ro-ro ships built for Maersk by the Odense yard in 1979-80. From 1984 the Military Sealift Command charters them as prepositioning ships, with civilian Maersk crews. Black hull, white superstructure aft with a helicopter deck, three crane towers and containers on deck; 230 meters long, it makes 16.4 knots.

**In the game.** Unarmed and slow, it is very easy to hear (up to 183 dB) and its navigation radar is always on. The large vehicle decks without bulkheads expose it to rapid flooding and capsizing: one or two heavyweight torpedoes should be enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 230.2 m | - | medium | extracted/navi/cargo/RAPPORTO.md |
| Beam | 27.4 m | - | medium | extracted/navi/cargo/RAPPORTO.md |
| Maximum speed | 18 kn | in the 1989 game: 16.4 kn | low | dossier 01 §4.4 |
| Draft | 10.5 m | - | medium | extracted/navi/cargo/RAPPORTO.md |
| Propeller blades | 6 | - | medium | acustica.toml: 01 §3.2 merchants 175-185 |
| Cavitation onset | 6 kn | - | medium | acustica.toml: 01 §3.2 merchants 175-185 |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/cargo/RAPPORTO.md (classi.toml [cargo]); dossier 07 §5.5 and §6.4; dossier 11 §1.3; acustica.toml (firme.cargo).

![A tug boat positions the vehicle cargo ship CPL. LOUIS J. HAUGE, JR. (T-AK-3000). The HAUGE, along with other maritime prepositioning ships, is scheduled t](../figure/foto/nave.cargo_0.jpg)

*Photo: [A tug boat positions the vehicle cargo ship CPL. LOUIS J. HAUGE, JR. (T-AK-3000). The HAUGE, along with other maritime prepositioning ships, is scheduled t](https://commons.wikimedia.org/wiki/File:A_tug_boat_positions_the_vehicle_cargo_ship_CPL._LOUIS_J._HAUGE,_JR._(T-AK-3000)._The_HAUGE,_along_with_other_maritime_prepositioning_ships,_is_scheduled_to_transport_equipment_that_-_DPLA_-_f36a97bd60156de27bd8f410c50fd827.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![1ST LT. ALEX BONNYMAN JR. (T-AK-3003).jpg](../figure/foto/nave.cargo_1.jpg)

*Photo: [1ST LT. ALEX BONNYMAN JR. (T-AK-3003).jpg](https://commons.wikimedia.org/wiki/File:1ST_LT._ALEX_BONNYMAN_JR._(T-AK-3003).jpg), U.S. Navy's Military Sealift Command, pubblico dominio.*

![USNS PVT. HARRY FISHER (T-AK 3004).jpg](../figure/foto/nave.cargo_2.jpg)

*Photo: [USNS PVT. HARRY FISHER (T-AK 3004).jpg](https://commons.wikimedia.org/wiki/File:USNS_PVT._HARRY_FISHER_(T-AK_3004).jpg), U.S. Navy's Military Sealift Command, pubblico dominio.*

![USNS PVT. HARRY FISHER (T-AK 3004) underway.jpg](../figure/foto/nave.cargo_3.jpg)

*Photo: [USNS PVT. HARRY FISHER (T-AK 3004) underway.jpg](https://commons.wikimedia.org/wiki/File:USNS_PVT._HARRY_FISHER_(T-AK_3004)_underway.jpg), U.S. Navy's Military Sealift Command, pubblico dominio.*

![An aerial starboard quarter view of the maritime prepositioning ship SS PFC. WILLIAM B. BAUGH JR. (T-AK-3001) being maneuvered by tugs - DPLA - 42a4ca71c7e](../figure/foto/nave.cargo_4.jpg)

*Photo: [An aerial starboard quarter view of the maritime prepositioning ship SS PFC. WILLIAM B. BAUGH JR. (T-AK-3001) being maneuvered by tugs - DPLA - 42a4ca71c7e](https://commons.wikimedia.org/wiki/File:An_aerial_starboard_quarter_view_of_the_maritime_prepositioning_ship_SS_PFC._WILLIAM_B._BAUGH_JR._(T-AK-3001)_being_maneuvered_by_tugs_-_DPLA_-_42a4ca71c7edc3ded7d6527c1e7716ea.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Bulk carrier

*Surface ships · neutral*

Bulk carriers carry loose cargo, such as ore and grain, in holds under large hatches; in the 1980s their fleet grows while tankers decline. They are 150 to 300 meters long and make 13-15 knots with a slow-speed two-stroke diesel in direct drive on a single propeller. The best studied is Overseas Harriette, 173 meters, built in 1978 by Hitachi Zosen: at 16 knots it radiates about 192 dB; at 8 knots its noise comes from the machinery, at 16 from propeller cavitation. The game's model is a geared bulk carrier, five holds and four pedestal cranes on the centerline, forecastle forward and superstructure aft, a profile that has not changed since the 1980s; the class is 225 meters, with a 12 meter draft and about 60,000 tons (estimate).

**In the game.** It is civilian and unarmed, and among the noisiest ships: measured bulk carriers are between 184 and 187 dB, with a sharp peak near 100 Hz. With a direct-drive diesel the engine firing follows the shaft, and its ratio to the blade line stays fixed at every speed: it is a clue for classification. It already cavitates at 7-10 knots, so at service speed it shows its modulation on DEMON. With a 12 meter draft, at periscope depth it can strike not only the sail but the top of the hull: if it passes over you, go deep. On ESM it has the civilian navigation radar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 225 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/portarinfuse/RAPPORTO.md |
| Beam | 33.8 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/portarinfuse/RAPPORTO.md |
| Maximum speed | 16.5 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/portarinfuse/RAPPORTO.md |
| Draft | 12 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/portarinfuse/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/portarinfuse/RAPPORTO.md (classi.toml [portarinfuse]; Bulk Destiny photo); dossier 26 §1; notes 26_note/rumore_navi.md §1.5 [McKenna 2012], §1.7 [Hildebrand 2009], §2.1 [Arveson and Vendittis 2000], §3, §4; tools/pipeline/civili.py (TIPI portarinfuse); acustica.toml (civili.portarinfuse); emettitori.toml (suite.portarinfuse); manual C4 §2.10; dossier 16 §2.7.

![2023-05-26 BULK DESTINY - IMO 9781994.jpg](../figure/foto/nave.portarinfuse_0.jpg)

*Photo: [2023-05-26 BULK DESTINY - IMO 9781994.jpg](https://commons.wikimedia.org/wiki/File%3A2023-05-26_BULK_DESTINY_-_IMO_9781994.jpg), Gordon Leggett, CC BY-SA 4.0.*

### Ocean-going tug

*Surface ships · neutral*

Ocean-going tugs tow ships on the open sea and assist them out of harbors and canals. They have two propellers, often in a Kort nozzle, driven by two or more diesels through reduction gears: in the United States two EMD 645s of 3,000-4,200 horsepower in all were common, in Europe Voith-Schneider and Schottel propulsors. The game's model comes from a 1983 photograph of a US Navy Powhatan-class fleet tug (T-ATF, 73.2 meters): high forecastle, bridge forward, funnel with mast and a long low working deck aft. The game's class is a smaller tug with the same profile, 50 meters and about 1,800 tons (estimate), making 11-15 knots.

**In the game.** It is civilian and unarmed, but noisy for its size: measurements give tugs an average of 170 dB, more than fishing and research vessels, and at full bollard pull the propeller cavitates even when stationary; in the game it already cavitates at 4-7 knots. For a submarine the danger is the tow line: on June 14, 1989, off Long Beach, USS Houston snagged the tow line of the tug Barcona, which sank with one dead. On ESM it has the civilian navigation radar like all the traffic.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 50 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rimorchiatore/RAPPORTO.md |
| Beam | 13.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rimorchiatore/RAPPORTO.md |
| Maximum speed | 16.5 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rimorchiatore/RAPPORTO.md |
| Draft | 5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rimorchiatore/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/rimorchiatore/RAPPORTO.md (classi.toml [rimorchiatore]; Powhatan photo, 1983); dossier 26 §1 (Veirs 2016; +13 dB correction); notes 26_note/rumore_navi.md §3 [tugboatinformation] and §4; tools/pipeline/civili.py (TIPI rimorchiatore); acustica.toml (civili.rimorchiatore); emettitori.toml (suite.rimorchiatore); dossier 16 §1.3 [PT89].

![USNS Powhatan port side.jpg](../figure/foto/nave.rimorchiatore_0.jpg)

*Photo: [USNS Powhatan port side.jpg](https://commons.wikimedia.org/wiki/File%3AUSNS_Powhatan_port_side.jpg), Don S. Montgomery, pubblico dominio.*

### Diesel-electric icebreaker

*Surface ships · Soviet Union*

Icebreakers open the routes through frozen seas in winter. In the 1980s the USSR has the nuclear units based at Murmansk and about a hundred smaller diesel icebreakers and ice-strengthened merchant ships, built in the USSR and Finland between 1959 and 1989. The game's model is the Kapitan Sorokin class (1977-1981), four units: Kapitan Sorokin, Nikolayev, Dranitsyn and Khlebnikov, the last of them working in the Sea of Okhotsk. They have an icebreaking bow, the white accommodation block with the bridge on top, the funnel and a crane on the forecastle, and they are diesel-electric: six diesel generators totaling 18 MW feed three DC motors on three shafts. The game's class is 130 by 26 meters, with a 9.5 meter draft, about 15,000 tons (estimate) and 14-19 knots in service.

**In the game.** It is a very loud source: in reality, breaking ice raises its noise by about 10 dB between 20 Hz and 2 kHz, and when ramming or going astern cavitation reaches 190-203 dB. It is often not alone: in the Barents Sea it passes from November to June on the routes to the White Sea and the Northern Sea Route, often leading a convoy of merchant ships, and in the Baltic it appears from January to March. The diesel generators run at fixed revolutions, on a 50 Hz supply, and do not reveal the speed; on ESM it has the civilian navigation radar. With a 9.5 meter draft, at periscope depth it can strike the top of the hull.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 130 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rompighiaccio/RAPPORTO.md |
| Beam | 26 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rompighiaccio/RAPPORTO.md |
| Maximum speed | 20.9 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rompighiaccio/RAPPORTO.md |
| Draft | 9.5 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/rompighiaccio/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/rompighiaccio/RAPPORTO.md (classi.toml [rompighiaccio]; Kapitan Dranitsyn photo, 2006); notes 26_note/rumore_navi.md §1.7 [DOSITS] and §3; notes 26_note/rotte_traffico.md §4.5 and §5.4 [USNI 1999]; manual E10 §2.1; tools/pipeline/civili.py (TIPI rompighiaccio); acustica.toml (civili.rompighiaccio); emettitori.toml (suite.rompighiaccio); dossier 16 §2.7.

![KAPITAN DRANITSYN Icebreaker.jpg (raddrizzata)](../figure/foto/nave.rompighiaccio_0.jpg)

*Photo: [KAPITAN DRANITSYN Icebreaker.jpg (raddrizzata)](https://commons.wikimedia.org/wiki/File%3AKAPITAN_DRANITSYN_Icebreaker.jpg), Mike Dunn, NC State Museum of Natural Sciences, pubblico dominio.*

### Sacramento (AOE-1)

*Surface ships · United States*

![Sacramento (AOE-1)](../figure/unita/nave.sacramento_0.png)

![Sacramento (AOE-1)](../figure/unita/nave.sacramento_1.png)

The Sacramento class fast combat support ships (AOE-1) are large support vessels: 241 meters, about 53,600 tons at full load, 100,000 hp steam turbines and 26 knots, with about 600 men. They embark two UH-46 helicopters. They have no sonar; for defense they rely on Sea Sparrow and two Phalanx.

**In the game.** A big, slow and noisy ship (177 dB at full speed) with no sonar: an easy target once you get past the escort screen, which, however, never leaves it alone.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 241 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 33 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 26 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 11.6 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2 |

**Sensors:** AN/SPS-10/67, AN/SPS-40.

**Other typical weapons:** Sea Sparrow; 2 Phalanx.

**Sources:** dossier 01 §4.1 and §8.2; dossier 11 §1.1 [WPSAC]; acustica.toml (firme.sacramento); classi.toml [sacramento].

![USS Sacramento (AOE-1) underway in 1988.jpg](../figure/foto/nave.sacramento_0.jpg)

*Photo: [USS Sacramento (AOE-1) underway in 1988.jpg](https://commons.wikimedia.org/wiki/File:USS_Sacramento_(AOE-1)_underway_in_1988.jpg), PH3 John Cross, USN (U.S. DefenseImagery VIRIN DN-SC-93-01179), pubblico dominio.*

![USS Camden (AOE-2) underway in August 1987.jpeg](../figure/foto/nave.sacramento_1.jpg)

*Photo: [USS Camden (AOE-2) underway in August 1987.jpeg](https://commons.wikimedia.org/wiki/File:USS_Camden_(AOE-2)_underway_in_August_1987.jpeg), Barrett, U.S. Navy, pubblico dominio.*

![USS Seattle (AOE-3) underway in October 1983.jpeg](../figure/foto/nave.sacramento_2.jpg)

*Photo: [USS Seattle (AOE-3) underway in October 1983.jpeg](https://commons.wikimedia.org/wiki/File:USS_Seattle_(AOE-3)_underway_in_October_1983.jpeg), PH2 Wujcik, U.S. Navy, pubblico dominio.*

![A starboard quarter view of the fast combat support ship USS SEATTLE (AOE 3) underway - DPLA - 87ff539207eb3b6b50766b05d3afa29a.jpeg](../figure/foto/nave.sacramento_3.jpg)

*Photo: [A starboard quarter view of the fast combat support ship USS SEATTLE (AOE 3) underway - DPLA - 87ff539207eb3b6b50766b05d3afa29a.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_quarter_view_of_the_fast_combat_support_ship_USS_SEATTLE_(AOE_3)_underway_-_DPLA_-_87ff539207eb3b6b50766b05d3afa29a.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center (NARA, College Park), pubblico dominio.*

### Slava (Project 1164)

*Surface ships · Soviet Union*

![Slava (Project 1164)](../figure/unita/nave.slava_0.png)

![Slava (Project 1164)](../figure/unita/nave.slava_1.png)

The Project 1164 guided-missile cruisers (Slava) are anti-ship vessels of about 11,500 tons at full load, 32 knots on gas turbines. They carry 16 large P-500 Bazalt missiles (SS-N-12), with 64 S-300F anti-air missiles, a twin 130 mm gun, two RBU-6000, ten 533 mm tubes and one helicopter. In 1989 three are in service: Slava (1982), Ustinov (1986) and Chervona Ukraina (1989). The sonar is the Titan-2T hull set with a variable-depth sonar.

**In the game.** It is armed mainly against ships: it has active sonar and RBUs, but no anti-submarine missiles. If it is escorting a group, the threat to you comes from its helicopter and nearby ships; one or two heavyweight torpedoes are enough for it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 186.4 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 20.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 32 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 8.4 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2 |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 01 §3.2 |

**Sensors:** MG-332 “Titan-2”, Don-2 / Don Kay / Palm Frond, Top Sail / Top Pair / Top Steer, fire-control radar.

**Other typical weapons:** 16 P-500 Bazalt (SS-N-12); 2 RBU-6000; 2 quintuple 533 mm tube mounts; S-300F (SA-N-6).

**Sources:** dossier 01 §4.2, §6.4 and §7.3 [WPSlava]; dossier 11 §1.2 [WPSLAVA]; dossier 07 §6.4; acustica.toml (firme.slava, suite.slava).

![A starboard bow view of the Soviet guided missile cruiser SLAVA underway. (SUBSTANDARD) - DPLA - 4faaa449a2d7f0872400c52d0e581bd5.jpeg](../figure/foto/nave.slava_0.jpg)

*Photo: [A starboard bow view of the Soviet guided missile cruiser SLAVA underway. (SUBSTANDARD) - DPLA - 4faaa449a2d7f0872400c52d0e581bd5.jpeg](https://commons.wikimedia.org/wiki/File:A_starboard_bow_view_of_the_Soviet_guided_missile_cruiser_SLAVA_underway._(SUBSTANDARD)_-_DPLA_-_4faaa449a2d7f0872400c52d0e581bd5.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![Slava-Cruiser-DN-SC-86-03642.JPEG](../figure/foto/nave.slava_1.jpg)

*Photo: [Slava-Cruiser-DN-SC-86-03642.JPEG](https://commons.wikimedia.org/wiki/File:Slava-Cruiser-DN-SC-86-03642.JPEG), Camera Operator: PH1 PAUL D. GOODRICH, pubblico dominio.*

![ChervonaUkraina1990b.jpg](../figure/foto/nave.slava_2.jpg)

*Photo: [ChervonaUkraina1990b.jpg](https://commons.wikimedia.org/wiki/File:ChervonaUkraina1990b.jpg), Photographer's Name: UNKNOWN, pubblico dominio.*

![ChervonaUkraina1990a.jpg](../figure/foto/nave.slava_3.jpg)

*Photo: [ChervonaUkraina1990a.jpg](https://commons.wikimedia.org/wiki/File:ChervonaUkraina1990a.jpg), Photographer's Name: UNKNOWN, pubblico dominio.*

![Cruiser Chervona Ukrayina 1990.jpg](../figure/foto/nave.slava_4.jpg)

*Photo: [Cruiser Chervona Ukrayina 1990.jpg](https://commons.wikimedia.org/wiki/File:Cruiser_Chervona_Ukrayina_1990.jpg), USN, pubblico dominio.*

![MarshalUstinov1991Mayport.jpg](../figure/foto/nave.slava_5.jpg)

*Photo: [MarshalUstinov1991Mayport.jpg](https://commons.wikimedia.org/wiki/File:MarshalUstinov1991Mayport.jpg), Photographer's Name: Don S. Montgomery, pubblico dominio.*

### Spruance (DD-963)

*Surface ships · United States*

![Spruance (DD-963)](../figure/unita/nave.spruance_0.png)

![Spruance (DD-963)](../figure/unita/nave.spruance_1.png)

In 1989 the Spruance class destroyers (DD-963) are the ships that have taken the place of the old Forrest Shermans, stricken in 1982-83. Almost 172 meters long, they make 32.5 knots on LM2500 gas turbines and carry the Prairie-Masker system, which blows air around the hull and the propeller blades to damp the machinery lines. The bow sonar is the SQS-53; from fiscal year 1987 two ships receive the SQR-19 towed array, tested in 1982 aboard Moosbrugger, and the flight deck can take SH-60B helicopters. For air defense they have Sea Sparrow and the SPS-40 radar.

**In the game.** In the game it is acoustically a twin of the Kidd: SQS-53 in passive and a 235 dB active mode that can be heard far away. In sea state 5 it still holds 28 knots, but in heavy seas and above 18 knots its bow sonar becomes almost useless. For an 8,000-ton ship one or two heavyweight torpedoes are needed.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 171.7 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Beam | 16.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Maximum speed | 32.5 kn | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Draft | 8.8 m | - | medium | docs/ricerca/01_piattaforme_e_armi.md |
| Propeller blades | 5 | - | medium | acustica.toml: 01 §3.2, gas turbines, Prairie-Masker |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 01 §3.2, gas turbines, Prairie-Masker |

**Sensors:** AN/SQS-53, AN/SPS-55, AN/SPQ-9, AN/SPS-40, fire-control radar.

**Other typical weapons:** Sea Sparrow (RIM-7M, Mk 29); SH-60B LAMPS III with Mk 46 (embarkation estimated).

**Sources:** dossier 01 §1 (anachronisms: Forrest Sherman); dossier 09 §5.1 [Masker]; dossier 02 §1.5 [SQS53]; dossier 04 §4 and §7 [FI-SQR19]; dossier 17 §2.1; dossier 05 §4.1; dossier 11 §1.1 [WPSPS40] [WPSPRU]; dossier 21 §7.2; dossier 07 §3.3 and §6.4; classi.toml [spruance]; acustica.toml (firme.spruance, suite.spruance).

![US Navy 330-CFD DN-SC-92-06798 Starboard beam view of USS Leftwich (DD-984) underway.jpg](../figure/foto/nave.spruance_0.jpg)

*Photo: [US Navy 330-CFD DN-SC-92-06798 Starboard beam view of USS Leftwich (DD-984) underway.jpg](https://commons.wikimedia.org/wiki/File:US_Navy_330-CFD_DN-SC-92-06798_Starboard_beam_view_of_USS_Leftwich_(DD-984)_underway.jpg), National Museum of the U.S. Navy, pubblico dominio.*

![A port beam view of the destroyer USS CARON (DD 970) underway - DPLA - bdf3dcc61f8b963b7225faa07207bbbd.jpeg](../figure/foto/nave.spruance_1.jpg)

*Photo: [A port beam view of the destroyer USS CARON (DD 970) underway - DPLA - bdf3dcc61f8b963b7225faa07207bbbd.jpeg](https://commons.wikimedia.org/wiki/File:A_port_beam_view_of_the_destroyer_USS_CARON_(DD_970)_underway_-_DPLA_-_bdf3dcc61f8b963b7225faa07207bbbd.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

![USS Ingersoll DD-990.jpg](../figure/foto/nave.spruance_2.jpg)

*Photo: [USS Ingersoll DD-990.jpg](https://commons.wikimedia.org/wiki/File:USS_Ingersoll_DD-990.jpg), U.S. Navy, pubblico dominio.*

![330-CFD-DN-SC-83-06747 (21910535349).jpg](../figure/foto/nave.spruance_3.jpg)

*Photo: [330-CFD-DN-SC-83-06747 (21910535349).jpg](https://commons.wikimedia.org/wiki/File:330-CFD-DN-SC-83-06747_(21910535349).jpg), National Museum of the U.S. Navy, pubblico dominio.*

![USS Oldendorf (DD-972) underway.jpg](../figure/foto/nave.spruance_4.jpg)

*Photo: [USS Oldendorf (DD-972) underway.jpg](https://commons.wikimedia.org/wiki/File:USS_Oldendorf_(DD-972)_underway.jpg), PHC KRISTOFFERSEN, pubblico dominio.*

### Stockholm (K11)

*Surface ships · Sweden*

The two Swedish Stockholm class corvettes, Stockholm and Malmö, enter service in 1985: 372 tons at full load and 50 meters long, with CODAG propulsion on three shafts, two MTU 16V396 diesels and an Allison 570 gas turbine, which drive them to 32 knots. They listen with the Simrad SA950 hull sonar, a high-frequency set, and with the TSM 2643 “Salmon” variable-depth sonar. The weapons are a Bofors 57/70 Mk 2 forward, a Bofors 40/70, eight RBS-15 anti-ship missiles, four 400 mm tubes and four nine-tube Elma anti-submarine grenade launchers. A few years earlier, in 1982, the Hårsfjärden hunt in the Stockholm archipelago had set off dozens of depth charges and some mines against an intruder that was never confirmed.

**In the game.** In the game it has two ears: the SA950 hull sonar, which listens between 10 and 25 kHz and pings at 24 kHz every 5 seconds, and the Salmon lowered astern, which listens between 3.5 and 10 kHz and pings at 12 kHz, down to 120 meters on 150 meters of cable. Like the other ships with a VDS it lowers the fish 30 meters below the layer and moves in sprints, but with less than 60 meters of water it does not lower it at all, and above 18 knots it must recover it. The Elmas remain a probability-based attack, like the Soviet RBUs; the 57 mm fires at a periscope out to 4 km and the 40 out to 2. It is quiet (135 dB at 5 knots, diesel lines at 31.7 and 63.3 Hz), but it is small: one torpedo is enough.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 50 m | - | medium | extracted/navi/stockholm/RAPPORTO.md |
| Beam | 7.5 m | - | medium | extracted/navi/stockholm/RAPPORTO.md |
| Maximum speed | 32 kn | - | medium | extracted/navi/stockholm/RAPPORTO.md |
| Draft | 3.3 m | - | medium | extracted/navi/stockholm/RAPPORTO.md |
| Propeller blades | 4 | - | medium | acustica.toml: 35: Swedish corvette, 372 t, CODAG on 3 shafts (2 MTU 16V396 and one Allison 570), 32 knots |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 35: Swedish corvette, 372 t, CODAG on 3 shafts (2 MTU 16V396 and one Allison 570), 32 knots |

**Sensors:** Sea Giraffe 50HC, civilian navigation radar (X + S), fire-control radar.

**Other typical weapons:** 8 RBS-15; 4 × 400 mm tubes; Elma ASW grenade launchers (4 × 9 tubes); Bofors 57/70 Mk 2; Bofors 40/70.

**Sources:** extracted/navi/stockholm/RAPPORTO.md; dossier 35 §1, §2 and §5; dossier 36 §1 and §3 [NP-Stockholm]; dossier 23 E15 [WP-SWE]; dossier 33 §2 and §3; dossier 07 §6.4; acustica.toml (firme.stockholm, suite.stockholm, sensori.sa950, sensori.salmon_vds, schiere.salmon_vds); emettitori.toml (suite.stockholm); artiglieria.toml (classi.stockholm, pezzi.bofors57, pezzi.bofors40); engine/missioni/src/missione_vds.cpp (SOTTO_STRATO_M, FONDALE_FILARE_M); libretto.toml [stockholm].

![HMS Stockholm.JPG](../figure/foto/nave.stockholm_0.jpg)

*Photo: [HMS Stockholm.JPG](https://commons.wikimedia.org/wiki/File%3AHMS_Stockholm.JPG), Marcusroos, CC BY-SA 3.0.*

### Ticonderoga (CG-47)

*Surface ships · United States*

The Ticonderoga class guided-missile cruisers (CG-47) carry the Aegis system, with the fixed panels of the SPY-1A radar, on the hull and machinery of the Spruance: 172.5 meters, about 9,600-10,000 tons, four LM2500 gas turbines on two shafts for 80,000 shp and 30-32.5 knots, with Prairie-Masker blowing air over hull and blades. At the end of 1989 fifteen are in service, from CG-47 to CG-62, and they serve as Aegis escorts for the carrier groups. The sonar changes from ship to ship: the first seven have the SQS-53A, CG-54 and CG-55 add the SQR-19 array, and from CG-56 on there is the SQQ-89 system with the SQS-53B and SQR-19. The weapons include two 127 mm guns, Harpoons, two Phalanx, Mk 26 launchers or vertical launchers, and one or two SH-60B helicopters (LAMPS III).

**In the game.** In the game it is acoustically a Spruance: 138 dB at 5 knots and 168 at 32, with the turbine at 121 Hz and the reduction gear at 181.5. It listens with the SQS-53 and the SQR-19, which in the game the whole class has: 242 meters of array on 1,700 of cable, down to 360 meters, which makes it dangerous at long range and below the layer too. ASROC drops a Mk 46 out to 9 km, the SH-60B launches down your bearing up to sea state 5, and the SPS-55 detects a periscope at about 9 km in sea state 2. On ESM it is recognized by the SPY-1A, which has a distinctive signature; one or two heavyweight torpedoes are needed to sink it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 172.5 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Beam | 16.8 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Maximum speed | 32.5 kn | - | medium | docs/ricerca/32_firme_lotto2.md |
| Draft | 10.2 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Propeller blades | 5 | - | medium | acustica.toml: 32 §2: Spruance hull and machinery, Prairie-Masker |
| Cavitation onset | 11 kn | - | medium | acustica.toml: 32 §2: Spruance hull and machinery, Prairie-Masker |

**Sensors:** AN/SQS-53, AN/SPS-55, AN/SPQ-9, AN/SPS-49, AN/SPY-1A, fire-control radar.

**Typical weapons:** Mk 46 Mod 5, UGM-84 Harpoon.

**Other typical weapons:** ASROC (in the game); 2 × 127 mm Mk 45; 2 Phalanx; Mk 26 or vertical launch; 1-2 SH-60B (LAMPS III).

**Sources:** dossier 32 §2; dossier 04 §4 [FI-SQR19] [USNI87]; dossier 33 §1 and §4; dossier 17 §2.1; dossier 02 §1.5 [SQS53]; dossier 07 §6.4; extracted/navi/ticonderoga/RAPPORTO.md; acustica.toml (firme.ticonderoga, suite.ticonderoga, sensori.sqr19, schiere.sqr19); emettitori.toml (suite.ticonderoga, radar.sps55, radar.spy1a); engine/missioni/src/missione_antisom_navi.cpp (arma_antisom, elicottero_di); libretto.toml [ticonderoga].

![A port view of the guided missile cruiser USS TICONDEROGA (CG-47) underway on the Atlantic Fleet Weapons Training Facility, Puerto Rico, prior to a missile](../figure/foto/nave.ticonderoga_0.jpg)

*Photo: [A port view of the guided missile cruiser USS TICONDEROGA (CG-47) underway on the Atlantic Fleet Weapons Training Facility, Puerto Rico, prior to a missile](https://commons.wikimedia.org/wiki/File%3AA_port_view_of_the_guided_missile_cruiser_USS_TICONDEROGA_%28CG-47%29_underway_on_the_Atlantic_Fleet_Weapons_Training_Facility%2C_Puerto_Rico%2C_prior_to_a_missile_launch_-_DPLA_-_e7ab4fa4f1b4ed775625721bed1d22ba.jpeg), Department of Defense. American Forces Information, pubblico dominio.*

### Ro-ro passenger ferry

*Surface ships · neutral*

Ro-ro and passenger ferries run fixed routes across straits and enclosed seas: they load cars, trucks and sometimes trains, and sail at the times on the schedule. They usually have two shafts with controllable-pitch propellers, driven by two to four medium-speed diesels through reduction gears, and make 17-23 knots; Herald of Free Enterprise of 1980, 132 meters, had three Sulzer diesels on three shafts and made 22 knots. The game's model is P&O's Pride of Dover (1987, 169.6 meters), photographed at Calais in 1993: dark hull up to the vehicle deck, white superstructure almost as long as the ship, a tall mast above the bridge and the wide funnel with four uptakes; the class is 150 meters and about 14,000 tons (estimate). In the game's theaters the busiest routes are in the Baltic, between Puttgarden and Rødby and across the Great Belt, and across the Strait of Gibraltar; in summer the sailings between Brindisi and Greece multiply.

**In the game.** It is neutral and full of passengers: the rules of engagement protect it, except in a war with neutrals, but a homing missile can lock on to it instead of the target. It is fast, but it passes at the times on the schedule and is a predictable contact; with controllable-pitch propellers the revolutions stay constant and shaft and blade lines do not reveal the speed. Modern measurements give ferries and passenger ships an average of 166 dB, with a wide spread. At night it is recognized by its lights, on ESM it has the civilian navigation radar; the large vehicle decks without bulkheads expose it to rapid flooding and capsizing.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 150 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/traghetto/RAPPORTO.md |
| Beam | 24 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/traghetto/RAPPORTO.md |
| Maximum speed | 25.3 kn | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/traghetto/RAPPORTO.md |
| Draft | 6 m | - | low | tools/pipeline/civili.py (docs/ricerca/26_navi_civili_traffico.md); extracted/navi/traghetto/RAPPORTO.md |

**Sensors:** civilian navigation radar (X + S).

**Sources:** extracted/navi/traghetto/RAPPORTO.md (classi.toml [traghetto]; Pride of Dover photo, Calais 1993); dossier 26 §1 (Veirs 2016); notes 26_note/rumore_navi.md §3; notes 26_note/rotte_traffico.md §0, §1.4, §2.4, §4.3; tools/pipeline/civili.py (TIPI traghetto); acustica.toml (civili.traghetto); emettitori.toml (suite.traghetto); manual E10 §2.3 (ROE); dossier 07 §5.5.

![Ferry PRIDE OF DOVER, Calais (10509082664).jpg](../figure/foto/nave.traghetto_0.jpg)

*Photo: [Ferry PRIDE OF DOVER, Calais (10509082664).jpg](https://commons.wikimedia.org/wiki/File%3AFerry_PRIDE_OF_DOVER%2C_Calais_%2810509082664%29.jpg), Gary Todd from Xinzheng, China, CC0.*

### Type 22 Boxer (Batch 2)

*Surface ships · United Kingdom*

Batch 2 of the Type 22, led by Boxer, lengthens the hull to 146.5 meters and 4,800 tons to make room for the Type 2031Z passive towed array, about 500 meters long and built for very low frequencies. The bow becomes higher and more raked, but weapons, Type 2016 hull sonar and radars remain those of Batch 1: Exocets, two Sea Wolf, two Lynx and no gun. In 1989 six are in service, Boxer, Beaver, Brave, London, Sheffield and Coventry; Brave has Spey turbines. The array never performed as well as hoped, because the diesel generators were not resiliently mounted and their noise went into the water: a commanding officer of London tells the story.

**In the game.** What changes from Batch 1 is the ear: in the game it tows the Type 2031Z, 500 meters of array on 1,500 of cable, down to 300 meters, with fine LOFAR analysis at 0.05 Hz. It can hear you from far away and below the layer, but only under 20 knots, above which it must recover the array; and because of the diesels its self-noise is higher than that of the American SQR-19. The same diesels give the ship away to you as well, with lines at 22.5 and 45 Hz. Otherwise it is like Batch 1: no gun, no modeled torpedo, and one or two heavyweight torpedoes to sink it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 146.5 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Beam | 14.8 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Maximum speed | 30 kn | - | medium | docs/ricerca/32_firme_lotto2.md |
| Draft | 6.4 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Propeller blades | 5 | - | medium | acustica.toml: 32 §4: the Batch 2, hull lengthened by 15 m for the 2031Z; same machinery and unrafted diesels (ESTIMATE) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 32 §4: the Batch 2, hull lengthened by 15 m for the 2031Z; same machinery and unrafted diesels (ESTIMATE) |

**Sensors:** Type 1006, Type 967/968, fire-control radar.

**Other typical weapons:** 4 Exocet; 2 Sea Wolf (sextuple launchers); 2 Lynx.

**Sources:** dossier 32 §4; dossier 04 §4 [Helis-2031] [Dowty-2031Z] [WP-T22]; dossier 33 §3; extracted/navi/type22b2/RAPPORTO.md; acustica.toml (firme.type22b2, suite.type22b2, sensori.type2031z, schiere.type2031z); emettitori.toml (suite.type22b2); libretto.toml [type22b2]; engine/missioni/src/missione_antisom_navi.cpp (no weapon or helicopter for the Type 22); dossier 07 §6.4.

![A starboard beam view of the British frigate HMS BEAVER (F 93) entering port during Exercise RIMPAC '86 - DPLA - 397f244859eaba6b9adeb6c9b8b1d259.jpeg](../figure/foto/nave.type22b2_0.jpg)

*Photo: [A starboard beam view of the British frigate HMS BEAVER (F 93) entering port during Exercise RIMPAC '86 - DPLA - 397f244859eaba6b9adeb6c9b8b1d259.jpeg](https://commons.wikimedia.org/wiki/File%3AA_starboard_beam_view_of_the_British_frigate_HMS_BEAVER_%28F_93%29_entering_port_during_Exercise_RIMPAC_%2786_-_DPLA_-_397f244859eaba6b9adeb6c9b8b1d259.jpeg), Department of Defense. American Forces Information Service. Defense Visual Information Center. 1994, pubblico dominio.*

### Type 22 Broadsword (Batch 1)

*Surface ships · United Kingdom*

The Type 22s are the Royal Navy's anti-submarine frigates; Batch 1, led by Broadsword, displaces 4,400 tons on a length of 131.2 meters and has no gun. Two Olympus TM3B and two Tyne RM1C gas turbines, in a COGOG arrangement, drive two controllable-pitch propellers to 30 knots. The weapons are four Exocets ahead of the bridge, two sextuple Sea Wolf launchers, one on the forecastle and one on the hangar roof, and two Lynx helicopters; the hull sonar is the Type 2016, while the Type 2050 arrives only after 1989. For the hull the sources cite Agouti, the British version of Prairie. In 1989 all ten Type 22s of both batches are in service.

**In the game.** In the game the Type 2016 uses the figures of the Spruance's SQS-53, passive and active at 3.3 kHz, but Batch 1 has no array: astern and when running it hears poorly. It gives itself away with strong diesel generator lines at 22.5 and 45 Hz, besides the turbine at 108 Hz, with 140 dB at 5 knots. It has no gun, and in the game it has no modeled torpedo and no helicopter that takes off: its attack remains the generic one of the original game, probability-based and within a few miles. The Type 1006 detects a periscope at about 7.4 km in sea state 2; one heavyweight torpedo, two at most, sinks it.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 131.2 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Beam | 14.8 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Maximum speed | 30 kn | - | medium | docs/ricerca/32_firme_lotto2.md |
| Draft | 6 m | - | medium | docs/ricerca/32_firme_lotto2.md |
| Propeller blades | 5 | - | medium | acustica.toml: 32 §4: COGOG, Agouti; generator diesels not rafted |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 32 §4: COGOG, Agouti; generator diesels not rafted |

**Sensors:** Type 1006, Type 967/968, fire-control radar.

**Other typical weapons:** 4 Exocet; 2 Sea Wolf (sextuple launchers); 2 Lynx.

**Sources:** dossier 32 §4; extracted/navi/type22/RAPPORTO.md; acustica.toml (firme.type22, suite.type22); emettitori.toml (suite.type22, radar.tipo1006); libretto.toml [type22]; engine/missioni/src/missione_antisom_navi.cpp (no weapon or helicopter for the Type 22); engine/missioni/src/missione.cpp (f_attacca, salve_asw_classe); dossier 07 §6.4.

![A starboard bow view of the British frigate HMS BROADSWORD (F-88) underway (330-CFD-DN-SC-87-01110).jpg](../figure/foto/nave.type22_0.jpg)

*Photo: [A starboard bow view of the British frigate HMS BROADSWORD (F-88) underway (330-CFD-DN-SC-87-01110).jpg](https://commons.wikimedia.org/wiki/File%3AA_starboard_bow_view_of_the_British_frigate_HMS_BROADSWORD_%28F-88%29_underway_%28330-CFD-DN-SC-87-01110%29.jpg), Unknown author, pubblico dominio.*

### Udaloy (Project 1155)

*Surface ships · Soviet Union*

The Project 1155 “Fregat” large anti-submarine ships (Udaloy to NATO) are 163.5 meters long and displace 7,620 tons at full load; two COGAG sets, with cruise and boost turbines on two shafts, drive them to 30 knots. The main sensor is the MGK-355 “Polinom” sonar: the large “Horse Jaw” bow dome, at low frequency, and the “Horse Tail” variable-depth sonar. Against submarines they carry two quadruple Rastrub launchers (SS-N-14) beside the bridge, two RBU-6000s, two quadruple 533 mm tube mounts and two Ka-27 helicopters in two side-by-side hangars; the guns are two 100 mm AK-100s and four AK-630s. Doctrine places them in the middle zone of the bastion defense, together with Krivaks, Il-38s and Ka-27s.

**In the game.** In the game it listens with the bow Polinom and with the “Horse Tail”, which the ship lowers about 30 meters below the layer, down to 200 meters: against it the thermal layer gives little protection. Its 3.5 kHz ping is strong (232 dB, just below the SQS-53). It fires the SET-65 from its tubes out to about 8 km; beyond that, within 60 km and up to sea state 5, it launches a Ka-27. On the ESM it announces itself with the Top Plate, which in the game only it carries. It is noisy when running (172 dB at 30 knots), but at 5 knots it drops to 145 dB; for a ship of this size plan on one or two heavyweight torpedoes.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 163.5 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Beam | 19 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Maximum speed | 30 kn | - | medium | docs/ricerca/31_firme_lotto1.md |
| Draft | 7.8 m | - | medium | docs/ricerca/31_firme_lotto1.md |
| Propeller blades | 5 | - | medium | acustica.toml: 31 §4: COGAG on 2 shafts, no known air masking (like Kara) |
| Cavitation onset | 8 kn | - | medium | acustica.toml: 31 §4: COGAG on 2 shafts, no known air masking (like Kara) |

**Sensors:** Don-2 / Don Kay / Palm Frond, Head Net-C / Strut Curve, Top Plate (Fregat-M), fire-control radar.

**Typical weapons:** AT-2M, SET-65.

**Other typical weapons:** 2 × 4 SS-N-14 (Rastrub); 2 RBU-6000; 2 quadruple 533 mm tube mounts; 2 × 100 mm AK-100; 4 AK-630; Kinzhal (SA-N-9), operational from 1989 on a few ships; 2 Ka-27.

**Sources:** dossier 31 §4 (ru.wikipedia, Project 1155); dossier 33 §1-3; dossier 36 §3; dossier 17 §3.2 [RW-Ka27]; dossier 03 §C4 (9-10); dossier 01 §6.1-6.3 (SET-65, AT-2U and Metel); dossier 05 §4.2 [WPKinz]; dossier 07 §6.4; extracted/navi/udaloy/RAPPORTO.md; libretto.toml [udaloy]; acustica.toml (firme.udaloy, suite.udaloy, sensori.polinom, polinom_attivo, polinom_vds, polinom_vds_attivo); emettitori.toml (suite.udaloy); classi.toml [udaloy]; engine/missioni/src/missione_antisom_navi.cpp (tubes and helicopter, ESTIMATE).

![AdmiralKharlamov1993.jpg](../figure/foto/nave.udaloy_0.jpg)

*Photo: [AdmiralKharlamov1993.jpg](https://commons.wikimedia.org/wiki/File%3AAdmiralKharlamov1993.jpg), Photographer's Name: Unknown, pubblico dominio.*

### Ugra (Project 1886)

*Surface ships · Soviet Union*

The Project 1886 ships (Ugra to NATO) are floating bases for the submarines of the squadrons (eskadras); in the Mediterranean they work with the 5th Eskadra. They have a long merchant-style hull, 141.4 meters by 17.7, with a large crane amidships, a round funnel and about 9,650 tons at full load. For defense they carry four twin 57 mm mounts, two forward and two aft. The dimensions come from secondary sources and should be taken as an estimate.

**In the game.** In the game it is big and slow, 17 knots at most, with a single passive bow sonar; it never gives chase. It is easy to hear (168 dB at full speed), with the diesel lines and the 50 Hz electrical supply of Soviet ships. At anchor with a submarine alongside, as in the mission “The Anchorage”, the danger is the guard ships, not the tender itself. On the ESM it shows the Soviet ships' radars, including the fire-control set of its guns.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Length | 141.4 m | - | medium | extracted/navi/ugra/RAPPORTO.md |
| Beam | 17.7 m | - | medium | extracted/navi/ugra/RAPPORTO.md |
| Maximum speed | 17 kn | - | medium | extracted/navi/ugra/RAPPORTO.md |
| Draft | 6.4 m | - | medium | extracted/navi/ugra/RAPPORTO.md |
| Propeller blades | 4 | - | medium | acustica.toml: ESTIMATE: Project 1886 submarine tender, 141 m and 9,650 t, two diesels on 2 shafts, 17 knots (kit, extracted/navi/ugra); between diesel combatants and merchants |
| Cavitation onset | 8 kn | - | medium | acustica.toml: ESTIMATE: Project 1886 submarine tender, 141 m and 9,650 t, two diesels on 2 shafts, 17 knots (kit, extracted/navi/ugra); between diesel combatants and merchants |

**Sensors:** Don-2 / Don Kay / Palm Frond, Head Net-C / Strut Curve, fire-control radar.

**Other typical weapons:** 4 twin 57 mm.

**Sources:** extracted/navi/ugra/RAPPORTO.md; docs/17_libreria_missioni.md (LIB-S15); libretto.toml [ugra]; acustica.toml (firme.ugra, suite.ugra); emettitori.toml (suite.ugra); classi.toml [ugra]; engine/missioni/src/missione_reazioni.cpp (auxiliaries do not shadow).

![Ugra-class.jpg](../figure/foto/nave.ugra_0.jpg)

*Photo: [Ugra-class.jpg](https://commons.wikimedia.org/wiki/File%3AUgra-class.jpg), US Navy, pubblico dominio.*
<!-- fine: unita_navi -->
