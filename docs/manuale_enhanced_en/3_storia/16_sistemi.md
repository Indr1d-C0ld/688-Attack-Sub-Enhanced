# 16. Shipboard systems

The entries for the simulation's shipboard systems, from the game's Encyclopedia, with the cutaway that shows where they are.

<!-- generato: unita_sistemi -->
### Floating wire antenna

*Onboard systems · United States*

![Floating wire antenna](../figure/unita/sistema.filo_galleggiante_0.png)

The OE-315 floating wire antenna lets the 688 receive VLF and LF while staying deep. The cable, over 300 meters long, carries the antenna up to the surface, where it sticks out a few centimeters at most. It is receive-only, with no UHF, and above all the boat has to go slow and straight. There is no open source on the Alfa's antennas.

**In the game.** Reception works down to about 120 meters keel depth and up to 8 knots; between 8 and 12 knots half the messages are lost, and a wide turn leaves the wire without signal for a couple of minutes. Above 20 knots the wire can break and stays lost until the end of the mission.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Model | OE-315, for VLF/LF and ELF (with the OR-279 receiver) | - | medium | dossier 08 §3.3 [SCMP] |
| Cable | over 305 m of cable to keep the antenna at the surface; it shows at most about 5 cm above water | - | high | dossier 08 §3.4 [APL99] |
| Constraint | the boat must go slowly and hold course; receive only, no UHF | - | high | dossier 08 §3.4 [NSL99] [ALT]; dossier 10 radio §1.1 |
| In the game | VLF down to 120 m keel depth and 8 knots in full, 50% between 8 and 12 knots; above 20 knots the wire can break | - | ESTIMATE | dossier 08 §9.1 |
| On the Alfa | no open source on the Project 705's antennas; later Soviet submarines had wire antennas for ELF, VLF and HF | - | low | dossier 08 §6.3 [RUSNAVY] |

**Mounted on:** Los Angeles (SSN-688, Flight I).

**Sources:** dossier 08 §3.3 [SCMP], §3.4 [APL99] [NSL99] [ALT], §6.3, §9.1; dossier 10 radio §1.1.

### Antennas and radio masts

*Onboard systems · both sides*

![Antennas and radio masts](../figure/unita/sistema.antenna_0.png)

![Antennas and radio masts](../figure/unita/sistema.antenna_1.png)

The 688 has two BRA-34 multifunction masts for two-way HF and UHF plus VLF and LF reception; aboard are the WSC-3 satcom set, the HF sets and the teletype. To transmit it must come to periscope depth, about 18 meters keel depth, with the mast raised. The Alfa concentrated radio and intercept on a single console in the central command post.

**In the game.** Below 50% the antenna can no longer be raised: no transmitting and no receiving through the mast. It is part of communications, last in the repair order: move it up if you are waiting for an important message.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Masts (688) | two BRA-34 multifunction masts: two-way HF and UHF, receive-only VLF/LF, at periscope depth | - | medium | dossier 08 §3.3 [SCMP] |
| Sets (688) | WSC-3 UHF satcom, R-1051 HF receiver, URT-23 HF transmitter, UGC-136 teleprinter | - | medium | dossier 19 §2.5 [FAS-SCMP]; dossier 08 §3.3 |
| Radio (Alfa) | “Molniya-705” for radio and “Bulava-705” for intercept, on a single console in the central post | - | high | dossier 19 §3.1, §3.2 [SOB] |
| To transmit | the 688 must be at periscope depth (about 18 m keel depth) with the mast raised | - | medium | dossier 08 §3.3, §3.4 [FASBRT6] |
| In the damage model | below 50% the antenna can no longer be raised | - | high | docs/10_danni_affondamento_esplosioni.md §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 08 §3.3 [SCMP], §3.4 [FASBRT6]; dossier 19 §2.5 [FAS-SCMP], §3.2 [SOB]; docs/10_danni_affondamento_esplosioni.md §10.7; dossier 02 §9.2.

### Propulsion plant

*Onboard systems · both sides*

![Propulsion plant](../figure/unita/sistema.propulsione_0.png)

![Propulsion plant](../figure/unita/sistema.propulsione_1.png)

