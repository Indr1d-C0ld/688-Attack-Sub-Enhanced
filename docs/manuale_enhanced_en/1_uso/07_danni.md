# 7. Damage and damage control

In 1989 a hit took off a percentage and knocked out a system. In the Enhanced a nearby explosion shakes the boat,
opens hull breaches, ruptures piping, starts fires; the water comes in at the pressure of the depth, adds weight,
changes the trim; the crew rushes to plug the leaks. This chapter explains what happens and what the captain can do.
The full model is in Volume 2 (chapters B3 and E2).

The Classic keeps the original's damage.

## 7.1 The boat's damage model

**The compartments.** The pressure hull is divided by watertight bulkheads: on the 688, the forward compartment
(control, berthing, torpedoes), the reactor and the engine room. Between the pressure hull and the outer hull are the
tanks. A ballast tank torn open, by a collision or by a gunfire hit forward or aft, no longer holds air. Each
compartment has its own volume, its own water, its own fire, its own smoke and its own oxygen.

**The shock.** An underwater explosion strikes with its **shock factor**, which grows with the charge and falls off
with the distance. The thresholds, from the sources:

| Shock factor | Effect |
|---|---|
| 0.05-0.1 | instruments and lights: the palette flickers, the view jolts, minor and brief casualties |
| 0.1-0.3 | damaged equipment, leaks from seals and piping; possible reactor SCRAM |
| 0.3-0.6 | flooding from localized ruptures |
| above 0.6-1 | pressure hull rupture: the boat is lost |

The deeper you are, the lower the thresholds: the hull is already under stress.

**Hull breaches.** The water comes in under pressure: the deeper the breach, the stronger the jet. A 5-inch hole takes
on 0.16 m³ a second at 20 m and 0.60 at 300 m. The water collects at the bottom of the compartment, adds weight and
shifts the trim: a flooded forward compartment puts the boat down by the bow.

**The bulkheads** hold up to a certain pressure difference; beyond it they give way, and the water (or the smoke)
passes into the next compartment.

**The systems** are thirteen, each from 0 to 100%: sonar computer, targeting sonar, diving planes (“planes” on screen),
high-pressure air, towed array, engines, rudder, pumps, periscope, antenna, propulsion, bow sonar, inertial navigator.
The inertial navigator's gyros suffer from shock more than the other systems, and water in the control compartment
stops it: below half efficiency the position is reckoned with the log and drifts away from the truth (ch. 5). A damaged
system works worse instead of shutting down: engines at 75% give three quarters of top speed, and lower orders stay as
they are; jammed planes stay at the angle they had; the periscope below half efficiency won't go up.

**The SCRAM.** A heavy shock can shut down the reactor. So can a big fire or water in the reactor compartment, and then
it stays shut down as long as the compartment is burning or flooded. After a SCRAM from shock, propulsion comes back in
5-20 minutes. In the meantime the emergency propulsion motor gives a low speed on the reserve battery, which lasts about
two hours. If the battery floods or burns, with the reactor down there is no more power: the boat stops, and so do the
pumps.

**Fires.** A fire doubles in two minutes as long as there is oxygen. In a closed compartment it uses it up and goes out
on its own below 12%, in about ten minutes. The danger is high-pressure air: a big fire can rupture a line, and the air
from the flasks keeps it alive and gets used up, leaving less air to surface with. Smoke fills the compartment in a few
minutes; the fire burns through the hull seals and spreads to the neighboring compartments. In the torpedo room a fire
can set off the warheads: what blows up is what is aboard, so an empty torpedo room doesn't blow up, and a full one is
the greatest danger. Flooded batteries give off chlorine. On the Delta III, water in the compartment of the
liquid-propellant missiles makes the propellant react, as on K-219 in 1986: an explosion and toxic smoke.

**Collapse.** Below test depth the hull suffers; at collapse depth it gives way. The true collapse depth varies from
boat to boat (between 1.1 and 1.8 times the design depth, as in historical collapses) and drops with damage. When the
hull gives way, the compartments implode one after another.

**The crew.** Smoke, fire and water cause injuries and deaths. The debriefing and the ceremony take them into account
(ch. 10).

