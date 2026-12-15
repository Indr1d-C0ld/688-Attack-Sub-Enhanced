# 12. The sandbox, the AI on a slide

The sandbox is a game with no player: you pick a mission and watch it play out by itself, like a slide under the
microscope. The AI commands your boat too. It is there to show how doctrine, rules of engagement, alert, weather and
sensors work, and to measure them with the technical statistics and the replay.

## 12.1 The rules of the slide

- **Enhanced only.** The sandbox always runs under Enhanced rules; the Classic does not change.
- **No privileges.** The boat is commanded by an AI captain with the same sensors, the same rules and the same
  perception as every other unit (§12.4). No unit sees the truth.
- **The spectator sees everything, the AI does not.** The spectator's views read the truth; the engine does not.
- **Deterministic.** The same mission, the same settings and the same seed give the same game. The sandbox code
  (§12.7) replays it or passes it to a friend.
- **Off the career.** It does not count toward your service record, the Honor Roll, achievements or cumulative
  statistics.

## 12.2 How to start it

- **From the menu:** in mission selection, on any tab (originals, quick, library, editor, imported), **V** on the
  selected mission opens the settings (§12.3). Enter starts the game.
- **From a ready-made slide:** on the Editor tab of mission selection, after “New mission” and “From an original”,
  the green “GOD'S-EYE SLIDE” rows are the AI test scenes (§12.8). V, G, Enter or a click open the settings already filled in
  with the recommended values.
- **From a code:** **P** in mission selection lets you type in a sandbox code, and reopens the settings already filled
  in (§12.7).
- **From the command line:** `--sandbox --missione X`, even with no window (`--secondi` as a ceiling, `--salva-traccia`
  to keep the track), with the default settings: the game stops anyway at their duration, 120 minutes, or at the
  outcome. To adjust it, you pass its code: `--codice` with the sandbox code carries mission, seed and all the
  settings, and `--seme` overrides the seed in the code (the same game on another seed). The test missions can also be
  found again from their code. `--serie CARTELLA/serie.toml` reopens a series (§12.8).

## 12.3 The settings

A 29-row screen in three panels: at the top the three sides in columns, below them the game and, on the right, the
parts of the AI as a board of toggle switches with green indicator lights. Up and Down pick the row, Left and Right
change the value; the selected row is yellow, a value changed from the base settings is cyan. At the bottom is the
common footer: Esc back, S a series of 10 seeds, Enter starts the slide. The keys are in Appendix A.

**For each side** (NATO, Warsaw Pact, neutrals), five rows:

| Row | Values | What it does |
|---|---|---|
| Situation | mission, peace, crisis, war | the starting situation between this side and the others |
| ROE | mission, weapons hold, weapons free | the side's rules of engagement, also for ships' guns and ASW aircraft: with weapons hold they do not fire, not even warning shots, and the aircraft hunt without dropping |
| AI level | mission, recruit, regular, expert | the sonar operators, wire guidance and the AI captain, if the boat belongs to this side; it overrides the mission's level |
| Starting alert | mission, A0-A3 | applies only at the start: a force at A0 in war is a force caught by surprise. After that it rises and falls as usual (ch. 8) |
| Loadout | mission, by class and year | the weapons loadout; with by class and year the boat also gets the standard loadout of its class |

**For the whole game:**