The chain that runs from the reactor to the propeller. On the 688 the S6G reactor feeds two turbines on one shaft; on the Alfa a lead-bismuth reactor feeds a single turbine. The Alfa left the reactor, the electrical plant and the auxiliary systems to the “Ritm” automatic system, with hundreds of sensors monitored from the central command post.

**In the game.** Top speed is set by whichever is worse, engines or propulsion. It is the first thing the crew repairs, as doctrine requires: without way on, you cannot get back up.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Plant (688) | S6G reactor of about 150-165 MWt, two turbines, one shaft | - | high | dossier 01 §2.1 [FAS688] [WP688] |
| Plant (Alfa) | lead-bismuth liquid-metal reactor (OK-550, later BM-40A), one turbine, one shaft | - | medium | dossier 01 §2.4 [DS705] [WPAlfa] |
| Monitoring (Alfa) | “Ritm” runs the reactor, power grid and plant, with 226 sensors and 279 signals | - | high | dossier 19 §3.1 [SOB] |
| In the damage model | top speed follows the worse of engines and propulsion; first on the repair list | - | high | docs/10_danni_affondamento_esplosioni.md §10.7; dossier 02 §9.2 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 01 §2.1 [FAS688], §2.4 [DS705]; dossier 19 §3.1 [SOB]; dossier 02 §9.2; docs/10_danni_affondamento_esplosioni.md §10.7.

### High-pressure air

*Onboard systems · both sides*

![High-pressure air](../figure/unita/sistema.aria_0.png)

![High-pressure air](../figure/unita/sistema.aria_1.png)

The high-pressure air flasks blow the tanks and bring the boat back to the surface. On the 688 the emergency blow is a switch on the Ballast Control Panel, operated only by the Chief of the Watch; the Alfa had a push-button station instead. At depth the air does little, because the pressure compresses it: at 300 meters it blows out about a thirtieth of what it would at the surface. On Thresher, in 1963, ice in the valves reduced even that little.

**In the game.** The air is for the emergency blow (Ctrl+E): first reduce depth with the planes, then blow, because the shallower you are the more the air does. In a fire, a ruptured air line feeds the flames and drains the flasks.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Emergency blow | on the 688 the switch is on the Ballast Control Panel and only the Chief of the Watch uses it | - | high | dossier 19 §2.2 [SI-637] |
| Yield at depth | the same air empties at 300 m about 1/31 of the volume it would at the surface; it expands on the way up, so the manoeuvre speeds itself up | - | high | dossier 02 §9.1 |
| The Thresher lesson | in 1963 ice in the filters and valves cut the air flow; the SUBSAFE program followed | - | medium | dossier 02 §9.1 [USNI21] [USNI23] |
| Reserve in the game | 2.5 times the tank volume at 1 bar: enough for the San Francisco case, not for Thresher | - | ESTIMATE | docs/10_danni_affondamento_esplosioni.md §10.6, §10.11 |
| Tanks (Alfa) | no valve wall: a push-button station next to the helmsman, manned by an engineer | - | medium | dossier 19 §3.2 [SUT] |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.2 [SI-637], §3.2 [SUT]; dossier 02 §9.1 [USNI21] [USNI23], §9.2; docs/10_danni_affondamento_esplosioni.md §10.3, §10.6, §10.13.

### Expendable radio buoy

*Onboard systems · United States*

![Expendable radio buoy](../figure/unita/sistema.boa_radio_0.png)

An expendable buoy lets the boat transmit without raising an antenna. The SLOT records a message of up to 5 minutes, rises to the surface and, after a delay, sends it on VHF to nearby aircraft; in 1982 it cost a few hundred dollars. The BRT-6 satellite buoy reached the 688s after some 637s, and for 1989 it is unverified. The 688 Flight I had no towed buoys.

