# 6. Weapons

A torpedo in the water is one more noise in the sea: whoever hears it knows where it came from. In the Enhanced,
weapons have their own timings, their own settings and their real limits. This chapter follows a weapon from the depot
to the target. The data for each weapon (speed, range, depth, warhead, years in service) are in the tables of Volume 2
and on the Museum cards (F1).

## 6.1 The torpedo room: the loadout before the mission

![Torpedo room](../figure/sala_siluri.png)

*The 688's torpedo room: on the left the depot, in the center the compartment with the tubes, the decoys and the rack,
at the bottom the card of the selected weapon with its silhouette to scale.*

From the briefing, F7 opens the torpedo room (Enhanced only). Here you choose what to take aboard and what to have in
the tubes when you sail.

- **On the left, the depot**: your own navy's weapons, with how many are left. Grayed out are the ones you cannot
  take, with the reason on the card: “in service since …,” “retired in …,” “denied by the mission,” “what-if,”
  “AI only,” “nuclear.”
- **In the center, the compartment**: the bow tubes with the weapon loaded, the decoy launchers, the rack with its
  slots. The spaces are shared: torpedoes, encapsulated missiles and mines take up the same spaces, and each weapon
  takes its own share (a short mine takes half a space). Below are the totals and the warnings: empty tubes, free
  spaces, missing decoys, what-if weapons.
- **At the bottom, the card**: the silhouette to scale, guidance, speed, range, warhead, year of service, spaces,
  weight, diameter, the source with its confidence, and the **efficacy**, from zero to three stars, against
  submarines, ships, land targets and as a mine (game ESTIMATE).

**Controls:** the up and down arrows select the weapon; right puts it aboard (in the rack, among the decoys or in the
vertical tubes), left takes it off; 1-6 put it in a tube, take it out or swap it. X empties everything, D restores the
original's standard load. Enter puts to sea (with warnings it asks for confirmation), Esc goes back to the briefing.

**Loadouts by mission.** C, or a click on the loadout button, opens the list of loadouts by mission. For each entry it
tells you what would actually come aboard with this mission's depot. The arrows and Enter, or a click on the row,
apply it; Esc or a click outside closes the list without changing anything. Tab and S do the same without opening the
list: Tab moves to the next loadout, S applies it. Afterward you can change everything by hand. In the list:

- **in yellow**, the loadout the mission recommends. It is only a suggestion: it is not applied by itself;
- **ABOARD** marks the entry that matches the current loadout;
- **ADAPTED** means the depot or the year does not allow that loadout in full: below it, “NOT IN DEPOT” says what is
  missing;
- **DEV 12/100** is the deviation from the mission's standard loadout, which weighs on your career efficiency
  (chapter F2);
- **grayed out**, the entries that here come aboard identical to a row above: with this depot they are not an extra
  choice.

The depot rules: in a mission without mines, the ASW barrier and minelaying loadouts come aboard as torpedo loadouts.
Across 86 missions, the 688 has from 2 to 6 truly different choices out of 9 (4 in most cases, 35 missions out of 59),
the Alfa 5 out of 7. The loadout you sail with, if you touch nothing, does not change.

**What really changes.** Weight does not matter: a few dozen tons out of seven thousand. What matters is the number of
rounds of each type, what is already in the tubes at first contact, and reload times. The debriefing also judges the
loadout: sailing on a minelaying mission without mines gets noticed.

**1989.** Weapons follow the year: the ADCAP, just entered service, can be taken six at most; the MOSS on the 688 is
what-if and only the modern mode loads it. Missions can deny weapon types or declare a depot of their own.

## 6.2 The Weapons station and the tubes