| Row | Values |
|---|---|
| Weather | by theater and season, or fixed (sea state 3, clear) |
| Navigation | realistic (ch. 5) or perfect |
| Sensors and stations | 1989 or modern (§1.4) |
| Seed | a number, or new every game |
| Maximum duration | in minutes, in quarter-hour steps; then the game ends by itself |
| On mission outcome | stop, or continue to the full duration |
| Time compression at events | does not stop, or drops back to 1× at every launch (the AI's too), hit, sinking, emergency surface and mine explosion |
| Civilian traffic | civilian ships in the theaters (§3.1) or none; the test scenes never have it |
| AI: defense, weapons, reactions, forces, ESM, sonar operators | yes or no: this switches parts of the AI off, to compare a game with and without them |

The AI switches are the ones used for tuning (Volume 2, chapter E6 §2.18):
- **defense:** evasion, decoys, withdrawal, collision avoidance, return fire;
- **weapons:** loadout, weapon choice, leg-based TMA, wire guidance;
- **reactions:** reactions to allies under attack, trailing, and INCSEA in peacetime;
- **forces:** alert, messages and zones; with forces off, defense and reactions go off too;
- **ESM:** the ESM of the AI's units;
- **sonar operators:** the AI's sonar operators, who classify and can get it wrong.

Turning one off shows what changes without that part of the AI.

## 12.4 The AI captain

The boat is commanded by an AI captain who sees only what the player would see: the contacts as the chart shows
them, his own estimated position, the weapons, the objectives and the rules of engagement he has received. He gives
the same orders the player gives: that is why replay and game code work as always.

He makes the transit and the patrol, listens, runs leg-based TMA according to his navy's doctrine and, if the
solution does not come, goes active with a ping. His experience is the level chosen for his side in the settings
(NATO for the 688, the Pact for the Alfa): he trusts the solution after 18 bearings as a recruit, 12 as a regular, 8
as an expert; with “from mission” he is a regular. Then:
- **torpedoes:** he attacks with the solution according to the rules of engagement. He wire-guides his torpedoes:
  meanwhile he stays under 12 knots and turns gently, so the wire holds. He reloads the tubes from the stowage racks;
- **missiles:** against ships whose position he has, between 15 and 100 km, from periscope depth;
- **mines:** when the objective is to lay mines, he goes to 12 km from the field and lays the Mk 67s in a fan, and as
  long as he has any he does not attack;
- **defense:** he runs from an incoming torpedo by changing depth, and launches a decoy, including the mobile one,
  abeam;
- **radio:** he sends the contact report on the first hostile named in the objective, and copies the broadcast at the
  scheduled windows;
- **navigation and withdrawal:** he takes fixes under realistic navigation, and withdraws if he is hit or out of
  weapons.

**In the original missions** the captain follows the briefing's plan, written for each of the 22. The plan gives
the conduct, the rules of engagement, the waypoints, the area and the exit. It comes only from the briefing and the
scripts, never from the enemies' positions, which change between variants. The conducts are:
- **hunt:** searches and attacks in the briefing area, as in TORPEX;
- **transit:** goes from waypoint to waypoint and, if someone is trailing him, shakes them with a sprint along his
  course on the other side of the layer, then drifts;
- **escort:** keeps station ahead of the convoy's planned track;
- **trail:** follows the designated contact at the briefing's range, with TMA and no pings;
- **evasion:** sprint and drift, to shake whoever is following;
- **land attack:** this is 0A. He loads the four antiship Tomahawks (TASM) into the tubes himself, launches them from
  periscope depth with the periscope raised within the mission's 5 minutes, and only then runs for Copenhagen.

The captain never leaves the mission rectangle, not even when running from a torpedo. The plan does not win more
often: it changes the conduct, because the captain does what the briefing says. In missions without a plan and
without an area in the objectives he patrols on station. What he is doing and why is shown on the boat's card and in
the log: “AI CAPTAIN: phase - reason”. In TORPEX, for example, he streams the towed array, runs TMA and fires twice.
The details are in Volume 2, chapter E6 §2.17.

## 12.5 The God's-eye view

Once the sandbox starts, the stations are replaced by the God's-eye view: the replay chart while the game goes on. The
boat's actions are told in the third person, with the class name (“Spruance detected Los Angeles”).

![The sandbox God's-eye view](../figure/vivo_sandbox.png)

*The God's-eye view in the “ANALYSIS ROOM - LIVE” console: the chart with truth on (SCENE0A, after five minutes), the AI
log with its filters on the right, the time strip and the three buttons below.*

Everything is in the “ANALYSIS ROOM - LIVE” console.
- **On the left** the chart screen, with the chart symbols (§5.6). The header shows the mission and the view; on the
  right the game time (“LIVE”, or “BACK” when you are looking at the past), the time compression (1× to 256×) and
  pause.
- **On the right** the AI log screen. The header shows the active filter; the first row shows the side (left click)
  and the type (right click). Below is the card of the selected unit.
- **At the bottom** the time strip: the moment and the nearest event, the bar with the ticks (colors and heights as
  in the replay, §10.4, here with all events, even in the picture views) and the intervention triangles, with
  NOW on the right. Below that, the footer with the keys and the three buttons END, COMPARE and NOW.

**The views** (V cycles through them):
- **Truth:** all the real units.
  - Each unit has its side's symbol, a line showing its next two minutes of course and a label with the class and the
    alert (“A2”). The trail of the last five minutes is faded, green for the boat.
  - Also shown are the position each unit believes it has, with a line to the real one and the 95% ellipse, raised
    periscopes and masts, the streamed towed array, pings, radar and radio.
  - Weapons in the water are in the color of whoever launched them, with a wire to whoever is guiding them; destroyed
    units have a red X.
- **NATO picture, Pact picture:** what the side knows as a whole, that is, its units' contacts and the radio reports.
  - Its units have the friendly color. Each target has its estimated position with the ellipse, or the bearing line
    if only that is known, and the label “CLASS AGE SENSOR”.
  - Without a class, the target is an unknown. Data older than ten minutes is faded.
  - **C** puts the truth of the other sides underneath, in gray, for comparison.
- **Picture of the selected unit** (Tab selects the unit): its contacts, with the estimated position or the bearing
  line, the label “CLASS QUALITY SENSOR”, and faded if they are not solid. There is also the cross of its TMA
  solution, dashed if the solution is not yet reliable.

**The log** scrolls on the right, the most recent event at the bottom: detections, classifications, engagements,
launches, hits, decoys, evasions, reactions, alert, messages, fixes, the captain's phases, and solid tracks and lost
contacts. The same event repeated within a minute becomes a single row, with “(×N)”.
- **The colors** are those of the replay ticks (§10.4): red for weapons, hits and damage; yellow for danger, escaped
  or ongoing; cyan for detections; white for start and end. Everything else has the text color.
- **The filters:** a click on “SIDE” cycles through all sides, NATO, Pact and neutrals; a click on “TYPE” through
  detections, weapons, maneuvers, alert and radio, captain. In a side's picture the filter follows the side; in the
  unit's picture only its own events pass.
- **A click on a row** takes the chart to the spot and selects the unit; with Shift the time goes there too.

**The selected unit's card:**
- the class and the number;
- depth, speed and course;
- the alert and the error of its estimated position;
- the TMA: the target, the legs, whether it has the solution;
- the weapons and the loaded tubes;
- the status (in action, destroyed, on the bottom, aground), plus raised masts and emissions;
- the last reaction, or for the boat the captain's last phase.

A click on the title, or S, makes the view follow the unit.

**Looking back.** A click on the time line, the arrows (the previous or next event in the log) or a click on a log row
take the view to a past moment: the game meanwhile goes on. Enter or the NOW button go back to live.

**The end.** The game ends at the maximum duration, at the outcome (if it is set to stop there), or with Esc. All the
keys are in Appendix A.

## 12.6 Afterward

When the game is over, the **spectator debriefing**: all the events, not just the highlights, with the truth on the
chart and the tracks of all units. Events that nobody knew at the time are marked “(NOT KNOWN AT THE TIME)”. Tab and
V go back to the known events only and to the captain's chart. From the debriefing:
- **S** opens the **technical statistics** (below);
- **P** opens the full replay (§10.4), with the truth and picture views;
- Esc closes. The track stays among the last twenty free replays.

**The technical statistics** are in the “analysis room”, like the replay. They have five tabs (1-5, Tab or a click on
the tab; Up and Down scroll; a click on a row that has a time opens the replay from there). The first has two
screens: the table on the left, the same numbers as “graphs” on the right. The other four have one wide screen. In
the footer, Tab goes to the next page and Esc goes back.

![Sandbox statistics](../figure/statistiche_sandbox.png)

*The first statistics tab: the summary by side on the left; on the right, as bars, detections made and suffered,
launches and decoys, the mean times from detection to alert, to solution and to engagement.*

1. **Summary**, one column per side:
   - units, lost and inflicted, the loss exchange;
   - detections made and suffered, the mean detection delay and range;
   - launches and hits, decoys and effective decoys;
   - the times from detection to alert and to engagement, the time to solution, the error at launch;
   - the probability of kill (Pk) by weapon.
2. **Detections:** for every pair of units from different sides, who detected whom, with which sensor, when detection
   was possible, when contact was made, when it became solid and classified (in yellow if misclassified), at what
   range, and the delay between possible and contact.
3. **Weapons:** every weapon launched, with launcher, target, time, duration, time on the wire and outcome (hit, kill,
   seduced by a decoy, missed, ran out, still running).
4. **Reactions and TMA:** for every unit the times from detection to alert, to engagement, to launch, and from threat
   to evasion; for every TMA the legs, the time to solution, the range, course and speed errors at launch, abandonment.
5. **Exposure:** time with periscope, mast and towed array out, seconds of radar, ping and radio, counter-detections;
   the mean and maximum navigation error and the fixes.

The definitions are in Volume 2, chapter F8 “The sandbox”.

## 12.7 The sandbox code

Every slide game has a 30-character code, such as `XXXXXX-XXXXXX-XXXXXX-XXXXXX-XXXXXX`: the game code (§11.4) plus
all the settings, level, alert and loadout included. It is shown in the slide debriefing and in the replay data. P in
mission selection lets you type it in (the field holds up to 40 characters) and reopens the settings already filled
in: Enter plays the same game again.

## 12.8 Series and ready-made slides

**Series.** A single game says little: the same situation, with another seed, can end another way. In the settings,
**S** (or the button in the middle of the footer, “S 10-SEED SERIES”) plays the same sandbox on ten seeds, from 1
to 10, with no window, up to four games at a time. The screen tells you how many games are done. The series cannot be
interrupted, and it is slow: ten two-hour games can take several minutes.

When the series is over its screen opens in the “analysis room”, with three pages (Tab, or a click on the tabs). NATO
is in cyan, the Pact in red:
1. **Outcomes:** how the games ended, one bar per outcome, with “how many OF how many”.
2. **By side:** every number in the statistics (§12.6), NATO and Pact side by side, on the same scale. Each row gives
   the mean ± the deviation and the minimum and maximum, and has a small chart: the line from minimum to maximum, the
   bar where the central 80% of games fall (from the 10th to the 90th percentile), the tick of the median. If the rows
   do not fit on the screen, the arrows scroll them. At the bottom the page 1 summary always stays: the most frequent
   outcome, each side's Pk by weapon and the series code.
3. **Histograms:** Up and Down pick the number, for example the loss exchange or the detection delay. For each side
   there is a histogram with the median dashed and the central 80% marked under the axis. Below, one bar per game in
   seed order: a click opens the replay of that game.

![Series](../figure/serie_sandbox.png)

*Page 2 of a three-seed series: for each number the mean ± the deviation, the small chart and the minimum and
maximum, NATO on the left and the Pact on the right; the page 1 summary at the bottom.*

Esc or Enter go back to the settings; the two footer keys (Tab next page, Esc back) also work with a click. Series are
kept in the game's data folder (`~/.local/share/melchior688/serie/`, one folder per mission, date and time), with the
summary `serie.toml`, the tracks of the games and a text summary; from the command line,
`--serie CARTELLA/serie.toml` reopens them.

**The ready-made slides** are the AI test scenes, each built to show one thing. They are on the Editor tab, in green;
the card on the right gives title, what it shows and duration, and the footer “ENTER SLIDE”. They open the
settings with the recommended values for that scene (fixed weather and navigation, duration, whether to stop at the
outcome or at events), which you can change before starting.

<!-- generato: vetrini_pronti -->
| God's-eye slide | What it shows | Duration |
|---|---|---|
| S1 - KPUG and allied SSN | A Soviet ASW group finds an allied Sturgeon: the VDS hears her at once, the solid track comes with integration. | 120 min |
| S1G - KPUG and allied SSN (war) | The same scene at war: the ships hunt until PROBSUB, then attack with ASW salvos. | 120 min |
| S2 - A Perry trails a Victor III | A Perry with her towed array trails a Victor III in peacetime; the P-3 comes onto her contact. | 120 min |
| S3 - The intruder in the bastion | An intruder in the bastion: Il-38, ASW group and a Victor III hunt him together. | 120 min |
| S3A - The bastion from the Alfa | The bastion seen from the Alfa: the ASW group finds the intruder within minutes. | 120 min |
| S4 - Two friendly SSNs in the same water | Two friendly submarines in adjacent areas; the Trafalgar and a Victor III find each other and fight. | 120 min |
| S5 - A merchant torpedoed in the convoy | A Victor attacks a convoy: a tanker hit, the escorts hunting the submarine. | 120 min |
| S6 - The Typhoon sails | A Typhoon sails from Kola past a spy ship and trawlers; an SSN waits outside. | 120 min |
| S7 - The crisis turns to war | A carrier group and a Victor: the crisis turns into war, and each unit learns it at a different time. | 120 min |
| S8 - The local party | The local party: a Koni in crisis with the US and at peace with the USSR hunts only the 688, and after 15 minutes declares war. | 60 min |
| S9 - The Sturgeon under the pack | A Sturgeon under the Okhotsk pack: her BQS-8 guides her under the keels, and its sweep can be heard. A Victor III and the Alfa hunt for her. | 60 min |
| M3 - Beyond the horizon | A Slava and two Perrys 120 km apart, at war: neither sees the other. Alone nothing happens; it is the scene of the spy experiment. | 60 min |
| M1 - Antiship shot with escort and a neutral *(being recalibrated: not yet in the library)* | Harpoon at a Slava with two Krivaks and a neutral freighter inside the box: the seeker takes the first echo. | 60 min |
| M2 - TLAM: launch area and uncertain navigation *(being recalibrated: not yet in the library)* | A TLAM mission from the onboard library: the launch area, uncertain navigation and the order by radio. | 240 min |
<!-- fine: vetrini_pronti -->

Not every scene ends the same way. In S1 the solid track usually comes between 1 and 6 minutes. In S6 the SSN waits
motionless on the mud of the slope: in the two hours it sometimes finds the Typhoon and sometimes does not, depending
on the seed.

## 12.9 The God's-eye slide

On the slide you can also step into the game while it runs, like a referee: add or remove units, give orders, break a
system, change the weather. It shows how the AI reacts to a surprise, and lets you compare the same game with and
without the intervention.

**The panel** opens with **G** in the God's-eye view (I and O zoom the chart). You choose, in this order:
1. the family: **forces** (add or remove a unit, an order, a change of side, the situation, the ROE, the alert),
   **failures** (engines, a sensor, the tubes, the rudder), **environment** (weather, time of day), **communications**
   (radio jamming, the false order) or **deception** (the staged incident, the false flag, the spy, the false contact);
2. the intervention;
3. the unit or the zone, with a click on the chart;
4. the parameters. The last item, “when: in”, at 0 applies it at once, otherwise it schedules it.

Backspace undoes the last intervention.

**What you see.** On the time line there is a triangle for every intervention, red if it failed, with its duration.
On the chart, next to the unit, is the family's mark; a “go to” order is dashed, the weather zone is a circle, a
removed unit stays marked with a cross for two minutes. In the replay **G** jumps to the next intervention, Shift+G
to the previous one.

**The false contact** is a source that moves with no hull, with the signature of the chosen class and a fidelity from
0 to 1. The lower it is, the more lines are missing from the spectrum, and below 0.7 the blade rate is missing; a ping
gives it away, because the echo is small (Volume 2, C5 §2.7 and §2.11).

In the truth view the false contact has the imitated class and the colors of the side it is taken for, with the
deception mark and the label FAKE. In the views of those who hear it (side, unit, the boat's picture) there is the
mark on the contact and the double arrow from the real source to where it is believed to be. If there is only a
bearing, the mark sits on the believed line at the true range, and this way you can also see the towed array's
mirror-image deception.

**The change of side** moves a ship or a submarine to the other side, at once and with no duration. You choose the new
side and who knows about it: the new side (unless you say otherwise), everyone or no one. The unit itself knows who is
who, and in the truth view it takes the new colors at once. Those who do not know keep believing it belongs to its old
side: they do not fire on it and do not guard against it. If it attacks, it gives itself away: the victim knows at
once, the victim's side after the formation's report, and the AI log shows “X finds out Y has changed sides”. The
captain's boat cannot be switched.

In the truth view, under the unit, the label SEEN AS NATO or SEEN AS PACT tells you what the others believe. If by
now only the other side believes it, the label says so: SEEN AS NATO BY THE PACT. The label goes away when both sides
know, and the log records the moment for each: “NATO knows Y has changed sides”. In the side and unit views Y has the
believed colors: for those who do not know, it is still one of theirs.

**Communications and deception on the chart.**
- At the top left are the interventions that apply to a whole side: radio jamming with no zone, the false order, the
  spy. Jamming with a zone has its own circle, like the weather.
- The staged incident stays up there for two minutes. On the spot there is the star of the explosion, or the mark
  where “nobody's” torpedo starts from. The torpedo runs in the color of the side it is attributed to, with the label
  NOBODY'S TORPEDO.
- As long as the false order lasts, under every unit that received it you see how it took it: BELIEVES (red), IGNORES
  or UNMASKS (green), CHECKS (yellow), NOT RECEIVED (gray).
- Whoever asks for confirmation transmits, like a submarine reporting a contact. If someone locates it, for two minutes
  a dashed yellow “DF” line runs from the locator to the transmitter. If the strategic network locates it, which is far
  away and off by tens of kilometers, there is no line: on the unit is the yellow label NETWORK DF.
- Under a unit that lost a message to jamming, the gray label MESSAGE LOST appears for one minute.

**Experiments.** In the settings, Tab opens the second page: the scheduled interventions. There you prepare an
experiment, which is saved in a `.m688v` file with the sandbox code. The A/B series plays it in pairs, with and
without interventions, on the same seeds; the comparison screen shows the differences and opens the side-by-side
replays of a pair: there the ticks on the time line are B's applied interventions, in the family's color, and the
yellow line is the point where the two games diverge; mouse wheel, I and O and dragging move both charts together.
From the command line: `melchior688 --sandbox --esperimento FILE.m688v --seme N`, with `--senza-interventi` for game
A. On the second page, **C** opens the list of files, with your experiments and ten ready-made ones, at 10 seeds.
Seven are on S5: “Early Alert”, “The Gale”, “The False Recall Order”, “The All-Seeing Spy Ship”, “The Missing
Escort”, “The Blast in Transit” and “The Escort's Broken Sonar”. “The Spy over the Horizon” is on M3. “The Victor and
the Spy” and “The Victor and the Reporting Krivak” are on M4, a scene that is not among the ready-made ones. What the
series already played show is in chapter T12 §10. The spy gives the picture to submarines only if they come up to
antenna depth, and for a torpedo that data is not enough: in S5 nothing changes, because the Victor is always busy
with its target and never comes up to copy. In M3 it does, because the Slava fires missiles. In M4 it does not either:
the Victor already hears the convoy on its own (chapter E6 §7).

**The false flag.** An attacker's torpedo goes out in the colors of another side, and whoever is hit blames that
side. In the panel you choose the attacker from the list of units, then the target. In the truth view the torpedo has
the label FALSE FLAG: TAKEN AS NATO and the double arrow from whoever really launched it. From the hit on, if the blame
falls on the wrong side, the label SEEN AS NATO sits under the launcher.

**The environment on the chart.** Layer, ice drift and polynya have the mark of the ENVIRONMENT family. With a zone
there is the circle and, in the center, the label: LAYER AT 120 M, LAYER X2, LAYER REMOVED, CHANNEL AT 600 M, POLYNYA
OPENING, POLYNYA CLOSING. Without a zone the label sits at the top left, such as ICE TOWARD 090 AT 0.5 KN, with the
arrow of the drift course. During the transition IN PROGRESS is added.

The polynya can also be seen while it changes. One that is opening is a disk of dots, the open water, with its edge
growing from the center out to the circle. One that is closing is the slanted hatching of ice over the whole zone:
sparse while it is nilas, dense when the ice is formed. When the intervention expires the ice goes back to how it was
over the same transition, with the label POLYNYA CLOSES or POLYNYA REOPENS. The captain does not see it on his
chart: he has the climatology charts and the ice canopy he measures with his sounder.

**The pack ice.** In theaters with ice, in the month of the game, the spectator's chart has the pack-ice hatching
where coverage is more than half, with its edge, and never over land. The edge moves when the drift changes, and the
polynya is a hole in the hatching. It is also shown in the saved replay of the slide. In games with the captain the
replay has none. A polynya opened where there is no pack ice draws no water: the circle and the label remain. If it
straddles the edge, the dots appear only on the pack-ice side.

**The sound profile.** Live, with a unit selected (Tab), there are two rows under the card, LAYER and AXIS, with the
depth at the unit's position; if an intervention changed them, the old value in parentheses: LAYER 100 M (WAS 225 M).
LAYER NONE means there is no layer to cross: removed by the intervention, or in polar waters, where the speed of sound
increases from the surface down. Below, the graph of sound speed against depth: the cyan curve is the current one,
the gray one the month's, if it has changed; the layer is dashed in yellow, the tick on the left is the unit's depth.
At the bottom of the graph is the depth it shows. In the saved replay of the slide the same graph sits next to the
boat's depths, on the same scale, with the layer row above. In games with the captain it is not there.

![The sound profile under the card: the intervention has moved the layer from 225 to 100 m](../figure/profilo_suono_vivo.png)