**In the game.** The buoy calls for help without exposing the boat: the message goes out when you are already clear, but it reaches only a friendly aircraft in range and brings back no reply. With enemy ESM nearby it is better than the mast.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| BRT-6 | expendable UHF satcom buoy: on three SSN-637s in the mid-1980s, then on the 688s; unverified for the 1989 688 | - | low | dossier 08 §3.3, §4.1 [FASBRT6] [SCMP] |
| SLOT buoy | recorded message of up to 5 minutes, launched submerged and sent on VHF after a delay to nearby aircraft | - | medium | dossier 10 radio §1.5 [NSL4604] [WPSLOT] |
| Cost | the AN/BRT-1 cost 572 dollars in 1982 | - | medium | dossier 10 radio §1.5 [WPSLOT] |
| Towed buoy | the 688 Flight I had no towed buoy: the BRR-6 was only on Ohio SSBNs | - | high | dossier 08 §3.3 [SCMP] [TWZBRR6] |
| In the game | proposal: 2-4 buoys per mission, with a 5-30 minute delay | - | ESTIMATE | dossier 10 radio §4.4 |

**Mounted on:** Los Angeles (SSN-688, Flight I).

**Sources:** dossier 08 §3.3 [FASBRT6] [SCMP] [TWZBRR6], §4.1; dossier 10 radio §1.5 [NSL4604] [WPSLOT], §4.4.

### Sonar computer

*Onboard systems · both sides*

![Sonar computer](../figure/unita/sistema.calcolatore_sonar_0.png)

![Sonar computer](../figure/unita/sistema.calcolatore_sonar_1.png)

The part that turns hydrophone signals into waterfalls and tracks. On the 1989 688 it was the BQQ-5's UYK-7 computer, with three or four consoles with monochrome displays; color arrived only with the 688I. On the Alfa the same job was done by the Okean automated sonar suite, which did not even have a recorder to log targets.

**In the game.** Below 30% efficiency the sonar shuts down, even if the sphere is intact. It is in the forward compartment: if you have to fight, move its repair to the top of the list, otherwise the damage control party gets to it after propulsion and steering.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Computer (688) | UYK-7 in the early BQQ-5 versions (one, then two); three UYK-44s in the BQQ-5C | - | medium | dossier 19 §2.3 [FI-BQQ5] |
| Consoles (688) | in 1989 three or four OJ consoles with monochrome CRTs; color only came with the 688I's BQQ-5E | - | medium | dossier 19 §2.3 [FI-BQQ5] |
| Suite (Alfa) | the automated “Okean” suite, with its displays in the central post; no recorder to log targets | - | high | dossier 19 §3.3 [TTX] [BOG] |
| In the damage model | one of the six systems the original could break; below 30% the sonar goes dead | - | high | docs/10_danni_affondamento_esplosioni.md §10.1, §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.3 [FI-BQQ5], §3.3 [TTX] [BOG]; docs/10_danni_affondamento_esplosioni.md §10.3, §10.7.

### Control room

*Onboard systems · both sides*

![Control room](../figure/unita/sistema.centrale_0.png)

![Control room](../figure/unita/sistema.centrale_1.png)

The 688's control room is on the upper level of the forward compartment and doubles as the attack center: the periscope stand in the middle, ship control with four men to port, the row of fire control consoles to starboard. At night the room is darkened or rigged for red. The Alfa instead had a horseshoe-shaped central command post in the refuge compartment, with no separate radio, sonar or plotting rooms, and 8 men on watch.

**In the game.** It is not a damageable system, but periscope, antenna, rudder and planes are housed there: flooding or fire in the compartment threatens them all at once, and a hit amidships can take away both sight and control.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Where (688) | upper deck of the forward compartment; it is also the attack centre, with the sonar room separate | - | medium | dossier 19 §2.1 [FAS-688] [SI-637] |
| Ship control (688) | four men: helmsman, planesman, Diving Officer of the Watch and Chief of the Watch at the Ballast Control Panel | - | high | dossier 19 §2.2 [NOVA-C] [SR-2004] |
| Lighting (688) | white by day; at night dark, or red light before periscope observations | - | medium | dossier 19 §2.1 [NOVA-S] |
| Central post (Alfa) | horseshoe-shaped in compartment III, the refuge compartment; no separate radio, radar, sonar or chart rooms; 8 men on watch | - | high | dossier 19 §3.1, §3.2 [SOB] [PRJ] [BOG] |
| Compartments (688) | few watertight compartments: forward (control, berthing, torpedo room), reactor, engine room | - | medium | dossier 02 §9.3 [PM04] |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.1 [FAS-688] [NOVA-C] [NOVA-S], §2.2, §3.1, §3.2 [SOB] [PRJ] [BOG]; dossier 02 §9.3; docs/10_danni_affondamento_esplosioni.md §10.13.

