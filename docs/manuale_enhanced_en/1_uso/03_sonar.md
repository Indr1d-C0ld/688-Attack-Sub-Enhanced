# 3. Sonar and acoustics

Underwater, you see with your ears. The Sonar station (F8) is where you will spend most of your time: this is where you
find the enemy, work out who he is and gather the bearings for the firing solution. In the Enhanced, everything that
appears on the screens comes from the same physics: the source radiates, the sea attenuates, the noise masks, the array
collects. Volume 2 (chapters C1-C8) gives the formulas; here is what you need to use them.

## 3.1 Sound in the sea

You hear a contact when its noise, once it has made it this far, rises far enough above the background noise to stand
out. That is the **sonar equation**: source level, minus the loss along the path, minus the noise that is there, plus
the gain of the array. Every term depends on things the captain can read and exploit.

**The speed of sound changes with depth.** It depends on temperature, pressure and salinity, and it bends sound rays
toward slower water. The profiles for each theater come from real oceanographic measurements (the WOA23 atlas), month
by month. From them come:

- **the layer** (the thermocline): a depth below which the water cools quickly. Sound crossing it loses 5 to 20 dB. A
  boat below the layer hears poorly whoever is above it, and vice versa: it is the first hiding place;
- **the surface duct**: above the layer, sound stays trapped and travels far, but only for whoever is inside the duct
  and only above a certain frequency;
- **shadow zones**: beyond a certain range the direct rays curve downward and leave a gap, where up to 25 dB is lost;
- **convergence zones**: in deep water, sound that has gone down comes back up to the surface in regular rings, about
  50 km apart in the Norwegian Sea in winter, 40 km in the Mediterranean in summer. A distant contact can appear,
  vanish as you close, and reappear at the next zone. In the Barents, in the Baltic and in the Mediterranean in winter
  there are none;
- **the bottom**: in shallow water (under 200 m) sound bounces between bottom and surface, and rock reflects better
  than mud.

**The afternoon effect.** On calm, clear days the sun warms the top few meters from 10:00 to 18:00: a small layer forms
that takes up to 9 dB away from anyone listening near the surface. With wind over 11 knots or an overcast sky, it does
not form.

**Background noise** comes from the sea (wind and waves), from rain, from the theater's shipping, from animals (shrimp,
whales, fish) and from ice.

**Civilian traffic.** In the Enhanced the theaters also carry real civilian ships: merchants and tankers on the
shipping lanes, ferries on their schedules, fishing boats on the banks, icebreakers in winter. Each one is a neutral
contact with its own signature, different from that of every other ship of the same type, and both the player and the
AI hear them. The quiet one has to be found among them. Traffic is on by default; you turn it off from the command line
(`--traffico no`) and in the sandbox settings, and it is never present in the test scenes. The details are in Volume 2,
chapter E10. Heavy seas make everyone deafer, the enemy included. Then there is own-ship noise: the faster you go, the
more the flow over the array masks everything else.

> **Rule of thumb.** To listen well: go slow, stay below the layer if the enemy is above it (or above it if he is
> below), and don't point your ears aft.

## 3.2 Acoustic signatures

Each class has its own signature, built from the sources by type of machinery:

- **broadband**: the unit's background hiss, which rises with speed;
- **tonals**: fixed-frequency lines from the machinery. The electrical plant runs at 60 Hz on American and British
  units, 50 Hz on Soviet ones, 400 Hz on the Alfa; then reactor pumps, turbines, reduction gears, diesels;
- **propeller**: the shaft rate and the blade rate (revolutions × number of blades). The Trafalgar, with its pump jet,
  has no blade line;
- **cavitation**: above the inception speed, which rises with depth, the broadband jumps by 10 dB and masks the tonals;
- **transients**: short bangs, such as a torpedo launch, a hatch, a tube being reloaded, a change of revolutions.

Every unit also has a small individual variation: no two Victor IIIs sound exactly alike.

## 3.3 The station

![The 688 sonar](../figure/sonar_688.png)

