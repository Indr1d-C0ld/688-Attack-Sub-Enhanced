# 2. The boat and the stations

The captain does not touch the levers: he gives orders. Every key, every click on a console button becomes an order
to the crew, who answer (“Right 15 degrees rudder, Captain”) or explain why they can't (“Too fast to raise the
periscope”). Orders are kept in the game history: from there come the replay, the debriefing and resuming from any
moment (ch. 10).

## 2.1 The two boats

| | **688** (Los Angeles class, Flight I) | **Alfa** (Project 705 “Lira”) |
|---|---|---|
| Navy | US Navy | Soviet Navy (VMF) |
| Length, beam | 110.3 m, 10.1 m | 81.4 m, 9.5 m |
| Maximum speed | 32 kn | 41 kn |
| Test depth | 290 m | 400 m |
| Collapse depth | 435 m (ESTIMATE) | 600 m (ESTIMATE) |
| Turning circle at full rudder | 5.1 lengths (561 m) | 3.3 lengths |
| Onset of cavitation on the surface | about 5 kn | about 4 kn |
| Tubes | 4 × 533 mm, plus 2 countermeasure launchers | 6 × 533 mm: 5 for weapons, the sixth for decoys |
| Weapons in the stowage racks | 21 | 13 |
| Reloading one tube | 300 s, by hand with the loading cradle (ESTIMATE) | 75 s, automatic loader (ESTIMATE) |
| Crew | 129 | 31 |
| Station units | feet and knots | meters and knots (uzly) |

**The 688** is a quiet hunter: below 8 knots she is hard to hear, above that she gets noisy fast. She has the BQQ-5
sonar sphere, the towed array, two periscopes and a large crew that does many things by hand: reloading the tubes,
for example, is slow.

**The Alfa** is the opposite: titanium hull, liquid-metal reactor, the fastest and most agile submarine of the Cold
War. Thirty-one men were enough because almost everything was automated: ship control (Boksit), trim (Tan), fire
control (Akkord), reloading the tubes. At high speed, though, she can be heard from far away.

Cavitation is the most important limit: when the screw turns faster than a certain speed, bubbles form and collapse,
and the boat can be heard at great range. The limit rises with depth: at 100 m it is about three times the surface
value, so the deeper you go, the faster you can run without cavitating. On the 688's console the CAV indicator light
comes on when it happens.

## 2.2 The Conn and the other stations

![The 688's control room](../figure/centrale_688.png)

*The 688's control room: at top left the flooding panel (FLOOD CONTROL), then ship control (SHIP CONTROL,
BALLAST CONTROL) with the two planesmen and the ESM; in the center the two periscopes (TYPE 2, TYPE 18) and the
plotting table; on the right the Mk 81 fire control system with its radars, the WCP and the sonar repeater.*