### Fire control

*Onboard systems · both sides*

![Fire control](../figure/unita/sistema.direzione_tiro_0.png)

![Fire control](../figure/unita/sistema.direzione_tiro_1.png)

On the 688 the Mk 117 fire control system, the first all-digital one, came in with Dallas and replaced the Mk 113 on many older boats in the 1980s. The operators at the Mk 81 consoles turned knobs to build the firing solution and set up the weapons; the red button was on the Weapons Control Panel. On the Alfa “Akkord” computed the motion of three targets and “Sargan” controlled the tubes, but data passed only electrically.

**In the game.** It is not one of the damageable systems in the model. In the design of the Alfa's Weapons station an Akkord failure locks out every weapon, as it did in reality: without Akkord nothing can be fired.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| System (688) | Mk 117, the first all-digital system, from Dallas (SSN-700); older boats had the Mk 113 and many were converted in the 1980s | - | medium | dossier 19 §2.4 [SR-1993]; dossier 01 §2.1 |
| Consoles (688) | Mk 81 digital consoles with rotary encoders for TMA and weapon presets; red fire button on the Weapons Control Panel | - | medium | dossier 19 §2.1, §2.4 [WIKI-688] [SR-1984] [NOVA-C] |
| System (Alfa) | “Akkord” computes the motion of three targets and passes data to the weapons only electrically; “Sargan” readies the tubes and fires | - | high | dossier 19 §3.1, §3.4 [SOB] [KOL] |
| Failure (Alfa) | if Akkord failed, no weapon could be used | - | high | dossier 19 §3.4 [BAR] |
| To avoid | the Mk 92 belongs to the FFG-7 frigates, not to submarines | - | high | dossier 19 §2.4 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.1 [NOVA-C], §2.4 [SR-1993] [WIKI-688] [SR-1984], §3.1, §3.4 [SOB] [KOL] [BAR], §6.5; dossier 01 §2.1.

### Main engines

*Onboard systems · both sides*

![Main engines](../figure/unita/sistema.motori_0.png)

![Main engines](../figure/unita/sistema.motori_1.png)

On the 688 two turbines drive a single shaft with 30,000-35,000 shp, and there is also a 325 hp retractable auxiliary propulsion motor. The boat makes over 30 knots but is quiet only up to about 5-8. The Alfa has a single turbine of about 40,000 shp and reaches 41 knots, but is very noisy at high speed.

**In the game.** Top speed falls with efficiency: with the engines at 75% you get 3/4 of the speed you had before, and the engine order telegraph refuses orders beyond the limit. The engines are near the top of the repair list.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Turbines (688) | two turbines on one shaft, about 30,000-35,000 shp, plus a 325 hp retractable auxiliary motor | - | high | dossier 01 §2.1 [FAS688] [WP688] |
| Turbine (Alfa) | a single turbine of about 40,000 shp on one shaft; 41 knots in service | - | medium | dossier 01 §2.4 [DS705] [WPAlfa] |
| Speed | 688 actual 30-32 knots, quiet only up to about 5-8 | - | medium | dossier 01 §2.1 [FAS688] |
| In the damage model | engines at 75% give 3/4 of top speed, as in the original | - | high | docs/10_danni_affondamento_esplosioni.md §10.3 item 5 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 01 §2.1 [FAS688] [WP688], §2.4 [DS705] [WPAlfa] [GS705]; docs/10_danni_affondamento_esplosioni.md §10.3, §10.8.

### Periscope

*Onboard systems · both sides*

![Periscope](../figure/unita/sistema.periscopio_0.png)

![Periscope](../figure/unita/sistema.periscopio_1.png)

The 688 has two on the periscope stand in the control room: the slim, day-only Type 2 attack periscope and the stabilized Type 18 search periscope, with low-light capability, a camera and an ESM antenna that also receives radio. The Alfa had a single universal periscope, the “Signal”, plus a camera in the sail. Only the commanding officer, the executive officer and the officer of the watch looked through it; if it failed, only the sonar was left.