*Modern mode, on the 688's console at 960×540. On the left, the bearing waterfall, one pixel per degree, with the baffles
hatched and the steered beam between two rows of yellow dots; on the right, the spectrum, the LOFAR of the steered beam
and the DEMON. Below: the keys, the orange contact display, the cursor trackball, the three knobs and the sonarman's
notepad with the bearings.*

![The 688 sonar in 1989 mode](../figure/sonar_688_1989.png)

*1989 mode: the same console, with the two tubes in green phosphor and without the aids (automatic trackers, automatic
lines, color by bearing).*

On the 688 the station is drawn at **960×540**: two main screens and, below them, the console with the controls. The
parts are the same in both modes; only the look changes:
- **modern:** screens in viridis colors, like an SDR radio, with the aids;
- **1989:** two green-phosphor CRTs, with adjustable persistence and no aids.

The Status station (§7.2), Radio (§4.7), Ship Control (§2.4), Periscope (§4.1) and Chart (§5.1) are at 960×540 as well, and so
are the same six stations of the Alfa, which have consoles of their own (its sonar is in §3.11). The Conn, the Weapons station,
the intercept page and the whole classic mode stay at 640×480: the window adapts by itself when you go from one to the other.

**The console also works with the mouse.** The keys do what the keyboard does and light up when the function is active;
the label tells you the state (for example BEAM S1, INTEGR. 4).

| Where | Click | Wheel |
|---|---|---|
| bearing waterfall | points the beam there | moves the beam by 5° |
| LOFAR | moves the cursor there | zooms in or out in frequency |
| DEMON | moves the shaft line there | |
| a contact's row, or its label on the waterfall | the beam follows that tracker | |
| sensor lamps, at the top | selects sphere or towed array | |
| values below the waterfall (FLR, CEIL...) | selects the field to change | |
| knobs | left or right: gain, beam, headphone mode | turns the knob |
| trackball | a single tap changes the cursor mode; dragged, it moves the cursor | |
| clock | Zulu time or mission time | |
| LINES mode: the list or the marks on the LOFAR | selects the line | |

At the top you read heading, knots, depth, time and time compression. The ACTIVE lamp lights up for the ping; the red
WLR-9 lamp flashes when the intercept receiver hears a torpedo (faster if it has acquired you).

The parts of the station:
- **The bearing waterfall** (BTR, on the left): one line every 2 seconds, the most recent at the top. Horizontally, true
  bearing from 0° to 360°; vertically, time. A contact is a vertical trace; if it drifts sideways, its bearing is
  changing. The baffles are hatched: there, your own boat's noise drowns out everything. The steered beam
  lies between two rows of dots; above the scale are the trackers, like bookmarks with their numbers, and the one the
  LOFAR is following is brighter. The waterfall and the contact do not always go together: a merchant can leave a streak with no lines on
  the LOFAR, and a solid contact can sit barely above the background (Volume 2, C5 §2.2).
- **The LOFAR** (on the right): the spectrum of a single beam, the steered one, from 10 Hz up. On top is the spectrum of
  the latest line, with small circles on the lines found by the automatic lines (modern). Below the spectrum is the strip
  of expected lines: in modern mode, those of the library entry being overlaid, colored by type; in 1989 mode, fixed
  ticks at 50, 60 and 400 Hz. Then the waterfall over time: tonals are thin vertical lines. Below the frequency scale,
  the zoom bar shows which part of the band you are looking at.
- **The display values**, below the waterfall: the steered beam, floor and ceiling of the color scale, palette, time
  scale, BRG in modern mode or PERS in 1989 mode, MASK. The field selected with Tab is in inverted colors. The cursor
  readout is above the LOFAR spectrum.
- **The contacts**, on the orange display: for each tracker, bearing, level, degrees per minute, classification stage and
  class; at the bottom, the analyzer's latest result. The notepad beside it keeps the latest bearings, with L or R for
  the way they are drifting.