## 7.2 The Status station and the cutaway

![The 688's damage control panel](../figure/stato_688.png)

*The 688's damage control panel, at 960×540, after a nearby explosion: the full cutaway above; below it, the lens on the
hardest-hit space, the systems in repair order, the compartments with their levels and the crew's reports.*

The Status station (F3) shows the cutaway of the boat, with the hull's real profile and, inside it, the decks, the
bulkheads, the machinery, the racks with the actual load. Over the cutaway you see the condition of the boat:

- the water in each compartment, tilted with the trim;
- the hull breaches with their jet and bubbles;
- flames and smoke;
- gutted or imploded compartments, failed bulkheads;
- the tanks with the air from the blow; a ballast tank torn open shows the tear in the plating, and the air sent into it
  escapes from there in bubbles;
- the emergency lights in the reactor compartment after the SCRAM;
- failed systems, with an outline that pulses red as in the Classic;
- **the damage control parties**: blue figures at the breaches and at the repairs, amber ones with masks and nozzles at
  the fires, the yellow hose of the pumps.

**The Status console** (688, Enhanced) is drawn at **960×540** and also works with the mouse. Every instrument shows the real state:
- **the three warning lights** at the top: FLOODING, more than half a ton of water aboard; FIRE; SCRAM, the reactor shut down;
- **the cutaway** across the full width. The strip under the keel says what is in each compartment; the yellow bracket marks the one
  in the lens. A sealed compartment has red bulkheads, one being evacuated yellow ones, with a plate counting the seconds;
- **the lens**: one compartment enlarged (Tab moves to the next one, then back to the hardest hit; Shift+Tab goes backward);
- **the four gauges**: depth in hundreds of meters (green down to test depth, 290 m; yellow and red lie beyond), pitch,
  high-pressure air, the reserve battery;
- **the thirteen systems** in repair order. The solid bar is what they deliver, the hatching what the parties can still recover, and
  what lies past the red mark is lost for good. One figure for each party at work;
- **the three compartments**: the level tubes for water, fire, smoke and oxygen (a full tube is normal air, 21%; yellow below 17%, red
  below 12%, when the fire goes out), one lamp per party (cyan repairs, amber plugs or fights fire, green pumps) and the door
  light;
- **the screen**, with five sheets (key 5): REPORTS, what the crew says, latest first; PARTIES, who is doing what and where; HULL, the
  water in each compartment and how much comes in or goes out per minute, the breaches, the bulkheads, the tanks; PLANT, what still
  works; HISTORY, the chart of water, fire and air over the last half hour.

| Where | Click | Wheel |
|---|---|---|
| cutaway, level tubes of a compartment | the lens goes there; again, back to the hardest hit | the next compartment |
| lens | holds it where it is, or puts it back on the hardest hit | the next compartment |
| a door light | seals; during the evacuation, shuts at once; with the doors shut, reopens | |
| a system's row | selects it; again, to the top of the repairs | the row before or after |
| FLOODING and FIRE lights | the lens on the most flooded compartment, or the one burning hardest | |
| screen | the tabs | scrolls the sheet |
| SURFACE key | two clicks: the first asks for confirmation (Ctrl+E on the keyboard is immediate) | |

The depth at which the hull really fails is not shown: on board only the test depth is known, and the HULL sheet says whether the
structure is deformed.

![The Alfa's damage control panel](../figure/stato_alfa.png)

*Ritm, the Alfa's damage control panel, after a nearby explosion: the cutaway with the six compartments and the mimic panels;
below, the on-board television, the compartment modules, the systems register and the screen.*

**The Ritm console** (Alfa, Enhanced) is drawn at **960×540**. The cutaway is like the 688's, with the compartments in Roman
numerals: I torpedoes, II batteries, III central command post, IV reactor, V turbines, VI auxiliaries. There are few men on board
and the machinery spaces are empty, so you watch from a distance:
- **the on-board television**, in black and white, in place of the lens: channels I to VI and AUTO, which goes to the worst hit
  compartment. You see the water rising, the smoke and the fire; if the space floods, CAMERA LOST appears;
- **three mimic panels**, with the names of the real systems: GAMMA for reactor and turbines, TEMBR for sonars, periscope, antenna
  and navigator, TAKT-T for planes, rudder, air and pumps. Each lamp is a system: green from 90% up, amber from 50%, red below.
  The power and the primary temperature follow the revolutions (**ESTIMATE**);
- **six warning windows**: TEMP. OVER 60°, SMOKE ABOARD, LOW OXYGEN, LOW HP AIR, LOW BATTERY, HULL DEFORMED;
- **the six OTSEKI modules**, one per compartment: four eight-lamp scales for water, fire, smoke and oxygen, two lamps for the
  parties and the door key. III is the command post and cannot be sealed;
- **the four dials**: depth in hundreds of meters (test depth 400), pitch, high-pressure air, battery;
- **the register** SYSTEMS, IN REPAIR ORDER, in orange digits, and **the screen** with the 688's five sheets: REPORTS, PARTIES,
  HULL, PLANT, HISTORY.

The Alfa has two parties.

| Where | Click | Wheel |
|---|---|---|
| cutaway, television channels | moves the camera to that compartment | |
| door key | shuts at once; again, reopens | |
| lamp on a mimic panel, register row | selects the system; again, puts it at the top of the repairs | on the register, the row above or below |
| screen | the tabs | scrolls the sheet |

The keys are the 688's (§7.3).

![A fire seen on television](../figure/stato_alfa_incendio.png)

*A fire among the auxiliaries (VI), behind shut doors: the television keeps an eye on it while it uses up the oxygen in the space.*

You feel the damage outside the Status station too: the lights flicker and the view jolts with the shock, and the
crew's reports come up in the message bar (“fire in compartment C2”, “repaired: propulsion at 100%”).

## 7.3 Damage control

The crew works on its own, with the priorities of doctrine:

1. sound the alarm;
2. plug the breaches;
3. fight the fires: all free parties, split among the fires. In the smoke, wearing masks, they work at half speed;
4. repair: propulsion, steering, sensors.

The pumps work on their own, but they lose capacity with depth: at 200 m they no longer remove any water. The parties
work only where people can be: not in flooded, gutted or smoke-filled compartments.

**What the captain can do:**
- **go up**: the pumps work better, the breaches take on less water, and the surface is the way out;
- **go fast**: at high speed the planes hold up a heavy boat (100 t of water can be held at 15 knots with 11° bow up);
  stopped, she sinks;
- **emergency surface** (Ctrl+E): the last card. The air from the flasks empties the tanks, but at depth it empties
  little (at 300 m, a thirtieth of what it does at the surface). On the way up the air expands and the ascent speeds
  up.

**Orders to the parties.** On their own they don't seal anything off and don't change the order of repairs: that is
your call, with the row of buttons at the Status station.

| Button | What it does |
|---|---|
| **1 SEAL** | on the compartment shown. The parties leave at once; on the 688 the doors shut after one minute |
| **1 SHUT NOW** | during that minute: the doors shut now, and whoever hasn't come out yet stays inside |
| **1 REOPEN** | with the doors shut: the parties can go back in, and whoever was inside comes back out |
| **2 UP, 3 DOWN** | select a system |
| **4 TOP** | moves the selected system to the top of the repairs. Breaches and fires always come before systems |
| **5** | the screen's next sheet |

![Evacuating the engine room on the 688](../figure/squadre_688.png)

*Evacuating the engine room on the 688: the plate on the cutaway and the door light count the seconds, and key 1 is now SHUT
NOW. The screen is on the PARTIES sheet.*

![The damage history](../figure/stato_688_storico.png)

*The HISTORY sheet: the water aboard, the fire and the air in the flasks, minute by minute.*

![The damage control panel at night](../figure/stato_688_notte.png)

*At night the console is under red light.*

If you haven't chosen a compartment with Tab, button 1 acts on the hardest-hit one and from then on stays on it, even
if another becomes more serious. The command post can't be sealed: C1 on the 688, III on the Alfa.

**When to seal.** A small fire the parties put out in a minute: sealed off, it lasts more than twenty minutes, and on
the 688 you lose the engines. A large fire the parties don't shorten, but all of them stay on it and nobody repairs
anything else: there sealing pays off. It is not an everyday order: a single nearby torpedo seldom starts a large fire.
It happens after an internal explosion or with the parties already busy. **Sealing does nothing against water:** the
bulkheads are already closed, and the breaches take on water as before.

**The 688 and the Alfa.** On the 688 the engine room is manned, 19 men: evacuating it takes a minute, shutting at once
leaves inside whoever hasn't come out, and with the engine room shut the engine drops to 15%. On the Alfa the machinery
compartments are unmanned: they shut at once, nobody stays inside, and the engine doesn't suffer. AI boats don't seal
compartments and don't change priorities.

Whoever stays inside dies if the compartment becomes lethal before you reopen it, and the debriefing counts them among
the dead. Reopening on a live fire lets the oxygen back in and the smoke passes to the neighbors: the fire can flare up
again. The details are in Volume 2, chapter B3 §2.13.

![The PARTIES sheet on the Alfa](../figure/squadre_alfa.png)

*The PARTIES sheet on the Alfa, with the turbines (V) shut: no evacuation and nobody inside.*

## 7.4 When things go wrong

The signs to watch for:
- depth increasing on its own: the boat is heavy. More speed and an up angle, or else blow;
- the trim tilting: the water is at one end;
- high-pressure air dropping: less reserve for surfacing;
- depth getting close to test depth.

A boat flooded at depth and stopped doesn't come back up. The rule of doctrine is that lift from the planes is faster
than ballast: first speed up and climb, then blow.

**Under the ice** you can surface only where there is open water (a polynya) or thin ice (nilas); the canopy display
marks them. Coming up under real ice is a collision from below. Ice keels are fixed obstacles too. When the sail hits
one, the damage is that of a collision: the sail, the masts, the periscopes and, if the impact is hard, the hull.
Afterward the boat stays 2 m below the keel and proceeds at a fifth of her speed until she moves away from it (chapter 9
and Volume 2, E11).

## 7.5 Ships that are hit: how they sink

Enemy ships (and friendly ones) have the same kind of physics. Each ship is divided into watertight cells along the
hull and in height; hydrostatics computes at every moment how she floats, at any trim.

A torpedo under the keel, a mine, a missile, a gunfire hit do different things:
- **the torpedo under the keel** lifts the ship with the bubble and then lets her drop: the hull girder can snap, and
  the ship breaks into two sections;
- **the contact torpedo** opens a large breach in the side: the ship takes on water and lists;
- **the missile** strikes above the waterline: fires, often, fed by the fuel it still carries;
- **the gunfire hit** goes through the side plating and bursts inside: a smaller hole, a few fires, rarely the
  ammunition magazine. A warship takes many hits before sinking.

**Magazines and fuel.** Each ship carries her ammunition in magazines, with their protection, and her fuel. When a
magazine blows up, what matters is how much explosive there is relative to the tonnage:
- a small ship (a patrol boat, a corvette with missiles on deck) blows up and disappears;
- a frigate usually breaks in two;
- a carrier often stays in one piece, with the breach and the fire.

Fire in the hangar and at the deck launchers spreads below decks. With the hangar ablaze the ship loses her helicopter: she launches no more, and the one in the air comes back aboard and doesn't take off again.
The crude of a burning tanker pours out of the breaches and burns on the sea around the ship. A tanker in ballast has
no crude, but the vapors of the empty tanks can explode and break her. All tankers are laden, except those the mission
declares in ballast.

The ways of sinking come from the simulation, not from a chosen animation: on an even keel, by the bow or by the stern,
capsizing, broken in two, from a magazine explosion, or burning and still afloat. Tankers burn for a long time. Ships
have their own damage control: they can save themselves, withdraw, call for help or be abandoned.

Through the periscope you see everything: the ship listing and going down by the bow, the black breach, the soot, the
masts falling, the smoke bent by the wind, the wreckage after the sinking. The drawing comes from the same 3D model as
the sprites, set at the computed trim: what you see is what happened.

**Enemy submarines that are hit** have the same model as our boat. They can implode and sink (then oil and debris on
the surface), or attempt an emergency surface and come up damaged, visible through the periscope.