**In the game.** Below 50% the periscope can no longer be raised. Raising it at too high a speed damages it: slow down before coming to periscope depth.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Periscopes (688) | two: the day-only Type 2 attack periscope and the stabilized Type 18 search periscope, with low light, TV and ESM | - | medium | dossier 19 §2.1 [NOVA-C] [SR-2002]; dossier 01 §2.1 |
| Also an antenna | the Type 18 also receives VLF, LF, VHF and UHF | - | medium | dossier 08 §3.3 [SCMP] |
| Periscope (Alfa) | only one, the universal “Signal”, plus the TV-1 camera in the sail; only the captain, the executive officer and the officer of the watch looked through it | - | high | dossier 19 §3.1, §3.2 [MET] [KOL] |
| In the damage model | below 50% it can no longer be raised | - | high | docs/10_danni_affondamento_esplosioni.md §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.1 [NOVA-C] [SR-2002], §3.1, §3.2 [MET] [KOL]; dossier 08 §3.3 [SCMP]; docs/10_danni_affondamento_esplosioni.md §10.7; engine/missioni/src/missione_periscopi.cpp (periscope bent by speed).

### Drain and trim pumps

*Onboard systems · both sides*

![Drain and trim pumps](../figure/unita/sistema.pompe_0.png)

![Drain and trim pumps](../figure/unita/sistema.pompe_1.png)

The drain and trim pumps remove the water taken aboard and shift weight between the variable ballast tanks to keep the boat in trim. On the 688 the Chief of the Watch runs them from the Ballast Control Panel. At depth they achieve very little: on Thresher, at test depth, they could do almost nothing, and doctrine puts them last in the response to flooding.

**In the game.** Their capacity falls with efficiency and with depth, and drops to zero at 200 meters: to pump the water out you must first come up. They are also needed to lighten the boat after bottoming.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| At depth | on Thresher the trim and bilge pumps had a very low capacity at test depth | - | medium | dossier 02 §9.1 [USNI21] |
| Doctrine | pumps come last in the flooding drill, because they only work at shallow depth | - | medium | dossier 02 §9.2 |
| Trim tanks (688) | the Chief of the Watch keeps trim and buoyancy by pumping water between the trim tanks | - | medium | dossier 19 §2.2 [NOVA-C] |
| In the game | they stop working at 200 m; the flood valves used to settle on the bottom take in about 3 t a minute | - | ESTIMATE | docs/10_danni_affondamento_esplosioni.md §10.7, §10.10 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 02 §9.1 [USNI21], §9.2; dossier 19 §2.2 [NOVA-C]; docs/10_danni_affondamento_esplosioni.md §10.7, §10.10.

### Reactor

*Onboard systems · both sides*

![Reactor](../figure/unita/sistema.reattore_0.png)

![Reactor](../figure/unita/sistema.reattore_1.png)

The 688 has an S6G reactor of about 150-165 thermal megawatts; the Alfa a lead-bismuth liquid-metal reactor, the OK-550 and later the BM-40A. A violent shock can cause an emergency shutdown (SCRAM): the boat proceeds slowly on the battery with the emergency propulsion motor until the reactor is critical again, in about 5-20 minutes.

**In the game.** It is not a system to repair but a condition: during a SCRAM you have at most 15% of top speed, then power comes back by itself. In those minutes you can neither run nor fight flooding with the planes, so keep your depth shallow.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Reactor (688) | S6G, about 150-165 MWt, in a single-shaft boat | - | high | dossier 01 §2.1 [FAS688] [WP688] |
| Reactor (Alfa) | lead-bismuth liquid metal: OK-550 on the 705, BM-40A on the 705K | - | medium | dossier 01 §2.4 [DS705] [WPAlfa] |
| SCRAM | a heavy shock can trip it: the boat runs on battery with the emergency motor, and the reactor is critical again in about 5-20 minutes | - | low | dossier 02 §9.2, §9.4 |
| In the game | SCRAM possible from a shock factor of 0.1; during SCRAM at most 15% of top speed | - | ESTIMATE | docs/10_danni_affondamento_esplosioni.md §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 01 §2.1 [FAS688], §2.4 [DS705] [WPAlfa]; dossier 02 §9.2, §9.4; docs/10_danni_affondamento_esplosioni.md §10.7.