**Color by bearing** (BRG, modern mode only, on by default) is an aid: on the LOFAR waterfall, at ×1 scale, a line that
comes in stronger from a neighboring beam (10° or 20° away) is tinted blue if the neighboring beam is to the left,
purple if it is to the right. That way you see at once whether a tonal comes from the steered contact or from one next
to it. You turn it off from the Tab cycle (BRG field, `[` `]`). Having it on counts toward the game's realism rating,
like the other aids.

**Station commands** (Enhanced only):

| Key | Command |
|---|---|
| 1 | band-pass or high-pass filter |
| 2 | active ping (§3.8) |
| 3 | deploy or retrieve the towed array (§3.6) |
| 4 | ANALYZE the steered beam and open the analyzer page (§3.5); pressed again, closes it |
| 5 | next sensor (sphere, towed array) |
| 6 | LOFAR beam: the target, then the trackers one after another |
| Z, X | beam steered by hand, 5° left or right |
| 7 | integration: each line is the average of the last 1, 2, 4 or 8 |
| 8 | AUTO: floor and ceiling set automatically (modern mode) |
| 9 | cursor mode, in rotation: off, readout, difference, harmonic family, DEMON, LINES (modern only), HISTORY (§3.4) |
| Tab, `[` `]` | field and value: floor, ceiling, palette, time scale (×1, ×4, ×16), library Doppler, BRG (color by bearing, modern only), MASK (own-ship lines, §3.4); in 1989 mode also PERS, phosphor persistence |
| arrows | cursor: up and down in time, left and right in frequency (Shift for faster) |
| I, O | zoom the LOFAR in or out in frequency |
| T, K | new tracker on the steered beam; remove the followed tracker |
| F | lock the vernier onto the line under the cursor, or unlock it (§3.4) |
| Q | headphone mode (§3.7) |
| E | record the beam's audio to a WAV file |
| B | reference library (§3.9) |
| W, J | annotation on the waterfall at the cursor; remove the last one |
| S, Y, C | save the spectrum to a slot; next slot; comparison (§3.9) |

**Integration** smooths the grain of the noise (averaging 4 lines halves it) but slows the response.
**The time scale** at ×4 or ×16 shows more history in the same height: lines are reduced by taking the maximum, so short
transients stay visible.

## 3.4 LOFAR, DEMON and measurements

**The LOFAR** is for finding and reading tonals. A line that stays put over time is a piece of machinery; its exact
frequency tells you whose it is. The message “new LOFAR line” comes in when one of the contact's tonals crosses the
threshold.

**The vernier** (F) locks onto a line and measures it precisely, within the uncertainty the integration time allows. If
the contact passes abeam, the line traces an S-curve from the Doppler effect: from the curve the vernier derives the
time and range of the closest point of approach (CPA) and the relative speed. If there is a TMA solution on the target,
it compares the two.

**The DEMON** listens to the envelope of the cavitation noise: from it, it derives the shaft rate and the blade rate,
hence the number of blades and, with the class's revolutions per knot, the speed. Without cavitation it reads nothing.

![The DEMON waterfall](../figure/sonar_demon.png)

*The DEMON on a Perry at 15 knots and 3 km (cursor in DEMON mode): below the LOFAR, the 0-40 Hz waterfall with the
shaft and blade arrows, and above it the readout “SHAFT 1.5 HZ 87 RPM 5 BLADES BLADE 7.4 HZ”.*

**The DEMON waterfall** always sits in the lower third of the LOFAR column:
- **how it is laid out:** the waterfall over time, from 0 to 40 Hz on the 688, with the readout at the top (“SHAFT 2.4 HZ
  144 RPM 7 BLADES BLADE 16.8 HZ”) or “NO READABLE CAVITATION”;
- **what it is for:** when the target changes revolutions the lines move up or down, and you see the maneuver;
- **the commands**, with the cursor in DEMON mode (9): left and right move the shaft in fine steps (with Shift in coarse
  steps), up and down change the blade count. The shaft harmonics are yellow, the blade line and its harmonics cyan;
- **in modern mode** F locks the cursors onto the series found and, pressed again, moves to the next series if there
  is more than one in the beam. In 1989 mode you set them by hand.