![The 688's weapons](../figure/armi_688.png)

*The 688's Weapons station: on the left the Mk 81 fire control with the settings of the torpedo in the selected tube,
on the right the tube panel with the RDY, FLD, DOOR and WIRE lights. Above, the repeaters: weapons in the water, the
tubes, the loadout and the reload.*

Each tube goes through these states: **empty**, **reloading** from the rack, **loaded** (the weapon in the tube, dry),
**arming** (flood, equalize, open the outer door: 20 seconds), **armed**.

A click on the tube, or its digit, does the natural thing for its state:
- empty: starts the reload, or queues it if two are already under way;
- reloading: cancels it, and the weapon goes back to the rack;
- loaded: arms it;
- armed or arming: disarms it, and the weapon stays in the tube.

**Reloading** takes 300 seconds per tube on the 688, which loads with the loading cradle, and 75 on the Alfa, which has
an automatic loader (ESTIMATES). At most two at a time. After a launch it starts by itself, and once the reload is
done the tube arms. **It makes noise**: one bang for every minute of work, which the enemy can hear. When you **rig for
ultra-quiet** (Ctrl+S) it takes twice as long but makes no noise.

**Ctrl+V** puts the next weapon from the rack into the selected tube. The swap costs a full reload; an armed tube must
be disarmed first.

**Weapons in the water.** At most four at a time on the 688 and six on the Alfa, as in the original: torpedoes and
decoys.

**L (launch)** fires from the selected tube at the designated target. **G** chooses the target: time stops, a letter
or Tab chooses the contact, Enter confirms, Esc clears the target.

## 6.3 Torpedoes

In the Enhanced a torpedo has a seeker that listens, a wire that guides it and a limited run. The models are those of
1989: the American Mk 48 and Mk 48 ADCAP, the Soviet USET-80 and TEST-71M, the British Tigerfish, the lightweight
Mk 46 carried by aircraft, the SET-65 and the 53-65K.

**The settings** of the torpedo in the selected tube are changed before launch: Tab chooses the field, `[` `]` the
value.

| Field | Values | What it does |
|---|---|---|
| Course | in 10° steps | the initial run course, if you do not guide it |
| Mode | passive, active, mixed | mixed listens while searching and switches to active for acquisition |
| Speed | low, high | high gets there sooner, low goes farther and the seeker hears better |
| RTE | in 500 m steps | the run distance before the seeker enables |
| Run depth | in 15 m steps | the depth until enabling |
| Search depth | in 15 m steps | the depth at which it searches |
| Ceiling | in 5 m steps | above it, it does not attack: protects friendly ships and the surface |
| Floor | in 50 m steps | below it, it does not attack |
| Pattern | snake, circle, straight | how it searches after enabling |
| Anti-circular run | yes, no | it shuts down if it points at the launcher after enabling |

**The run.** The torpedo runs out to the RTE, then searches (in a ±30° snake or in a circle). When the seeker hears
something it checks it for a few seconds, then chases it, aiming ahead at the future point, and goes to high speed. If
it loses contact, it circles to find it again. It ends up exploded (the proximity fuze arms after 500 m), shut down, or
at the end of its run.

**The seeker.** In passive it picks the loudest source, in active the strongest echo, within a cone of ±40-50° around
the bow. A layer between the torpedo and the target halves its range. It ignores whatever is outside the band between
ceiling and floor.

**The wire** connects the torpedo to the boat: 30 km pay out from the torpedo, 3 from the boat. The seeker's bearings
come back along the wire (range only in active), as does the warning of a stationary source: maybe a decoy. The wire
breaks if the boat goes faster than 12 knots or turns faster than 2° per second for more than 5 seconds: with a wire in
the water you have to maneuver gently.

**Wire guidance** (at the Weapons station):

| Key | Command |
|---|---|
| S | next wire-guided torpedo |
| Z, X | course 10° to port or to starboard |
| 8, 9 | depth 15 m shallower or deeper |
| C | active seeker |
| D | shutdown: the torpedo stops and sinks without exploding |
| Y | cut the wire |
| Ctrl+I | DIRECT: from the chart, the torpedo toward a point (arrows or click, Enter) |

The operator can also have the seeker reject a source (a decoy) or assign it one.

In the Classic the 1989 controls remain: SELECT, DIRECT, SEARCH and DETONATE. **In the Enhanced there is no
DETONATE**: torpedoes of the period did not have it. Shutdown takes its place.

## 6.4 Missiles

The 688 fires the Harpoon (antiship, encapsulated) and the Tomahawk, antiship or land attack, from its tubes; the
688 Flight II boats also from their 12 vertical launch tubes. Launching follows the original's rules: at periscope
depth, with an identified target for the antiship versions. The land-attack Tomahawk (TLAM-C) only needs periscope
depth and goes on record as a launch. The TLAM-C does not use the antiship Tomahawk's handler: a mission that wants to
count land attacks declares its own `armi.attacco_terra` handler; without one, the launch stays only in the log. In
the Enhanced the TLAM-C has its own mission library and its own order (below).

**Mission 0A, “Hit and Run,” in the Enhanced.** Load the antiship Tomahawks (TASM) into the tubes, not the land-attack
ones: the mission counts only the TASMs. You have 5 minutes to fire all four, from periscope depth; then it pays to run
for Copenhagen waters.

**Catalog missiles in the Enhanced.** A catalog missile in a tube has its own preparation (power-up, alignment, ready)
and launches when it is ready: a valid, aligned fire plan (RDY) and the slide valve on its side clear. The original's
checks (solid track, minimum range, periscope depth) then do not apply: the fire plan replaces them. If it is not
ready, the launch is refused with “Can't launch another yet, Captain.” Weapons outside the catalog follow the original's rules.

In the Enhanced you see and hear the launch: the capsule broaching, the booster, the smoke, for the firing-page
missiles and the TLAM too; the capsule caps and the booster make their transients on sonar, which the enemy hears.

![The missile firing page](../figure/pagina_tiro_missili.png)

*The firing page with tube 1 loaded with the Harpoon (test scene PROVA_M1_ANTINAVE): at the top the chart of the area
with the contacts, at the bottom the Mk 117 with the target source, the mode, the search, the terminal phase and the
preparation, on the right the launch console with the tubes.*

**The firing page** (F7, Enhanced). When the selected tube holds a Harpoon or an antiship Tomahawk, F7 opens the firing
page by itself; Tab goes back to the torpedoes.
- **The firing chart**, at the top, shows:
  - where you think the target is, with its ellipse;
  - the point where the missile expects it, the route, where the seeker switches on;
  - the area it will search;
  - the contacts that fall inside it, with a warning if they are neutral or friendly (friendlies only if you have
    classified them);
  - the 3-mile circle around the launch point, where the ASW ships will come.

  Missiles in flight are a dashed estimate, “ESTIMATE”: you do not know where they really are.
- **The console**, at bottom left, has one row per parameter. Up and down choose the row, left and right the value:
  - **SOURCE:** where the target data come from. It can be the TMA (the MATE solution reaches the tubes by itself),
    the periscope (the stadimeter range, which you correct 500 m at a time), the ESM (bearing only) or a radio
    report;
  - **MODE:** RBL, if you know the range: the missile flies to the predicted point and searches a box; BOL, if you
    only have the bearing: it searches in a fan from the switch-on point;
  - **SEARCH** (RBL): small, medium or large. A larger one catches a poorly estimated target, but also ships you did
    not want;
  - **SRCH and DSTR** (BOL): where the seeker switches on and where the missile self-destructs, in one-mile steps;
  - **PREPARATION:** right starts it, left shuts it down. Missiles loaded before the mission are already ready.

  The console also computes the probability of success and the warnings: out of range, too close, too deep or too
  fast, stale data, neutrals or friendlies in the area. Warnings about neutrals and friendlies do not stop the launch:
  the choice is yours.
- **The launch panel**, at bottom right, has the lights for each tube:
  - **PWR:** the missile is powered up;
  - **ALN:** it is aligned (the Harpoon in one minute, the Tomahawk in twenty);
  - **RDY:** the fire data are valid;
  - **DOOR:** the door is open;
  - **SLIDE:** the slide valve on its side is clear. Two tubes on the same side fire 20 s apart, two on opposite sides
    4 s apart.

  Shift+L lifts the FIRE cover, L fires.
- **The chart:** I and O zoom it in and out, C centers it on the target.

**The flight.** The missile leaves from where you really are, but follows the calculations made on the position you
think you have: if your navigation is two miles off, so is the missile. Its radar seeker does not recognize ships: it
takes the first echo it finds in the area, enemy or neutral. That is why a tight box and a good solution matter. The
antiship Tomahawk also has a receiver that looks for the target's radars. The land-attack Tomahawk has rules of its
own (below).

The details are in Volume 2, chapter D3 §2.9.

**The land-attack Tomahawk** (TLAM-C, Enhanced). In 1989 land-attack missions were planned ashore:
- **the onboard library:** the boat sails with a package of missions, each with its launch point, target and time of
  arrival;
- **the order:** it comes in by radio and says which mission to execute. Without an order the missiles are prepared
  but do not fire; without a mission selected the launch is refused;
- **the panel:** computes everything from the position you **think** you have. It says whether the mission is VALID
  (within 10 miles of the launch point), to REPLAN (up to 40), INVALID or OUT OF WINDOW, and the probability that the
  missile finds the first terrain map;
- **the outcome:** depends on the **true** position. If your navigation is a few miles off, the panel says VALID and
  the missile gets lost anyway, because over the sea it does not correct the boat's error. A fix before launch costs
  an exposure and buys the true probability.

**On the firing page** (F7, with the TLAM in the selected tube) the MISSION row selects the mission from the library:
- **the choice:** right and left cycle through the missions; “LIBRARY EMPTY” if the mission has none;
- **the selected mission:** the number and the time on target with its window (“TOT 10:40Z +-10 MIN”);
- **the rows below:**
  - the STATUS, color-coded: green VALID, yellow REPLAN with the minutes, red the others;
  - the distance from the launch point;
  - NAVIGATION, that is, the probability of acquiring the first map;
  - the LAUNCH time and the flight time;
  - the ORDER: “AWAITING ORDER,” “EXECUTE RECEIVED,” or in red “NOT AUTHENTICATED: DO NOT EXECUTE”;
  - the altitude and speed CHECKS.

**The outcome comes by radio,** as in 1989: the boat has no link with the missile. Half an hour after arrival
COMSUBLANT sends the BDA, with PRIORITY precedence: “TARGET … HIT” or “NO EFFECT OBSERVED.” The debriefing tells the
truth: hit, or lost before the target. Missions can require TLAMs arriving on target as an objective.

The details are in Volume 2, chapter D3 §2.10.

**The AI fires too**, with the flight model and its own fire plan, just like you: ships, Oscars, Charlie IIs, and
Western SSNs with the Harpoon. It fires only at targets it has classified, never at anyone it believes neutral; out of
range the missile does not launch. A submarine that wants to fire comes up and slows down first.

**Ships defend themselves.** On arrival a missile can still be stopped, and the rules are the same for yours and for
the AI's (Volume 2, chapter D3 §2.6):
- **Surprise pays, but only once.** A ship that suspects nothing uses only half of its defenses, three quarters in a
  crisis. What counts is how ready it was when you launched, not the alert the launch triggers. The first missile wakes
  it up: the second finds it at battle stations, even if the first was stopped.
- **A salvo pays.** A ship tracks only a few missiles at a time, from one to four depending on the class, and each one
  ties it up for 30 s. The extra ones it cannot stop with its missiles and its decoys. Four tubes with the slide valve
  fire in 24 s: they all fit inside.
- **The Phalanx stops what gets through.** Many American ships have it, from one to four mounts: at battle stations a
  Kidd is hit by 61% of Harpoons; without Phalanx it would be 94%. A single mount against Harpoons 4 s apart engages
  every other one.

The probability on the firing page does not count ships' defenses.

**Known limitation:** the defenses are rules applied at impact. Antiaircraft missiles, chaff and jamming are not seen
leaving, and there are no tracers: the class's probability sums them up. The AK-630 of Soviet ships is not in these
rules.

## 6.5 Acoustic decoys

A decoy imitates the boat to fool a torpedo's seeker.

- **ADC Mk 2** (688, from the two launchers, 6 aboard): it stays put at the boat's depth and makes noise and echoes for
  160 s, as in the original (*planned*: the ten minutes of the historical Mk 2, which today only the AI uses). It is
  very convincing to a passive seeker, which rejects it only one time in ten; an active seeker recognizes it more
  often, because a stationary decoy has no Doppler and a point-like echo. Wake-homing torpedoes do not see it.
- **Mobile decoys**, from the tube like a torpedo (they take up a rack space and a tube; they are reloaded, armed and
  launched the same way, and they count among the weapons in the water):
  - **MG-74** on the Alfa: historical, two in the rack in the original missions;
  - **MOSS Mk 70** on the 688: it belonged to the ballistic missile submarines, not to the 688s. In the game it is
    “what-if,” modern mode only, and only if you load it in the torpedo room.

  A decoy that moves fools better. Against an aircraft's Mk 46, the MOSS brings the hit probability down from about
  0.53 to 0.33.

**The AI uses decoys**: Soviet nuclear submarines launch the MG-74 when they have a torpedo on their tail.

## 6.6 Mines

Mines are loaded in the torpedo room (if the mission provides for them) and laid from the tube like a torpedo. They do
not count among the weapons in the water.

| Mine | How it works |
|---|---|
| **Mk 67 SLMM** (USA) | runs from the tube along the set course and distance (up to 13 km), settles on the bottom in 10 to 100 m, explodes when a ship or a submarine passes within 60 m |
| **Mk 60 CAPTOR** (USA) | moored 150 m above the bottom, in 200 to 900 m; a submerged submarine within 1000 m makes it release a Mk 46 torpedo. Ignores ships |
| **PMR-1, PMR-2** (USSR) | rising mines moored on bottoms between 200 and 1000 m; a submarine above them gets a rocket that explodes close by. They ignore ships |
| **MDT** (USSR) | short bottom mine, two per tube, in up to 50 m of water |

Common rules:
- a mine **arms 600 seconds after it is laid**;
- outside its depths it stays inert;
- it **does not tell friend from foe** and acts only once.

On the chart, laid mines show their status (ch. 5). The BQS-15 finds other people's mines (ch. 3). The debriefing
counts mines laid, inert and exploded; minelaying objectives require them.