### Towed array

*Onboard systems · United States*

![Towed array](../figure/unita/sistema.schiera_0.png)

The TB-16 towed array is a hose of hydrophones about 73 meters long, towed some 730 meters astern of the 688 to listen away from the boat's own noise. It was a passive subsystem of the BQQ-5, fitted to every 688; the thinner TB-23 arrived only in the late 1980s. The Alfa had none: the array the original game gave it was a mistake.

**In the game.** Damage counts only when it is total: as long as anything is left the array works; at zero it is lost. It is the farthest-aft system, so it is exposed to fires and explosions in the engine room.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Model | TB-16 on every 688, a passive subsystem of the BQQ-5; the thin TB-23 only in the late 1980s | - | high | dossier 04 (array table) [FAS-TB16]; dossier 01 §2.1 |
| Size | array about 73 m long and 3.5 inches across, on a cable of about 730 m | - | high | dossier 04 [FAS-TB16] |
| On the Alfa | no array: no source credits the Project 705 with one, so the Alfa's array in the original game is a mistake | - | medium | dossier 04 [WP-Alfa] [Legion-705] |
| In the damage model | it sits aft; in the original a failure lost the array | - | high | docs/10_danni_affondamento_esplosioni.md §10.1, §10.13 |

**Mounted on:** Los Angeles (SSN-688, Flight I).

**Sources:** dossier 04 [FAS-TB16] [WP-Alfa] [Legion-705]; dossier 01 §2.1; docs/10_danni_affondamento_esplosioni.md §10.7, §10.13.

### Bow sonar

*Onboard systems · both sides*

![Bow sonar](../figure/unita/sistema.sonar_prua_0.png)

![Bow sonar](../figure/unita/sistema.sonar_prua_1.png)

The main sonar is in the bow. On the 688 it is the BQQ-5's BQS-13 sphere, with over a thousand hydrophones, backed by a conformal array on the hull. On the Alfa it was the “Yenisei” passive set of the Okean suite, powerful on paper but limited by the boat's own noise: the Victor III and the Los Angeles detected at longer ranges.

**In the game.** Below 30% the sonar shuts down, as with the computer. A fire forward damages it, so a hit in the bow can leave you blind right in the middle of a fight.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Sphere (688) | the BQQ-5's BQS-13 sphere with over a thousand hydrophones, plus a conformal hull array | - | high | dossier 01 §2.1 [FAS688] [WP688] |
| Sonar (Alfa) | the “Yenisei” passive set of the Okean suite; self-noise cut its range to that of the Project 671 | - | high | dossier 19 §3.3 [TTX] [KOL] |
| Comparison | the Victor III and the Los Angeles detected farther than the Alfa | - | high | dossier 19 §3.3 [KOL] |
| In the damage model | it sits in the forward compartment; below 30% the sonar goes dead | - | high | docs/10_danni_affondamento_esplosioni.md §10.7, §10.13 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 01 §2.1 [FAS688] [WP688]; dossier 19 §3.3 [TTX] [KOL]; docs/10_danni_affondamento_esplosioni.md §10.7, §10.13.

### Targeting sonar

*Onboard systems · both sides*

![Targeting sonar](../figure/unita/sistema.sonar_tiro_0.png)

![Targeting sonar](../figure/unita/sistema.sonar_tiro_1.png)

In the 1989 game the “targeting sonar” was one of the six systems a hit could knock out. The dossiers do not match it to any specific equipment: the closest active sonars are the 688's BQS-15, high-frequency and short-range, for obstacles, ice and mines, and the active modes of the Alfa's Okean with the “Luch” mine-detection set.