The blade count you read goes to the analyzer (ANALYZE).

![The automatic lines](../figure/sonar_righe.png)

*The automatic lines (cursor in LINES mode, modern mode): the numbered marks on the LOFAR and, below the bearing
waterfall, the list with frequency, drift, level and age of each line found.*

**The automatic lines** (modern mode only) are an aid, as on the real A-RCI:
- **the marks:** the detector searches the LOFAR for stable lines on its own and marks them in green along the top edge
  of the waterfall;
- **the list:** with the cursor in LINES mode it appears below the bearing waterfall (on the Alfa, over the LOFAR). Up
  and down select, and on the 688 a click does too; F locks the vernier onto the selected line;
- **the errors:** the detector makes mistakes like an operator. A few false lines are born from the grain, a line that
  fades is lost and comes back under another number, two close lines merge into one, and an unmasked own-ship line is
  marked like the others. When the beam jumps, it starts over.

![The long history](../figure/sonar_storia.png)

*The long history (cursor in HISTORY mode): at the head of both waterfalls, “LIVE 1 LINE = 1 S”; up and down and `[`
`]` scroll and change the time scale.*

**The long history.** With the cursor in HISTORY mode, the LOFAR and the bearing waterfall show the history in their
panes and scroll together. The station keeps one second per line for 10 minutes, one line every 10 seconds for 2 hours
and one a minute for 12 hours.
- **up and down:** the time cursor, ten lines at a time with Shift;
- **`[` and `]`:** the resolution, that is 1, 10 or 60 seconds per line;
- **F:** “when did it show up?”. It searches back for when the line under the cursor, or the selected automatic line,
  first appeared.

Leaving the mode takes you back to live. The LOFAR history starts over when the beam jumps. The bearing waterfall's
history is kept on 72 beams fixed relative to north, so it stays valid even when the boat turns.

**Own-ship lines.** Your boat has its own lines too, and the sphere hears them:
- **what they are:** the electrical plant, the primary coolant pumps, the turbine, the reduction gear. They change with
  you: the pumps when they shift from slow to fast (at 15 knots on the 688) or when you force their speed, the turbine
  and reduction-gear lines that climb with revolutions, the diesels of SSKs snorkeling;
- **where you hear them:** on the sphere in every beam, a little stronger toward the stern; on the towed array only in
  the beams toward the bow, where the cable carries the boat's noise;
- **on the LOFAR:** between the A-scan and the waterfall each own-ship line has a tick, cyan if it is unmasked, blue if
  it is masked.

**MASK** (in the Tab cycle, in both modes) is the own-ship line mask: on by default, because the crew has a catalog of
its own noise. With it on, ANALYZE ignores own-ship lines. With it off, the analyzer takes them for the contact's lines,
and may mistake your own boat for a contact, as happens to real sonar operators.

With MASK selected in the Tab cycle, the text panel shows, in place of DEMON and analyzer, the own-ship lines in the
beam, with frequency and machine. When a new one comes in (pumps changing speed, a generator starting up), “NEW OWN-SHIP
LINE AT x HZ” appears for 30 seconds.

Every boat has the same lines: on a nuclear submarine's LOFAR you also see the lines of its turbine and reduction gear
climb with revolutions.

## 3.5 Trackers, classification and the sonar operator

**Trackers** (S1, S2…) follow a contact's peak on the waterfall, with its bearing and its bearing rate in degrees per
minute. You place them by hand with T on the steered beam; in modern mode they lock onto strong contacts by themselves.
A tracker with no signal for 30 seconds is lost.

**ANALYZE** (4) compares the beam's lines with the class database and writes a name only if the lines support it: at
least 3 lines explained, at least 2 different lines of the entry, at least 60% of the lines read. The readout is
“TRAWLER 5/5 LINES OR ICEBREAKER 4/5”: the first two entries, with how many lines each explains out of how many
read. Otherwise it is “NO NAME: 2 LINES ARE NOT ENOUGH”. There is no percentage and no K factor. The match works on
frequency ratios, so Doppler does not fool it.