![The Alfa's control room](../figure/centrale_alfa.png)

*The Alfa's control room: the horseshoe of stations around the Signal periscope, with Boksit, Ritm, Molnija, the
TV-1 television, Sozh, Okean, Sargan and Akkord.*

The **Conn** (F9) is the overview of the control room. Below the illustration of the room is the quick status: depth, course,
speed, contacts (and how many have a position), weapons in the water, failed systems, hull integrity, target. A click
on a spot in the room (a console, a periscope, the plotting table) opens the corresponding station. The illustration
is generated with PixelLab; the nameplates, the blinking indicator lights, the radar sweeps and the screens are drawn
by the game. At night the 688's room goes to red light and the Alfa's dims, darker and colder; indicator lights and
screens stay lit.

![The 688's control room at night](../figure/centrale_688_notte.png)

*The 688's control room at night, under red light.*

The room drawn by code in earlier versions is still available with `--grafica-procedurale`, or with
`grafica = "procedurale"` in the preferences (below); it also applies to the captains' portraits (ch. 10).

In the Classic the Conn stops time, as the CONN did in 1989. In the Enhanced it does not: to stop time there
is the pause (§2.7).

You reach the stations from anywhere with the function keys:

| Key | Station | What you do there | Chapter |
|---|---|---|---|
| F2 | Radio | messages, teletype, antennas, ESM | 4 |
| F3 | Status | damage control panel, cutaway of the boat | 7 |
| F4 | Ship Control | rudder, engine order telegraph, depth, tanks | 2 |
| F5 | Periscope | the periscopes, the stadimeter | 4 |
| F6 | Navigation | the chart, waypoints, TMA | 5 |
| F7 | Weapons | tubes, settings, launch, wire guidance | 6 |
| F8 | Sonar | waterfalls, LOFAR, trackers, headphones | 3 |
| F9 | Conn | overview | 2 |

In the Enhanced each station has its console in the lower part of the screen and the outside view above it; the
message bar is always at the bottom. Sonar, Chart, Periscope, Ship Control, Radio and Status are at 960×540 on both boats, and
there the console takes the whole screen.

**The Alfa's consoles** are not the 688's repainted. They have cream and pale green enamel, red nameplates, white dials with a
black needle, orange gas-discharge lamps for the digits and keys that light up: green when the function is active, amber for a
warning, red for a danger. Each station bears the name of its system: Okean the sonar, Sozh the chart, Signal the periscope,
Boksit ship control, Molnija and Bukhta the radio, Ritm the status station. The names of the systems are real; the layout of the
instruments is our reconstruction (**ESTIMATE**), because we found no complete photographs of those stations.

The Alfa's labels are in the game's language, in Latin stencil letters in the style of Soviet nameplates. They stay in
transliterated Russian at Weapons: ORUZHIE V VODE and TORPEDNYE APPARATY. `--consolle no` brings back the earlier consoles, at
640×480.

## 2.3 Shipboard lighting

The room lighting changes the colors of the consoles, as it does on board:

- **white** by day;
- **red** at night on the 688, so you don't lose your night vision before going to the periscope. It comes on by
  itself when it is night outside;
- **blue** in the 688's sonar room, always: the operators watch their screens in semidarkness.

On the Alfa the lighting stays white. Lamps, indicator lights and phosphor screens stay lit in their own colors under
any lighting.

![The 688's panels under red light](../figure/pannelli_688_rossa.png)

*The 688's panels under red night lighting (graphics-kit plate).*

## 2.4 Ship Control (F4)

![The 688's Ship Control](../figure/manovra_688.png)

*The 688's Ship Control station, at 960×540: on the left the ballast control panel, in the middle the dials and the two
yokes, on the right the screen and the engine order telegraph. The boat is going down in a right turn with 15° of rudder.*

Ship control commands work **from any station**, so you can drive the boat while you watch the sonar or the chart.

**Rudder** (keypad 4 and 6, 5 to center). In the Enhanced each press moves the rudder 5°, up to 35°. The boat turns
according to her dynamics: at full rudder the 688 describes a circle of about 560 m and loses a third of her speed.
Touching the rudder disengages the autopilot.

**Engine order telegraph** (`+` and `-`). Nine positions: back full, back 2/3, back 1/3, stop, ahead 1/3, ahead 2/3,
ahead standard, ahead full, ahead flank. The turbine follows the ordered turns in about twenty seconds; the 688 goes
from a dead stop to 20 knots in just under two minutes.

**Depth** (keypad 8 and 2, 0 to hold it). Each press changes the ordered depth by 15 m. The planesman gets there with
a down angle of up to 15°, as doctrine prescribes. Careful: the planes only steer if the boat is moving. With the boat
stopped they do not hold depth, and a boat made heavy by flooding sinks.

**Quick depths:**
- Ctrl+P periscope depth;
- Ctrl+1 150 feet (45.7 m), the safe depth below the keels of surface ships.

**You can't come up from a dead stop.** Below 3 knots the planes give no lift, and the planesman says so when you
press Ctrl+P. The engine order telegraph goes ahead first, and the boat picks up speed slowly: from a dead stop, after
4 minutes, one press of `+` gives 1.4 knots and two give 5.1. When the depth is reached the PERI indicator light comes
on. The steps for raising the periscope are in §4.1.

**Depth** (Enhanced) is keel depth, as on the real 688: at periscope depth it reads about 60 feet
(18.3 m), because the keel sits a dozen meters below the periscope heads. Coming up from 60 m the number decreases
smoothly down to that point. Higher up, toward the surface, it decreases with the draft.

**Autopilot** (`.`): follows the waypoints on the chart (ch. 5) one after another.

**The Ship Control console** (688, Enhanced) is drawn at **960×540** and works with the mouse too. Every instrument shows the
real state of the boat and, wherever it can, controls it:
- **emergency blow**: the two red levers and the pressure gauge for the high-pressure air;
- **the ballast mimic panel**: the water in the forward and aft main ballast tanks, the vents (green shut, red open), water and fire
  in the three compartments, the pumps. Below it, the trim: how many tons the boat weighs above neutral;
- **the hull openings**: one light per opening, green shut and red open. STRAIGHT BOARD in green means you can dive. The tubes open
  when the weapon is armed, the masts when they go up;
- **the warnings**: flooding, fire, rudder, planes, air, pumps, propulsion, and ARRAY when the towed array touches the bottom, is
  damaged or is lost. At the top, three lights: the autopilot, periscope depth, the screw cavitating;
- **speed**: the orange wedge is the ordered speed, the red sector is where the screw cavitates at this depth;
- **the gyrocompass**: the card turns around the boat, the bow is at the top. The orange wedge is the ordered course, the light blue
  arc shows where the bow will be in 30 seconds;
- **depth**, in meters and in feet: the wedge is the ordered depth, red starts at test depth, brown is the bottom from the last
  sounding, the light blue mark is the layer;
- **trim angle, planes and rudder**, heel and vertical speed. The orange wedge is the ordered rudder;
- **the yokes**: the right one turns with the rudder, the left one goes forward and back with the planes;
- **the engine order telegraph**: the lever is the order, the red wedge is the engines' answer. The light of the bell blinks until the
  turns get there. If damaged engines refuse the order, the lever goes back to where it was;
- **the screen**, with five sheets (Tab): PROFILE, the depth over the last minutes with the bottom and the layer; ORDERS, ordered and
  actual; TANKS; SCREW, how fast you can go at each depth without cavitating; LOG, the latest ship control orders.

| Where | Click | Wheel |
|---|---|---|
| compass | comes to that course | the ordered course, 1° (Shift 10°) |
| speed dial | turns for that many knots | 1 knot (Shift 5) |
| depth dial | goes to that depth, in 5 m steps | 5 m (Shift 25) |
| rudder indicator | that much rudder, in 5° steps | 5° of rudder |
| telegraph | that bell; also keys 1 (back full) to 9 (flank), 4 is stop | one bell |
| COURSE, DEPTH and MAX ANGLE knobs | right side 5 more, left side 5 less | turn the knob |
| right yoke | dragged around it gives rudder; a tap on the right or on the left gives 5°, on the hub it goes amidships | 5° of rudder |
| left yoke | dragged up it puts the bow down, dragged down it brings it up; let go and the boat holds the depth she is at | 15 m |
| red levers | **pulled down** they blow all the tanks; a single click does nothing | |
| trim scale | orders that many tons | |
| screen | the tabs | changes the sheet |

An order from a knob or from the wheel goes out when the hand stops. The **maximum angle** (`[` and `]`, from 5° to 30°) applies to
the depth order in progress and to the next ones: 15° is doctrine, 5° is a quiet descent, 30° an emergency. The SOUNDING key gives a
single fathometer ping, which can be heard outside too (§5.5).

![The orders](../figure/manovra_688_ordini.png)

*A course clicked on the compass and the orders sheet. With the pointer on an instrument, the right side of the strip at the bottom says
what a click would order.*

![Ship Control at night](../figure/manovra_688_notte.png)

*At night the console is in red light. The engines are speeding up from ahead 2/3 to full: the screw is already turning for 20 knots while
the boat makes 5, and it cavitates.*

In the Classic the station stays at 640×480, as it was. The Alfa's is in §2.6.

## 2.5 Emergencies

**Emergency surface** (Ctrl+E, or the red levers of Ship Control pulled down; EMER BLOW on the 640×480 panel). High-pressure air empties the main ballast tanks and
the boat rises uncontrollably to the surface, with the bow up as far as it goes (30° in the Enhanced). It is extremely
noisy and hard to stop. You need it when water is coming in faster than the pumps can remove it.

![The emergency blow](../figure/manovra_688_emergenza.png)

*The levers pulled at 200 m, half a minute later: half of the high-pressure air is already gone, the tanks begin to empty and the boat rises
off the scale, with the bow 30° up. VENTS is lit: there is air in the tanks.*

**Going back under** (Ctrl+G, Enhanced only). After a blow the tanks are full of air and the boat stays on the surface whatever depth
you order. Ctrl+G, or the VENTS key, opens the vents: in about fifteen seconds the air goes out, the water comes back in and you can
dive. Opened during the ascent, they stop it.

**Trimming by hand** (Ctrl+K and Ctrl+J, Enhanced only). They flood or pump out half a cubic meter of water in the trim tanks: heavier,
you hold your depth while stopped when something pushes you up; lighter, you make up for the water from a small leak. The deeper you are,
the slower the pumps: half their rate at 100 m, half a cubic meter in four minutes beyond 200 m.

**Emergency dive** (Ctrl+D, Enhanced only). Ahead full and planes on dive, toward a safe depth worked out by the crew:
- at least 45.7 m (150 feet);
- deeper if there are ships within 5 km: the top of the sail has to pass below the deepest keel, with a 10 m margin;
- never deeper than the boat's maximum depth minus 10 m, nor within 15 m of the bottom.
You need it when you are caught on the surface or at periscope depth by an approaching ship.

**Bottoming** (Ctrl+F, Enhanced only). The boat slows to about 3 knots, goes down gently toward the bottom, stops the
engines 3 m before the target depth (the bottom minus 1 m), so at about 4 m off the bottom, and settles, a little
heavy so as to stay down. Stopped and with the screw idle she makes very little noise, and enemy active sonar has a
hard time separating her echo from the bottom's. Aircraft MAD still finds her, though.
The crew refuses the order, and explains why, in these cases:
- with the towed array streamed (the “array”);
- if the bottom is below test depth;
- if the bottom slopes more than 5°.
An engine or depth order gets the boat moving again: the tanks are pumped out and she comes back up.
**The bottom is not the same everywhere** (Enhanced only). The type depends on the theater and on the depth:
- **mud:** after a minute on the bottom it begins to hold the hull, completely after 10 minutes. Getting under way
  from a stop, you stay stuck for up to 3 minutes; engines ahead shorten the wait (“The mud is holding us on the
  bottom”);
- **rock:** scraping along the bottom at more than half a knot risks the rudder or the sonar dome, and scratches the
  hull (“Hull scraping on the rocks”);
- **the sea suctions:** after half an hour on mud they can clog. The cooling system fails and propulsion drops to half
  (“Sea suctions clogged with mud”). This is why nuclear boats avoid bottoming.

The same rules apply to the AI. The details are in Volume 2, chapter B2.

**Rig for ultra-quiet** (Ctrl+S, Enhanced only). The crew works quietly: for now this affects tube reloads, which take
twice as long but make no noise (ch. 6).

## 2.6 Alfa ship control

![The Alfa's Ship Control](../figure/manovra_alfa.png)

*The Alfa's Ship Control, at 960×540, with the program running: on the left speed and engine order telegraph, in the middle
Boksit's two channels, COURSE and DEPTH, with the single lever, on the right the ПОКС panel with the boat and its openings.*

On the Alfa ship control is automated, as it really was: one man, one lever. The commands in §2.4 work here too; in addition
there are these systems (Enhanced only).

**Boksit**, the ship control system. Course and depth are twin channels: each has its white dial, the ORDERED roller counter
with its knob and three mode keys:
- **MANUAL**: you steer with the lever. Switching to manual puts the rudder amidships, or levels the planes;
- **AUTOMATIC**: Boksit holds the ordered course or depth. Switching to automatic holds the present ones;
- **PROGRAM**: a sequence of legs, the waypoints on the chart. At each leg Boksit turns, changes depth and sets the speed
  by itself. The LEGS lamps, from 1 to 9, tell how far it has got.

The mode follows your hand: giving rudder or angle switches to manual, asking for a course or a depth switches to automatic.
Ctrl+B changes the course mode, Ctrl+U the depth mode. Ctrl+T loads the chart's waypoints into the program, up to nine, with
the depth and speed of that moment. Touching the rudder takes you out of the program.

**The single lever** governs both axes: forward dives, back rises, sideways turns. A spring brings it back to the center: when
you let go, the rudder returns to zero and the boat holds the depth it is at. A touch is one step, 5° of rudder or 15 m; a touch
on the hub puts the rudder amidships.

**The other instruments:**
- **speed**: the dial is red from the speed at which the screw cavitates, the orange wedge is the order. Below it, the nine
  telegraph keys, the ENGINES scale and the digits for the ordered knots, the revolutions and the knots from which you make
  noise at this depth;
- **depth**: test depth at 400 m, scale to 600;
- **steering**: bow and stern planes, rudder, the heel and pitch pendulums, the TURN rate in degrees per minute and the depth
  RATE in meters per minute. The angle knob is the maximum angle of §2.4;
- **the lamps** PROGRAM, PERI (you are at periscope depth) and CAVITAT., and the digits with the sea state and the bottom;
- **the ship control repeater**, with the 688's five pages: PROFILE, ORDERS, TANKS, SCREW, LOG.

| Where | Click | Wheel |
|---|---|---|
| speed, COURSE and DEPTH dials | orders that value | one step |
| ORDERED counters, angle knob | to the right more, to the left less | turn the knob |
| telegraph | that bell, from 1 to 9 | one bell |
| single lever | drag it; a touch is one step | |
| LEFT, AMIDSHIPS, RIGHT, UP, DOWN, HOLD | the order written on the key | |
| PERI. DEPTH, MID DEPTH | periscope depth; 46 m, the safety depth | |
| trim scale | orders that many tonnes | |
| repeater | the tabs | changes page |

**ПОКС (POKS)**, the tank panel:
- **BLOW**, the emergency blow, like Ctrl+E. The button is under a striped cover: the first click lifts it for four seconds,
  the second blows all the tanks;
- **VENTS** (Ctrl+G): opens the vents, the air escapes from the tanks and the water comes back in. Stops a rise after a blow;
- **FLOOD and PUMP** (Ctrl+K and Ctrl+J, §2.5): half a cubic meter in the trim tanks. With Tan on they do not respond, and
  the key reads TAN DOES IT;
- **the cutaway boat**, with the six compartments, and twelve lamps for the openings: the six tubes, the bow and stern vents, the
  Signal, the mast, the radar, the escape capsule. Green shut, red open;
- **the gauges** LEAKS T, the water taken in; TRIM T, the tonnes away from neutral; AIR BAR, the pressure in the flasks;
- **the eight red windows**: flooding, fire, rudder, planes, air, pumps, propulsion, tanks;
- **the other keys**: bottoming, single sounding, Signal, mast, radar, silent running, emergency dive, message log.

**Tan**, the automatic trim system (Ctrl+N, TAN key). When on, it keeps the boat neutral: it compensates for the
weight of weapons fired and mines laid, for hull compression with depth and for the water from small leaks, as long
as the trim tanks can keep up. It switches itself off if the pumps drop below half efficiency. When off, you trim by
hand.

![The blow on the Alfa](../figure/manovra_alfa_casse.png)

*After the emergency surface, with the TANKS page on the repeater.*

**Akkord**, the fire control system (at the Weapons station):

![The Alfa's Weapons](../figure/armi_alfa.png)

*The Alfa's Weapons: Akkord with the three targets (CEL 1-3) and the ЦУ button (TSU, designation), Sargan with the
six tubes. Above, the repeaters: weapons in the water and the tubes with their loads.*

- it holds up to **three targets**. Ctrl+A (or ЦУ) puts the current target in the first free slot, otherwise in the
  slot of the one designated longest ago. Ctrl+5, Ctrl+6 and Ctrl+7 (or the CEL buttons) choose which one goes to the
  launch. A lost contact frees its slot;
- **an Akkord casualty locks out all weapons**, as it really did: if fire control drops below half efficiency from
  damage, you cannot arm, fire or change settings. What remains is wire guidance for torpedoes already in the water
  (Z, X, 8, 9, C, D, Y and DIRECT) and tube reloading, which is mechanical. When repairs bring it back up, the weapons
  come back.

## 2.7 Time

- **Pause** (P): stops everything. In the Enhanced the Conn does not stop time; the pause does.
- **Time compression** (Page Up and Page Down): doubles or halves the speed of time, from 1× to 64×. Above 8× the
  shipboard audio goes silent, and comes back when you slow down.
- **Compression drops back to 1× by itself** (Enhanced) at every event that calls for the captain's attention: a
  detection, an enemy launch, a hit, a sighting, damage, an incoming ping, an aircraft overhead, a gunfire salvo, and
  every critical message.
- During a mission F1 opens the relevant encyclopedia entry (the weapon in the selected tube, the periscope, the
  target or your own boat) with time stopped.

## 2.8 Shipboard messages

In the original the crew's messages scrolled through the bar at the bottom and were lost. In the Enhanced:

- messages go into a queue and each one stays on screen for 2.5 to 7 seconds, depending on its length. The queue
  holds at most six messages: beyond that, the oldest normal ones are dropped (they stay in the log), and a message
  repeated back to back is discarded;
- critical alerts jump ahead of the others and interrupt a normal message that has already been read;
- long messages wrap onto two lines instead of being cut off;
- **Ctrl+L** opens, from any station, the log of all the mission's messages, with mission time and the critical ones
  in yellow.

In the Classic only the last message remains, as in the original.

## 2.9 The keys

Table of the default keys, grouped by use. The complete reference, command by command, screen by screen and station by
station, is in Appendix A.

| Use | Keys |
|---|---|
| Stations | F2 Radio, F3 Status, F4 Ship Control, F5 Periscope, F6 Navigation, F7 Weapons, F8 Sonar, F9 Conn |
| Rudder | keypad 4 and 6 (5° steps), 5 to center |
| Depth | keypad 8 and 2 (15 m), 0 holds depth; Ctrl+P periscope depth, Ctrl+1 150 feet |
| Engine order telegraph | `+` and `-` |
| Autopilot | `.` |
| Emergencies | Ctrl+E surface, Ctrl+D dive, Ctrl+F bottom, Ctrl+S rig for ultra-quiet |
| Periscope, antenna and radar | U periscope, N antenna, H stadimeter, Ctrl+R radar, Ctrl+M BQS-15 (688) |
| Weapons | R, A, M tubes 1, 5, 7; L launch; G target; S next torpedo; Z X Y wire guidance |
| Alfa | Ctrl+B, Ctrl+U, Ctrl+T Boksit; Ctrl+N Tan; Ctrl+G vent; Ctrl+K, Ctrl+J trim; Ctrl+A, Ctrl+5-7 Akkord |
| Chart | Ctrl+O fixes (realistic navigation), Ctrl+H bottom display, Ctrl+I DIRECT, Ctrl+X clears the overlay |
| Time | P pause, Page Up and Page Down compression |
| Classic sounds | Ctrl+Q mute, Ctrl+N no samples (as in 1989) |
| Miscellaneous | Ctrl+L message log, Ctrl+W intercept (torpedo warning), F1 encyclopedia, F10 screen output (crisp, sharp, sharp with CRT), Alt+Enter full screen or window, F12 screenshot, Esc exits |

**Custom keys.** Every command can be moved to other keys:

1. `melchior688 --scrivi-tasti tasti.toml` writes the file with all the commands, the default keys and a line of
   explanation for each;
2. edit the file: one key or a list of keys per command, `""` to remove it; the names are letters and digits,
   F1-F12, `Tastierino 0`-`9` (keypad), Su, Giu, Pag Su, Invio, Esc, Tab, Spazio (Up, Down, Page Up, Enter, Esc, Tab,
   Space), with `Ctrl+` in front; `Alt+` works only with Invio; `Maiusc+` (Shift) works for keys that are not letters (Shifted letters arrive as
   plain letters);
3. copy it to `~/.config/melchior688/tasti.toml`, or pass it with `--tasti tasti.toml`.

**Preferences.** Next to the keys, `~/.config/melchior688/preferenze.toml` holds the choices that carry over from one
game to the next. The game writes it by itself whenever one changes. Among others, the phosphor persistence of the 1989
sonar (§3.10) and the screen graphics:

```toml
[sonar]
persistenza = 1   # 0 breve, 1 normale, 2 lunga
[schermo]
uscita = "nitida"     # nitida o sharp_bilinear (F10)
crt = false
intero = false        # schermo intero (Alt+Invio)
grafica = "pixellab"  # Enhanced: centrali e ritratti pixellab, o procedurale (disegnati dal codice)
```

`grafica` is changed by hand in the file, or for a single game with `--grafica-procedurale`. The Classic is not
affected by it.