**In the game.** As in the original, the failure is reported on the Status station without taking away any other function. It is forward, and damage control repairs it after propulsion, steering and the main sonar.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| High-frequency active (688) | AN/BQS-15, short-range HF active set for obstacles, ice and mines | - | medium | dossier 01 §2.1 and sonar table [FAS688] |
| Active (Alfa) | the Okean has the “Luch” mine-avoidance set and several active modes | - | high | dossier 19 §3.3 [TTX] [BAR] |
| Match with the game | the original's “targeting sonar” has no exact set in the dossiers: matching it to the active sonars above is an estimate | - | ESTIMATE | docs/10_danni_affondamento_esplosioni.md §10.1 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 01 §2.1 [FAS688]; dossier 19 §3.3 [TTX] [BAR]; docs/10_danni_affondamento_esplosioni.md §10.1, §10.7.

### Rudder

*Onboard systems · both sides*

![Rudder](../figure/unita/sistema.timone_0.png)

![Rudder](../figure/unita/sistema.timone_1.png)

The rudder controls course. On the 688 the helmsman uses a wheel: 3.5 degrees of wheel per degree of rudder, with an indicator read in 5-degree steps and an emergency tiller. On the Alfa course and depth were mostly controlled from the “Boksit” ship-control console, automatic mode included.

**In the game.** Below 30% the rudder jams and the boat keeps turning the same way or keeps going straight. Steering comes right after propulsion on the repair list.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Wheel (688) | 3.5° of wheel per 1° of rudder, clockwise for starboard; synchro dial read every 5° | - | high | dossier 19 §2.2 [NSTM-561] |
| Emergency (688) | there is an emergency rudder bar | - | high | dossier 19 §2.2 [NSTM-561] |
| Steering (Alfa) | course and depth were mostly kept from the “Boksit” motion console | - | high | dossier 19 §3.2 [FLOT] |
| Turning circle (688) | not published; estimate 4-6 lengths at 15-20 knots with full rudder | - | ESTIMATE | dossier 01 §2.1 |
| In the damage model | below 30% it jams | - | high | docs/10_danni_affondamento_esplosioni.md §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.2 [NSTM-561], §3.2 [FLOT]; dossier 02 §9.2; docs/10_danni_affondamento_esplosioni.md §10.7.

### Diving planes

*Onboard systems · both sides*

![Diving planes](../figure/unita/sistema.idroplani_0.png)

![Diving planes](../figure/unita/sistema.idroplani_1.png)

The planes control depth. The 688 Flight I has them on the sail (fairwater planes) and at the stern, with no bow planes, which is why it cannot surface through the ice. The planesman works them with an aircraft-style yoke: push forward to dive, pull back to rise. On the Alfa course and depth were held by the “Boksit” automatic system, with “Tan” for trim.

**In the game.** Below 30% the planes jam at whatever angle they had: if they were on dive, the boat keeps going down. Against flooding the planes count for more than ballast: ahead flank and full rise on the planes before you blow.

| Item | Value | In the game | Confidence | Source |
|---|---|---|---|---|
| Planes (688 Flight I) | sail planes and stern planes, no bow planes (they came with the 688I); with sail planes it cannot surface through ice | - | high | dossier 19 §2.2 [NSTM-561]; dossier 01 §2.1 [WP688] |
| Controls (688) | aircraft-type control column: forward to dive, back to rise, about 6 inches of travel each way | - | high | dossier 19 §2.2 [NSTM-561] |
| Depth (Alfa) | “Boksit” holds course and depth by program, automatically or by hand; “Tan” holds trim under way | - | high | dossier 19 §3.1 [SOB] [PRJ] |
| Lift | on the 688 at 10 m/s the planes and hull carry on the order of 100 t of flooding | - | ESTIMATE | docs/10_danni_affondamento_esplosioni.md §10.3 item 2, §10.6 |
| In the damage model | below 30% they jam at their last angle | - | high | docs/10_danni_affondamento_esplosioni.md §10.3 item 5, §10.7 |

**Mounted on:** Los Angeles (SSN-688, Flight I), Alfa (Project 705).

**Sources:** dossier 19 §2.2 [NSTM-561], §3.1 [SOB] [PRJ]; dossier 01 §2.1 [WP688]; dossier 02 §9.2; docs/10_danni_affondamento_esplosioni.md §10.3, §10.7.
<!-- fine: unita_sistemi -->