The analyzer reads the lines without the interference fringes, which create false lines; the LOFAR on screen shows
them.

**A name is not a certainty:** the beam is wide and the lines may belong to another source nearby. In testing, the name
belonged to a source in the beam 3 times out of 4. On a civilian ship the target was among the names 58 times out of
100; on a submarine almost never, because the beam picks up the stronger lines of nearby ships. Check it against what
you know about the contact (Volume 2, C5 §7).

On a tracker's beam the analysis gives the classification step, from the same two entries:

- **PROBSUB**, probable submarine: both entries are submarines, and the DEMON confirms (a submarine by ear, or the
  blades of the named class);
- **POSSUB**, possible submarine: one of the two is a submarine, or both are without DEMON confirmation;
- **no step and no report:** neither of the two is. Without a name the tracker stays as it was.

The station never says NONSUB: the lines of a ship in the beam do not rule out a boat. Nor does it ever say CERTSUB:
acoustics cannot say “certain submarine”; that takes eyes.

When an analysis reaches PROBSUB, the contact nearest that bearing, within 5°, is classified. The classification goes on
the record: in the debriefing it counts whether it was right.

**The station is often silent, even when a submarine is there.** In testing, out of 1,139 readings the step came up 10
times, always POSSUB, and 3 times it was a submarine. Silence from the analyzer does not mean the sea is empty.

![The analyzer page](../figure/sonar_analizzatore.png)

*The analyzer page: on the left the result and the eight spectrum slots, on the right the beam's LOFAR and the DEMON. The beam is on the Perry from the DEMON figure, at 15 knots and 3 km: 4 low lines show, below 20 Hz, and
the analyzer gives no name (“NO NAME: 4 LINES ARE NOT ENOUGH”).*

![The analyzer with a name](../figure/sonar_analizzatore_nome.png)

*A name, on the Alfa's station (SCENE2B, no traffic, at 299 s): the beam is on the designated merchant, at 9 km, and the
readout is “MERCHANT SHIP 3/4 LINES”. Here the name really is the target's; often, though, it belongs to another source in
the same beam (Volume 2, C5 §7).*

**The analyzer page** opens with ANALYZE (4) and closes when you press 4 again. On the 688 it takes the place of the bearing
waterfall, with the LOFAR still beside it; on the Alfa the LOFAR goes to full width and the result is on the right. It
shows:
- the result: the readout with the entries the lines support, the entries tried with how many lines match, and the
  clearest family of lines (hint, frequency, blades);
- the eight spectrum slots in miniature (S saves, Y changes slot, C the comparison, §3.9); the Alfa has no recorder.

All the station commands stay active on the page too.

Even with the TB-16 deployed a name is rare: in the November 7 tests, before the ray-traced LOFAR, 75 readings out of
1,149 had lines, and the target was among the names in 17. With the TB-16 it has not been measured again.

**The crew sonar operator** (option S in mission selection: none, recruit, average, expert) keeps his own “Sierra”
tracks and reports to the captain: “Sierra 1 classified possible submarine,” “regained Sierra 2, bearing 299.” An
expert operator reports sooner and makes fewer mistakes; a recruit takes biologics for submarines, loses tracks and
swaps them where they cross.

What his words mean, measured over 85 games (Volume 2, C5 §7):
- **“not a submarine”** (NONSUB): the lines, the ear or the sound say ship or biologic. It was a submarine 5 times out
  of 100;
- **“possible submarine”** with no class: he doesn't know. It is the average for the sea, 6 out of 100. With a
  submarine class, from lines alone: 30 out of 100;
- **“probable submarine”** (PROBSUB): submarine lines confirmed by the DEMON, or a metallic hull transient. He was right
  3 times out of 4;
- **“certain submarine”** he never says: for that you need eyes.

The class he names is right about one time in two, better at close range. The Victor III, with its 50 Hz electrical
plant like Soviet merchants, he does not recognize from its lines. Every 5 minutes he reviews his tracks and corrects
those that picked up another source at a crossing.

## 3.6 The towed array

