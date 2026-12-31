# 5. Chart, navigation and TMA

The Navigation station (F6) is the plotting table. This is where the boat knows where it is and where the contacts it
has a position for are, and where you work out a contact's course, speed and range from bearings alone: TMA, target
motion analysis.

## 5.1 The chart

![The 688's chart with the MATE](../figure/carta_688_mate.png)

*The 688's chart table, at 960×540: the NATO chart of the Faroe Islands (1988 edition), with depth contours, soundings,
unsurveyed areas hatched, the compass rose with the variation and the title block. Below it, the tools in their tray; on
the right the plotting screen, the keys, the fathometer and the knobs. The target's bearings are in red; the MATE is open,
and the trial at 2 miles, course 107 and 5 knots leaves an error of 0.88° over 79 bearings: the dots lie on the line.*

**The chart table** (688, Enhanced) is drawn at **960×540**. The sheet is taped to the table, with the controls around it:
- **the tray** below the sheet: the ruler, the pencils for the marks, the dividers for the rings, the stopwatch of the
  last event, the Ekelund slide rule, the eraser. A click takes the tool, which leaves the tray while it is in use;
- **the plotting screen**, with four pages: CONTACTS (bearing, range, sensor, and the target's data), ROUTE (the waypoints
  with bearing, miles and time of arrival), SHIP (position, error, navigation fix, bottom), WEATHER (here and in the
  report). When you open a tool its page appears: what the other views write over the chart is on the screen here, and
  the sheet stays clean. Tab, with no tool open, changes page;
- **the twelve keys** do what the keyboard does: the letter is engraved on the key, and they light up when the function is
  active;
- **the fathometer**, the BQN-17 with its thermal paper (a click opens the bottom picture), and **the two knobs**, the
  scale and the minutes of the projection.

At the top you read heading, knots, depth, latitude and longitude, time and time compression; the three lamps tell you
whether the autopilot is engaged, whether a fix is in progress, whether the fathometer is pinging, and a click operates
them. At night, as in the control room, the table is lit in red.

| Where | Click | Wheel |
|---|---|---|
| sheet | on a contact: it becomes the target; elsewhere, dragging, moves the sheet | zooms in or out, around the point under the pointer |
| sheet, with the ruler, the marks or W | moves the end, the pencil, places the waypoint | |
| a contact's row, or another row on the screen | designates the target, or gives the command the row states | |
| knobs | to the right more sea or more minutes, to the left less | turns the knob |
| CENTER | brings the sheet back onto the boat; amber when it has been moved | |

With the pointer on the sheet, the strip at the bottom gives latitude, longitude, bearing and range from the boat; over a
contact its name appears. The waypoints are joined in pencil, with the course and miles of each leg.

![The Alfa's chart](../figure/carta_alfa.png)

*The Alfa's Sozh plotter, at 960×540: on the right the sheet, the Soviet GUNiO MO SSSR chart of 1987, with the carriage that
holds the pen over the boat; on the left the PLOTTING screen, the keys, the NEL-5 echo sounder and the two knobs.*

**The Sozh plotter** (Alfa, Enhanced) is drawn at **960×540**. It does the same things as the 688's table, but it is a machine:
- **the carriage** runs between two rails, and its rods hold the pen where the boat **believes** it is: the estimated
  position, not the true one. If you drag the sheet until the boat is off it, the carriage waits at the edge, without the pen;
- **the drums** LATITUDE and LONGITUDE, below the sheet, give the position in degrees and minutes; the red drum is the tenths. Without a
  real chart they show dashes;
- **the instrument case**, beside the drums: ruler (4), marks (7), rings (6), event (E), Ekelund slide rule (Q) and eraser
  (Ctrl+X);
- **the PLOTTING screen** has the same four pages as the 688's: CONTACTS, ROUTE, SHIP, WEATHER;
- **the twelve keys**: all tracks (1), the target's track (2), projection (3), bearing lines (5), CPA (8), bearing times (9), MATE
  (T), waypoints (W), remove the last one (K), chart style (B), bottom (Ctrl+H), navigation fix (Ctrl+O);
- **the NEL-5 echo sounder** writes the real soundings on its paper; below it you read how much water is under the keel. The
  SCALE and MINUTES knobs and the red CENTER key are the 688's.

On the top strip, the AUTOPILOT, NAV FIX and BOTTOM lights are clicked as on the 688. The **DRIFT** lamp comes on when the
uncertainty of the position exceeds one mile: time to take a fix (§5.2). POWER is the mains light, always on. Clicks and
wheel are those of the table above.

**The period chart.** In the Enhanced each side navigates on its own chart: the 688 on the American one (DMAHTC), the
Alfa on the Soviet one (GUNiO). They are real charts in spirit: drawn from the real seabed, but as the surveys of the
time knew it. Each area has its own survey campaign (year, agency, sounding lines), some areas have never been
surveyed (hatched), the enemy's coastal strip is never surveyed, and very deep bottoms carry the error of the sound
speeds used back then. The nautical chart annotations are there: ED (existence doubtful), PA (position approximate),
“reported lesser depth.”

The two charts are not equally good: NATO knows the Faroes, Gibraltar and the Celtic Sea better, the Soviets the
Barents Sea, the Kurils and the eastern Baltic. **But the boat hits the real bottom**, not the charted one. A shoal
that the chart doesn't show is there all the same.

In mission selection, `[` `]` switches to the “true chart,” which shows the real seabed: more convenient, less
realistic.

**Styles** (B at the chart): VGA 1989 in memory of the original, nautical chart, plotting sheet. The chart has its
“furniture”: the border with the minutes, the compass rose with the magnetic variation, the scale in miles, the title
block with the edition, the soundings. The main depth contours are numbered, engraved on the NATO chart and stenciled
on the Soviet one. The chart also carries names: seas, straits and banks in slanted blue, islands, capes, cities and
naval bases in black. Zooming out leaves only the most important; zooming in shows more. The same chart, with its
border and names, appears in the briefing and the debriefing.

**What is on the chart:**
- your own boat at the center;
- the contacts: with a track, their letter; with a passive bearing only, an X. The colors tell how far along the
  classification is (§5.6). Only an active echo, a visual sighting and radar give a position;
- when a contact is lost, the **datum**: the last known position with the time, and a circle that grows with the
  contact's possible speed;
- waypoints, the projection, the trails;
- **mines**: those laid by the boat with their status (running, arming with the time, armed with the trigger circle,
  inert, exploded) and those found by the BQS-15;
- the **zones** and **intelligence contacts** received by radio (ch. 4), with ellipses that grow over time;
- the **weather**: a gray wind barb here and there (actual near the boat, the latest bulletin farther out), the boat's
  wind and sea in the legend at top right (on the 688, on the WEATHER page), thunderstorm cells and fog when the head is out, the ice, lightning heard
  on sonar.

The period chart's edition and the hatching of the unsurveyed areas are in the chart's title block.

## 5.2 Where am I?

In 1989 there is no GPS. With the **N, realistic navigation** option, in mission selection (off by default), the boat
knows where it is only as well as its instruments tell it. Without the option the position is always exact.

N cycles through three settings: PERFECT NAVIGATION, REALISTIC and REALISTIC, GPS 1990+. The third adds GPS to the
fixes, as on a boat a few years later: at periscope depth with the antenna up, one minute for a fix good to a few
meters. From the command line: `--navigazione realistica --gps`.

**Drift.** The inertial navigator (DMINS or WSN-3 on the 688, Sozh on the Alfa) errs only a little, but more and more:
a mile and a half a day for the DMINS, half a mile for the WSN-3, three miles for the Sozh. If the inertial fails (a
shock, water in the compartment, ch. 7) you navigate by dead reckoning with the log, and the current you don't know
about carries you a few miles off in a few hours.

**The chart shows where you think you are.** Boat, contacts, trails, bearing lines and mines are drawn where the
estimated position puts them; the seabed, waypoints, zones and the overlay marks stay where they are. Around the boat
is the dashed ellipse where the true position lies with 95% probability. On the white margin at bottom right (on the 688, on
the SHIP page) it reads
“POSITION +-x NM” along with the fix in progress. So the estimated boat may sit on a bank that the real boat hasn't
reached yet, or vice versa: the chart lies as much as the position does.

**Fixes** (Ctrl+O at the chart) bring the estimate back close to the truth. The menu shows those of your own navy,
with their accuracy, how long you stay exposed, and “EMITS” in yellow for those that make themselves heard; the
impossible ones are grayed out with the reason (“NEEDS THE MAST UP,” “OVERCAST,” “OUT OF COVERAGE”). Its digit orders
it, Esc closes.
- **Transit** (or Parus for the VMF): the satellite, at periscope depth with the antenna up and below 8 knots; a pass
  every 40-110 minutes, and the header tells you how long to wait;
- **Loran-C** (or Chayka): accurate, but only where there is coverage;
- **Omega**: with the floating wire even at 60 m, but inaccurate, and if the estimate is too far off it picks the
  wrong lane;
- **the stars** at the periscope, at night or twilight, with a clear sky; **radar** and **the periscope** on points
  of the coast;
- **the bottom**: the fathometer compares the depth contours with the chart. It emits. Where the bottom drops steeply
  the contours are close together and the fix is good; on a flat bottom it is worth little, and less along the
  contour than across it. It trusts the chart: if the period chart is wrong there, so is the fix.

Sea state and speed degrade every fix: in heavy seas and at high speed the fix is less accurate.

The navigator's messages say that the fix is done (470), that he is waiting for the satellite (471), that the fix is
impossible (472) or interrupted (473), and that the inertial is out of service (474). The debriefing and the replay
show the true position; in the “truth” reading the replay also shows the estimate, with the 95% ellipse and a line to
the true one. The details are in Volume 2, chapter C12.

## 5.3 Chart controls

| Key | Command |
|---|---|
| I, O | zoom in or out |
| W | new waypoint: move the cursor with the arrows (or the mouse) and confirm with Enter; time is stopped. Up to nine waypoints |
| K | deletes the last waypoint |
| `.` | autopilot on the waypoints |
| J, `[` `]` | projection of the boat and the target N minutes ahead; the minutes |
| 1, 2, 3 | everyone's trails, target trail, drawn projection |
| B | chart style |
| Ctrl+I | DIRECT: steers the selected wire-guided torpedo toward a point on the chart (ch. 6) |

The Enhanced adds the plotting tools, drawn on an overlay on top of the chart:

| Key | Tool |
|---|---|
| 4 | **ruler**: range and bearing between two points. Arrows and Tab move the ends, F snaps an end to the boat or the nearest contact, Enter fixes it on the overlay, K removes it |
| 5 | **bearing lines**: off, target's, sonar trackers' too |
| 6 | **rings** around the boat at 1, 2 and 5 miles; the second mode adds the Mk 48's wire range (7.5 miles) |
| 7 | **marks**: Tab the affiliation, `[` `]` the type (subsurface, surface, air, note, cross, zone), Enter places it and opens the label, K removes it, Shift+up and down the radius of a zone |
| 8 | **CPA and TCPA**: range and time of closest point of approach to the target, if there is a solution |
| 9 | **time-bearing panel**: the target's bearings over time |
| E | **event**: a time-stamped mark at the boat's position |
| Q | **Ekelund ranging** (§5.4) |
| T | **MATE** (§5.4) |
| Ctrl+X | clears the overlay: strokes, lines, events, datum |

## 5.4 The TMA

With passive sonar you only have the bearing. But a bearing that changes over time says a lot, if the boat moves the
right way: that is TMA. The principle is simple: a solution (the contact's range, course and speed) predicts a series
of bearings. If they match the measured ones, the solution may be the right one.

**The MATE** (T) is the tool for doing it by hand. You adjust the contact's course (left and right arrows), range (up
and down) and speed (Shift+up and down, 4 knots per second from 0 to 45, in telegraph knots), and the tool shows the
residuals between predicted and measured bearings: one bearing every 5 seconds on the designated target. When the
residuals are small and show no trend, the solution is good.

**Warning: on a single leg TMA is not enough.** With the boat on constant course and speed, many different solutions
produce the same bearings. You need a maneuver: a second leg on a different course. The wrong solutions then separate
from the true one.

**Ekelund ranging** (Q) uses exactly two legs: from the bearing rates before and after the turn, and from the boat's
speed across the line of sight, it works out the range. You need at least two bearing lines on the overlay (5). The
arrows adjust course and range, `[` `]` the speed; Enter carries the result into the MATE.

**From the sonar.** The vernier (ch. 3) measures the closest point of approach from the Doppler curve of a line: if
there is a solution, the MATE says whether it confirms it (AGREES or DISAGREES). When the vernier is locked on
a target line and the contact has already passed closest approach, the MATE also offers a solution of its own, above
the residuals strip: “ENTER: CPA PROPOSAL,” with range, course and speed and their errors. Enter loads it into
the MATE, and you refine it from there. At closest approach the contact is exactly abeam of its relative motion: a
single leg is enough, if the target hasn't maneuvered.

The MATE solution is what the debriefing shows as the “player's picture” next to the truth (ch. 10). A mission may
score the course estimates you make with the MATE open (S20 does): what counts is the course that explains the
bearings, once the legs have given the range.

## 5.5 The bottom

The bottom is the real one of the seven theaters (EMODnet and ETOPO, 200 m cells), and the boat really does hit it.

- **Touching bottom:** below 1 m/s, no damage; harder, damage grows with the square of the speed. A collision with the
  coast at 30 knots takes off more than half the hull. The crew warns you: “touched bottom, hull damage.” If the hull
  doesn't hold, the boat is lost.
- **Running aground:** in water that is too shallow the boat stops. You always get off a shoal toward deeper water.
- **Shallow water:** in the Baltic and the Barents Sea the bottom is close; the safe depth and the emergency dive take
  it into account (ch. 2).
- **Bottoming**: see ch. 2.

The AI knows the seabed: its units plan their routes around shoals, slow down to turn and keep submarines at least
7.6 m off the bottom.

**The bottom display** (Enhanced only). The boat knows about the bottom what its chart says and what it has measured:
the period chart can be wrong, and you only find out by measuring. Two instruments measure:
- **the fathometer** (BQN-17; on the Alfa NEL-5), a ping straight down that tells how much water there is under the
  keel. It is used on command or periodically, at full power (down to 6000 m under the keel, but it can be heard at
  15-20 km) or low power (down to 2000 m, heard at 5-8 km). Every ping can be intercepted. Now and then it gives a
  false bottom: by day the deep scattering layer at 300-500 m, above 20 knots the bubbles of the wake;
- **the BQS-15**, when it is on: it sees walls ahead at about 3 km and the bottom at a grazing angle at about 1.5 km,
  less at speed.

**Ctrl+H** opens the bottom display page from any station, at Navigation; Ctrl+H or Esc closes it.

![The bottom display](../figure/quadro_fondale.png)

*The bottom display page (Ctrl+H): at top left the returns and the picture out to 8 km, solid where the bottom is
measured and dashed where it comes from the chart; on the right the BQN-17 fathometer; below, the 10 km section ahead,
with the boat and the safe depth.*
- At top left, the returns-only perspective: the grid ahead of the boat, solid where measured, dashed where it comes
  only from the chart, with the BQS-15 returns of the last 5 minutes.
- At top right, the fathometer strip: the depth under the keel over the last 30 minutes, as on a thermal paper
  recorder, with the schedule and the power.
- At the bottom, the section ahead for 10 km: the chart dashed, the measured estimate with its uncertainty band, the
  returns, the keel depth in green and the 30 m margin in dashed yellow.
- The keys: **1** one ping; **2** the next interval (on command, every 1, 2, 5, 10, 15, 30 minutes); **3** full or low
  power; **4** measurements on the chart, yes or no. The panel line repeats the interval, the power, the last reading
  under the keel and whether the measurements are on the chart.

**Measurements on the chart** (4) stay on the Navigation chart even with the page closed. Measured cells take the
color of the measured depth: where they agree with the chart you don't see them, where the chart is wrong you do.
Unmeasured water is pencil-stippled, which is not the hatching of the period chart's unsurveyed areas. The sounding
tape is in magenta, obstacles are red crosses.

**Under the ice** the bottom page also shows the canopy, that is the ice above the boat, as measured by the upward
sounder and the BQS-15:
- at top left, the canopy ahead seen from above: the ice keels ahead, in red those that reach down to the sail, and the
  polynyas (the pools of open water where you can surface) in cyan, with how many minutes ago they were seen. The pack
  drifts: a polynya seen an hour ago is no longer there;
- at top right, the thermal paper recorder: the ice above, the bottom below, the boat's depth in between;
- at the bottom, the section: the ice in a magnified band at the top, the yellow line of the sail minus 10 m, the
  bottom in a band below.

On the chart, under the pack ice, the measured canopy is always visible along the track: thin ice white, thick ice
gray, keels black, open water cyan, a red cross on the keels that reach down to the sail.

The crew warns you only from what it has measured: less than a hundred meters under the keel (480), less than thirty
(481), the bottom is shoaling (482), obstruction ahead (483), too fast for what can be seen ahead (484), no bottom
echo (485). No measurements, no warnings: navigate blind on a wrong chart and you hit. The details are in Volume 2,
C12 §2.11.

## 5.6 Chart symbols

**The contact letters** are those of 1989, and so are their colors: they tell how far along the classification is, not
the side.

| Symbol | What it means |
|---|---|
| yellow X | a bearing only, no track; a second X is the towed array's mirror image (§3.6) |
| magenta letter | a track, not yet classified |
| blue letter | classified: submarine, or unknown category |
| green letter | classified: ship or aircraft |
| light blue, light green, light red letter | the class is known too: submarine, ship or aircraft, weapon |
| yellow letter | your own wire-guided torpedo |
| black background around the letter | the selected target |

**The rest of the chart:**
- **The boat:** a small green square. Its trail, and in the Enhanced the 95% ellipse of the estimated position with
  realistic navigation (§5.2), are in the same green.
- **Others' trails:** dots, the target in red, the others in black.
- **Waypoints:** the magenta digits. The projection is an asterisk.
- **Mines:** the circle with four spikes (§5.1).
- **Intelligence:** the light red ellipse with the cross in the center, the sensor and the age in minutes.

**The overlay marks** (Enhanced: the marks and fall-of-shot points placed on the chart) use NTDS and APP-6 symbols.
The side is given by color and shape, the domain by the frame:

| Side | Color | Shape |
|---|---|---|
| friend | light blue | circle |
| hostile | pink | diamond |
| unknown | yellow | octagon |
| neutral | green | square |

| Domain | Frame |
|---|---|
| surface | full |
| subsurface | the lower half, with the horizontal stroke |
| air | the upper half, with the horizontal stroke |

With the 1989 stations (§1.4) the same marks are in pencil: blue for friend, red for hostile, black for unknown (white
on the VGA), green for neutral. On the light chart (nautical style) the colors are the standard's dark variants,
which read well on white.

**The outline.** In the Classic, letters and X's have the original's cross-shaped outline: black, dark red for the
X's. In the Enhanced every symbol and every label on the chart has a one-pixel black halo all around, so it stands out
against a dark sea, a light sea and land.

**In the replay, in the sandbox's God's-eye view and in the editor** units have the same symbols, with the halo:
- **Units:** the shape of their side. The helicopter has rotor blades above the frame, land units a base below; when
  not even the category is known, the frame is full with a “?” inside. A contact heard but not classified is an
  unknown, yellow, with the frame of its category. Data older than ten minutes is faded.
- **The boat:** the small green square, with its trail and its ellipse; the selected unit has yellow corners around
  it.
- **Weapons in the water:** by type, in the side color of whoever launched them, with a dashed wire to whoever is
  guiding them.
  - torpedo: a small arrow along its course;
  - missile: the small arrow with a double tail;
  - decoy: a small diamond;
  - mine: the circle with four spikes;
  - buoy: the float with its antenna;
  - biological: a gray whale tail.
- **Emissions:** the expanding ring of a ping, the rotating fan of a radar, the lightning bolt of the radio.
- **The rest:**
  - the red X on a destroyed unit;
  - dashed bearing lines (longer for the towed array's mirror image);
  - the 95% ellipses;
  - the white cross of the TMA solution;
  - the legend with the real symbols.

The station's TMA solution cross (MATE, ch. 5.4) is the standard one too: white on the VGA, in pencil on the light
chart; in the Classic the old “+” stays.

**In the debriefing** the track chart uses the same symbols, with the halo even in the Classic, because it is a new
screen:
- units with the shape and color of their side, and their trails in the same color, faded;
- weapons in the water oriented along their track, dashed;
- buoys in the color of whoever laid them, faded when they have run down;
- the boat with its small square and trail in green.

The events panel on the right keeps its own colors.