The 688 tows the TB-16, a line of hydrophones 73 m long: it hears low frequencies much better than the bow sphere. In
shipboard messages it is called, for short, “the array.”

- **Deploy** (3): 60 seconds. The crew refuses with an ordered speed of three-quarters of “full ahead” or more.
- **Retrieve** (3 again): 40 seconds.
- **Speed:** above 17 knots it is deaf. In the Classic, with the array out, an engine order of 3/4 or more asks for
  confirmation: Enter cuts the array and it is lost, Esc cancels the order. In the Enhanced there is no question.
- **Turns:** above 0.3° per second of turn it is blind, and after the turn it hears again in about two minutes, as it
  straightens out.
- **Endfire:** within 25° of the boat it hears nothing, and the beams toward bow and stern are wide.
- **Ambiguity:** a line array cannot tell right from left. Every contact has its mirror bearing, and the waterfall shows
  a double trace. To find out which is real, you turn: the real one moves in a way consistent with the maneuver.
- **Hazards:** a ship passing astern can snag it in a collision (ch. 8).

**In the Enhanced the array has a depth and can be damaged:**
- **the cable** is 790 m long and pays out in about a quarter of an hour;
- **its depth** depends on speed: the slower you go, the deeper it sinks. At 5 knots it rides about 165 m below the
  boat, at 10 knots 85 m. So, going slow, the array can listen below the thermal layer while the sphere is above it.
  When you change speed, its depth changes over a few minutes;
- **the bottom:** in shallow water and at low speed the array touches bottom (“Array touching bottom”). It drags, makes
  noise and gets damaged;
- **damage:** the bottom, speed over 20 knots, a trawl net nearby, an explosion within 500 m. Once damaged, it hears
  worse and loses the high frequencies; a second hit loses it, and a lost array can never be deployed again;
- **nets:** keep clear of fishing boats trawling slowly; their net is hundreds of meters behind them, on the bottom.

With the array deployed, the key 3 box shows its depth in parentheses, for example “RETRIEVE (230 M)”, or “ON BOTTOM” or
“DAMAGED”; if the model loses it, the label becomes “LOST”. At Ship Control (F4) the ARRAY warning
lights up when it touches the bottom, is damaged or is lost (§2.4).

The details are in Volume 2, chapter C6 §2.9.

The Project 705 had no towed array: the Alfa listens only with its hull sonar. The third-generation Soviets (Victor III,
Akula, Oscar, Typhoon) have their own array, with the same rules.

**Planned:** an array that follows the wake and stays curved after turns (specification in `docs/07_towed_array.md`).

## 3.7 The headphones

At the Sonar station the headphones let you hear the steered beam, in real time: the noise colored by the real
spectrum, the lines with their Doppler, the beat of the propeller. The sounds are generated from the signatures, so
what you hear and what you see on the LOFAR come from the same physics. The station's filter applies to the headphones
too.

Q changes the listening mode:
- **normal**;
- **octave**: lines below 50 Hz are shifted up by octaves until they become audible; the rest is unchanged;
- **×4** and **×16**: sped up, to hear slow rhythms, such as the blades of a propeller or the song cycles of whales.

E records 8 seconds of the steered beam to a WAV file, as it sounds at that moment, in the `ascolti` folder next to
the service records.

Away from the Sonar station you hear the boat: the machinery, the ventilation, the bangs aboard. You also hear whatever
is close enough to come through the hull: the screws of ships above us, enemy pings as a ticking, splashes in the water,
explosions. Aircraft cannot be heard aboard.

The audio rendering is chosen with `--audio`: full, period Sound Blaster (8 bit), the 1989 original (4 bit, as on the
PC speaker) or off. The headphones and the shipboard sounds belong to the Enhanced.

The Classic sounds as it did in 1989: the six 4-bit samples of the original (the explosions, the ping, the launch, the
ANALYZE signatures) and the speaker beeps, at the same events. In 1989 every sound froze the game; here the game keeps
running and the sounds play one after another. Ctrl+N removes the samples and keeps the beeps, Ctrl+Q turns everything
off; pressed again, they turn it back on. Music and shipboard alarms are covered in §1.6.

## 3.8 Active sonar and the BQS-15

**The active ping** (2) sends a ping around the whole horizon, except the baffles astern: whatever is around sends back
an echo with range and bearing, the position that passive sonar does not give. But everyone listening hears it, much
farther away than the echo can reach: the ping gives us away. Use it only when surprise no longer matters, for example
for the last range before the launch.

Boats with anechoic coating (Victor III, Alfa, Akula) return an echo 10 dB weaker.

**The BQS-15** (Ctrl+M, 688 only in the Enhanced) is the high-frequency mine-hunting sonar. When on, it sweeps the
sector ahead every 8 seconds and finds moored mines out to about 1,100 m and bottom mines out to 450 m, less at speed.
Mines it detects go on the chart. It is an active sonar too: anyone listening hears it, out to ten kilometers or so in
its beam. On a Sturgeon the same key turns on the **BQS-8**, the ice sonar: it looks up at the pack-ice keels out to
about 1,250 m (“Ice sonar: keel ahead!”), but it does not see mines.

**The intercept receiver** (Ctrl+W, Enhanced only): the 688's WLR-9 listens for other units' pings and measures them:
- **the measurements:** frequency, duration, repetition rate and level;
- **the tracks:** it links the pings of the same emitter into a track;
- **the emitter:** it says what it is: hull sonar, buoy, dipping sonar, high-frequency search, torpedo seeker.

Its most important job is the **torpedo warning**:
- **TORPEDO IN THE WATER** (message “Sonar: torpedo in the water!”): it has heard the short, rapid, high-frequency pings
  of a torpedo seeker;
- **TORPEDO ACQUIRING** (“Sonar: TORPEDO ACQUIRING!”): that same seeker has found you. The pings grow faster and
  louder, the bearing holds steady and the Doppler says it is closing. It is time for decoys and maneuvering
  (chapter 6).

With the warning on, a placard flashes at the top of every station, yellow for a torpedo in the water, red for
acquisition. You hear it too: three beeps for a torpedo in the water, two alternating tones for acquisition.

Ctrl+W opens the page, from any station:
- **top:** the warning lamps;
- **left:** the bearing rose;
- **right:** the frequency waterfall from 1 to 100 kHz;
- **bottom:** the track list.

The up and down arrows select the track, left and right the waterfall window (2, 5, 10 or 30 minutes); you can also
click. Esc or Ctrl+W closes it.

The Soviets have their own intercept receivers: the Skat on the Victor IIIs, Akulas, Oscars and Typhoons also measures
whether the ping is modulated; the Alfa's old Rubin does not, and gives more false alarms. They too hear your torpedoes
coming, and they run. The details are in Volume 2, chapter C7 §2.10.

## 3.9 The reference library and the slots

**The library** (B) holds the reference signatures, in tabs: naval, biological, geophysical, weather, man-made. Tab
changes tab, the arrows change entry, Enter overlays that entry's lines on the LOFAR (Enter again removes them). On
the 688 the list is on the left and the entry on the right: a click selects the entry, a second click overlays it, the
wheel scrolls. The Doppler factor of the overlay is set with Tab and `[` `]`. It is for comparing by eye: do the contact's lines fall on
the entry's?

**The slots** are eight spectrum memories. S saves the current spectrum to the first empty slot starting from the
selected one, Y moves to the next slot, C changes the comparison between the current spectrum and the slot: side by
side, overlaid or as a difference.

**Annotations** (W) put a note on the waterfall at the cursor, to mark an event; J removes the last one.

**Planned:** the sonar operator's notebook, with annotations, slots and recordings saved to file and picked up in a
later game, to recognize a boat you have already met.

## 3.10 1989 mode and modern mode

The “1989 or modern stations” option in mission selection (Tab) changes the look and the aids of the station.

| | 1989 | Modern |
|---|---|---|
| Look | green or gray phosphor, like a BQQ-5 | color palette (viridis, turbo, hot) |
| Screen | green phosphor: glow, grain, every other line darker, the A-scan trace fading slowly | clean screen |
| Color scale | by hand | AUTO as well |
| Trackers | by hand only | also automatic on strong contacts |
| Automatic lines | no | yes, marked on the waterfall |
| DEMON waterfall | cursors by hand | also locked onto the series found |
| Alfa slots | no, because there was no recorder aboard | yes |

**Waterfall colors.** At the full station, and in the sonar room, the waterfalls have 128 color levels from floor to
ceiling (64 on the 688 at 960×540, where the console needs the other colors), with a fine pattern (ordered dithering) between one level and the next: gradients stay smooth, without stepped
bands. The pattern is still; it does not flicker.

**PERS** (1989 mode only, with green phosphor): how long the A-scan trace stays lit, as on the phosphor of a CRT. Short,
normal or long (0.80, 0.90 or 0.95 per frame); normal by default. The choice carries over from one game to the next, in
the preferences (§2.9).

## 3.11 The Alfa's sonar

![The Alfa's sonar](../figure/sonar_alfa.png)

*Okean in modern mode. On the left Enisej's round tube, the relative-bearing waterfall with the bow up; on the right the big
tube with the beam analysis: spectrum, LOFAR and DEMON. Below, the twelve keys, the contact table, the cursor handwheel and
the three knobs.*

**The MGK Okean console** is drawn at **960×540** and also works with the mouse. The keyboard commands are the 688's; the
instruments are different.

**Enisej, the round tube.** In place of the straight waterfall there is a polar one:
- **the angle** is the relative bearing, bow up: L to the left, R to the right, a tick every 5° around the rim and a
  number every 30°;
- **the radius** is time: the latest line on the rim, older ones toward the center, with dotted circles marking the
  minutes. A stationary contact is a radius; one that moves traces a spiral;
- **the stern blind zone**, beyond 120° on each side, has no waterfall. That sector holds the readings: the beam, its
  relative bearing, the integration, the seconds per line, the floor and the ceiling in decibels;
- **the steered beam** has brackets on the rim and dotted sides; the trackers have a tick and a tag, a bright one for the
  tracker being followed. The boat is at the center.

Old lines rotate with the current heading: in a turn the traces bend.

**The instruments between the two tubes:**
- **BEARING:** the black needle is the beam, the red one your own heading;
- **LEVEL:** how strong the contact inside the beam is;
- **three lamps:** TRACK, the beam is locked to a tracker; UNKNOWN, there is a contact with no class yet, or only possibly a
  submarine; SUB, a contact is a probable or certain submarine;
- **DISPLAY:** floor, ceiling, colors, time scale and the other values you adjust with Tab. In 1989 mode the phosphor
  persistence is there too.

**On the top strip** the indicator lights tell you what is listening (ENISEJ, INTERCEPT) and whether you are pinging (ACTIVE);
the gas-discharge digits give heading, knots, depth in meters, Zulu time and time compression. The red TORPEDO lamp flashes
with a torpedo in the water, faster if it is homing. LUCH is the mine-hunting sonar: in the game it stays dark.

| Where | Click | Wheel |
|---|---|---|
| round tube | steers the beam to that bearing; on a tag, follows that tracker | |
| big tube | like the 688's spectrum and LOFAR (§3.3) | as on the 688 |
| contact table | selects the contact | |
| CURSOR handwheel | dragged, moves the cursor; a single click changes its mode, like 9 | moves the cursor |
| GAIN, BEAM, PHONES knobs | to the right forward, to the left back | turns the knob |
| DISPLAY | selects the value, which you then change as on the 688 | |

With B the library opens in the round tube; with 4 the analyzer takes the big tube. Key 3 is marked NONE: the Alfa has no
towed array.

![The Alfa's sonar in 1989 mode](../figure/sonar_alfa_1989.png)

*1989 mode: the same instruments, with phosphor tubes and without the aids.*

The Alfa's sonar is second-generation: it hears less than the 688's, and the Alfa at high speed is deaf and noisy. You
use it the way it was really used: fast sprints and stops to listen.
