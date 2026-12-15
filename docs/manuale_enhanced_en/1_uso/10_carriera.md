# 10. Career and mission record

An Enhanced mission does not end with a number. What remains is the debriefing with its events, the replay to watch
again, the patrol report with the score, the decorations, the commander's service record, the achievements, the
statistics. All of this applies to the Enhanced; the Classic keeps the original's outcome report.

## 10.1 Captains, ranks and service record

**The Captains' Roster** (C from the mission selection) holds up to eight careers, like cards on a desk: photo,
name, rank, navy, missions, points, decorations, status. The “IN COMMAND” stamp sits on the ID photo. Empty slots are
dashed outlines numbered 2 to 8. The “NEW CAREER” card opens the form: name, navy, short or full career, leniency. F
opens the service record, B the achievement board, O the Honor Roll, S the cumulative statistics.

![Captains' Roster](../figure/albo_ritratti.png)

*The Captains' Roster with six careers: three from the US Navy (lieutenant, lieutenant commander, commander) and
three from the VMF (captain-lieutenant, captain 3rd rank and captain 2nd rank).*

**The commander's photo** is a portrait generated with PixelLab: four faces per navy, each at two ages (one also at
three). The career seed picks the face, and it stays the same for the whole career; the age shown is the one closest
to the commander's, who grows older with years of service. Ranks and decorations are drawn by the game over the photo,
and they change as the career goes on: the ribbon bar, the dolphins, the Command at Sea pin; on the tuzurka, the
diamond badge, the commanding officer's badge, and the stripes and stars of the shoulder boards. The cap visor is plain
up to lieutenant commander and captain-lieutenant, and gets oak leaves from commander and captain 3rd rank. With
`--grafica-procedurale` the photo goes back to the one drawn by the code; the khaki uniform in the briefing is always
drawn by the code.

**The new-career form** has four rows: name, navy, career, leniency. Every choice is always in view as a box, and the
filled one is the one selected: US NAVY (688) or VMF (ALFA), SHORT or FULL, the three leniency levels. One click is
enough. From the keyboard you type the name, and Enter moves to the next field; it does not open the service record.
Tab, Shift+Tab and up and down change field; left and right change the choice. Enter on the last row, or the OPEN THE
RECORD button, opens the service record; Esc cancels. Without a name, the navy's default name is used.

The navy holds for the rest of the session: the commander takes command for that navy, and the menu, like the quick mission
tab, moves to his boat. If the only commander in command is a VMF one, the menu also starts from the Alfa on later
launches.

**Deleting a career.** With a commander selected, the footer shows E DELETE. The first press asks for confirmation:
“DELETE RAMIUS? THE CAREER WILL BE LOST FOREVER”, with the buttons ESC NO, KEEP HIM (Enter means no) and E YES, DELETE.
The second E, or a click, deletes: it is final. The service record goes and the command slot is freed; statistics and
replays remain. Backspace, pressed twice, works too.

The footer is wooden, with keys like brass nameplates, and it also responds to clicks. With no commander selected: ESC
MENU, O HONOR ROLL, S STATISTICS, ENTER NEW CAREER. With a commander: ESC, F RECORD, S, E DELETE, ENTER TAKE COMMAND,
grayed out if the commander cannot go to sea. Notices (taking command, the delete confirmation) appear in place of the
help line.

The commander **in command** of each navy goes to sea with his side's next mission. The killed, the relieved and the
discharged stay on the roster, but cannot be loaded.

**The ranks** are the real ones of the two navies:
- US Navy: Ensign, Lieutenant (jg), Lieutenant, Lieutenant Commander, Commander, Captain;
- VMF: Lejtenant, Starshij lejtenant, Kapitan-lejtenant, Kapitan 3-go ranga, Kapitan 2-go ranga, Kapitan 1-go ranga.

The career closes at Captain (Kapitan 1-go ranga), in command of a squadron (a brigade, for the VMF): the rank of rear
admiral exists in the tables, but no phase of the career reaches it.

The **full career** starts from the lowest rank; the **short career** starts at Commander (or Kapitan 2-go ranga),
already in command. Promotions go through selection boards: below zone, in zone or above zone; two failures of
selection lead to discharge. On the Soviet side, the zampolit's (political officer's) evaluation also weighs in.

**Leniency:** realistic, lenient (one second chance per career), arcade (no relief of command, just fewer points).

**The service record** (“Officer Service Record”, “Lichnoe delo”) collects personal data, service history, fitness
reports with the ranking among peers of the same rank, decorations with their citations, selection boards and
disciplinary actions.

![Service record](../figure/fascicolo_ritratto.png)

*The first page of a commander's service record: visor with oak leaves, dolphins, ribbon bar and Command at Sea pin.*

## 10.2 The debriefing

![Debriefing](../figure/debriefing.png)

*The debriefing of a game with no player in S5, the convoy: the chart with the track; on the sheet the fourth event,
the sinking of the tanker, with its mini-postcard; the list of highlights with the current event in reverse video.*

At the end of the mission, the debriefing goes back over the **events one at a time**, like the flight simulators of
the late '80s:
- on the left, the theater chart with the boat's track, drawn up to the current event; events already seen are
  numbered markers, the current one is yellow and always stays on top. Labels that would touch merge into one: “12-18”
  if the numbers are consecutive, “12+6” if not, meaning number 12 and 6 others. Zoom in and they separate again;
- on the right, on a white sheet, the event in typewriter text: number and time, type, the **mini-postcard** pasted
  on, the text, the range as dots and the interest as tick marks;
- below, the list of highlights, with the current event in reverse video; a click on a row takes you to that event.

**The mini-postcard.** Every event has its own vignette. The scene comes from the snapshot of that instant, if there
is one, such as a ship hit, a surfacing or a missile launch. If not, it is rebuilt from where the units were at that
instant, with the subject surfaced and close: it is a vignette, not the real view, and without the snapshot it has no
smoke and no water columns. What cannot be seen, such as a sonar contact, a ping, the radio, damage or a zone, has its
own period icon, and so does the periscope left up too long. A vignette is never empty sea: what cannot be framed,
such as a biological contact, gets the waterfall icon. A torpedo seduced by a decoy shows the boat, because neither the
torpedo nor the decoy can be seen.

The postcard for a **sinking** is not a snapshot of the instant: at the moment of the event the ship is usually still
almost upright. It is a composed scene using the model of her class, in which you see her go down: by the bow, by the
stern or on her side, always the same way for the same unit, with holes, soot and a break if the physics produced
them; a ship broken in two stays in two halves in a V. Around her, smoke, an oil slick, foam and debris. A surfaced
boat sinks by the stern with her bow high. Of a submerged boat or a downed aircraft you do not see the hull: what is
left is a water column, foam, a slick and debris. It is a vignette: neither the column for a boat at 200 m nor the
smoke comes from the simulation.

**Controls:** arrows or Enter move from one event to the next; **Tab** toggles all events or just the highlights;
**V** shows the truth: the true tracks of all units and the events nobody on board knew about; V again returns to the
on-board picture; **S** opens the mission statistics. The help line above the footer reminds you of them. **On the
chart:** drag to move it, use the wheel to zoom around the point under the pointer, or I and O. The chart recenters on
the event by itself only when you pick one that is out of view. The footer has four keys, which
also work with a click: **Esc** closes, **R** resumes from here (§10.4; grayed out in the outcome and in the ACINT
report), **P** the replay, **E** the outcome.

**The outcome** is the mission report, typewritten on the sheet. The stamp gives the category: green for success,
brown for partial success or a reprimand, red for everything else. Then completeness, duration and weather as dots;
the objectives with check boxes (an X if achieved, failed ones in red, secondary ones in gray); weapons and targets,
correct and wrong classifications, maximum damage, orders violated, the message from command; at the bottom, the game
code. Enter moves on to the ACINT report, if the sonar recorded contacts, or closes.

## 10.3 The patrol report and the ceremonies

![Patrol report](../figure/rapporto_pattuglia.png)

*The patrol report: the seven score items, the multiplier and the assessment.*

After the debriefing comes the **patrol report** (“Patrol report”, “Donesenie o pokhode”). The score is the sum of
seven items, times a multiplier:

| Item | What it measures |
|---|---|
| **R** Result | the objectives achieved |
| **C** Completeness | secondary objectives, classifications, radio reports |
| **S** Stealth | how much you exposed yourself: pings, DF fixes, sightings, ESM, transients, buoys |
| **O** Orders | the ROE and the radio series received; every infraction costs points |
| **E** Efficiency | hits per launch, a load suited to the mission |
| **D** Damage | damage taken, wounded, killed, weapons lost |
| **V** Violations | neutrals or friendlies hit, firing without orders, prohibited zones, territorial waters |

The **multiplier** is the product of the situation (peace, crisis, war), the opponent, the realism and the danger
faced. The report shows the whole chain, from the exact sum of the items to the total, and the aids that were on with
their weight: you can see what each aid costs. Realism starts at 1 and each aid takes a little off, down to 0.5:
- exact navigation;
- GPS;
- easy ASW;
- contact truth (V);
- everyone's wakes;
- the expert sonar operator;
- the LOFAR colored by bearing, if you looked at it;
- acoustic signatures without variations.

Next to the total, a verbal assessment with the strongest and the weakest item.

Then the **ceremonies**, if any:
- the **personal decoration**: the commander in uniform, the medal in its case, the ribbon added to the ribbon bar,
  the citation on stamped paper. From the Navy Achievement Medal to the Medal of Honor; from the “For Battle Merit”
  medal to Hero of the Soviet Union. A second award of the same decoration takes more. No decoration if there are
  violations;
- the **unit award**, with the crew mustered in front of the sail; never if the mission failed;
- the **promotion** and **disciplinary actions**: reprimand, board of inquiry, relief of command;
- the **newspaper**, for outcomes that make the news: the “Norfolk Herald” or the TASS communiqué;
- **In memoriam**, if the commander is killed: “On Eternal Patrol”, or “Vechnaya pamyat'”.

**What counts for the career:** the original missions; quick missions that ask to count, the first time that code is
played; editor missions only in the “open” career. A repeated mission earns less and less.

## 10.4 Resume from here and the replay

**Resume from here** (R in the debriefing, on the current event, then Enter): the game restarts identical (mission,
seed, options, load) and is replayed with the orders given up to that instant, behind a waiting screen. Then the
player is in command again. The original mission goes on record as it was; the resumed game does not count for the
career.

**The replay** (P in the debriefing) shows the game from above, without re-simulating it, in the “analysis room”: a
console with the big chart on one screen.

![Replay](../figure/replay.png)

*The replay in the “truth” view, on the S5 convoy: the big chart, the legend at bottom left, the readout at top right
with launches in light red, the timeline under the chart with its colored ticks.*

- **two views**, toggled with V: the **truth**, that is all the real units with their wakes, weapons in the water
  with their wires and masts raised; the **player's picture**, that is the contacts as they were known, the TMA lines
  and the solution. The symbols are those of the chart (§5.6), with the legend at bottom left (“WHAT YOU KNEW” or
  “ALL UNITS”);
- **the readout**, at top right: the last four events, in light red those that are red on the timeline, and the
  depth over the last ten minutes, for the boat and the target, over the bottom and with the thermoclines; at bottom
  right, the 10-mile scale;
- **the timeline**, a thin strip under the chart: every event is a tick. The color gives the type. Red for whatever hits, does damage or is a weapon launching:
  launches, hits, sinkings, collisions, groundings, gunfire, damage, mines. Yellow for danger, escaped or ongoing:
  torpedoes in the water and evaded, decoys, close passes, water columns, surfacings, pings searching for you,
  prohibited zones. Cyan for detections, your own classifications, engagements and mines found. White for start and
  end. Gray for the rest: radio, AI routine, measurements. The height gives the event's
  interest (the log value, 0-100): from 70, full height (a sinking, a hit taken); from 50, shorter (one of your
  launches); from 30, low (detecting a ship); below that, a dot on the line. The most interesting ticks stay above
  the others, the time cursor above them all. In the PICTURE view, events you did not know about do not appear. The
  resume point is a green line. P plays and pauses, Page Up and Page Down (also `+` and `-`) set the speed from 1× to
  64×, arrows ±30 seconds, Tab to the next event, a click to jump;
- **the chart** follows the boat. Drag it to move it, and the wheel zooms around the point under the pointer,
  like I and O; after moving it, a click on “FOLLOW THE BOAT (CLICK)” to the right of the header
  brings it back to her;
- **the footer**: Esc exits, V switches view, Enter picks the instant to resume from. The keys can also be
  clicked.

The sandbox's live replay (§12.5) still keeps the old layout.

Replays save themselves: in a career, in the commander's folder; outside a career, the last twenty. In the service
record, P on the selected mission reopens its replay.

## 10.5 Achievements and the Honor Roll

![Achievement board](../figure/bacheca.png)

*The achievement board: the category tabs at the top, the medallions (those earned in color), and below, the card of
the selected medallion.*

**Achievements** number 68, five of them hidden, in seven categories: tactical, stealth, technical, historical,
career, editor, hidden. The 13 added on October 31, 2026 reward:
- work under the pack ice: surfacing in a polynya, hours under the ice without collisions;
- night recognition: ships identified by their lights, a ship running darkened;
- rescue: every man in the water saved. One level only, understated;
- trailing: minutes in a submarine's “baffles” and, hidden, the five hundred yards;
- mines detected and avoided;
- helicopter overflights and towed-array ships passed close by without being detected;
- the catalog of recognized classes and the historical missions of the library. Many have three levels: bronze,
  silver, gold. After the outcome, the “New achievements” page shows the ones just earned.

**The board** (B from the Captains' Roster) shows them as embossed medallions, one tab per category (1-7 or Tab):
the rim shows the level reached, those still to earn are gray, hidden ones show “?”. Below: the condition, the date,
the mission and the progress (“12 of 20”). G toggles between the commander's achievements and the player's global ones.

![Honor Roll](../figure/albo_onore.png)

*The Honor Roll, best missions tab.*

**The Honor Roll** (O from the Captains' Roster) is a period ledger with three tabs (1-3 or Tab; arrows to
scroll):
- **best missions**: the top twenty, with score, commander, mission and dates; the code (of the quick mission or of
  the game, ch. 11) in a box, to copy down and play it again;
- **best careers**: the top ten closed careers, with the highest decoration and the status; the killed with a cross
  or a black ribbon;
- **historical commanders**: ten cards of real Cold War boats and commanders, with their exploit and the source, no
  scores.

## 10.6 Statistics

![Overall statistics](../figure/statistiche_globali.png)

*The overall statistics in the “ANALYSIS ROOM” console: on the left the totals, averages and records; on the right the
chart of mission locations, theater by theater.*

**Mission statistics** (S in the debriefing), recomputed from the replay track:
- depth over time, with the surface and periscope depth bands;
- radiated noise level, with marks for pings and transmissions;
- time on the surface, at periscope depth, above cavitation speed; average and maximum depth and speed;
- exposures: periscope, antenna, towed array, transmissions, pings;
- weapons by class and by target;
- the first enemy detection: how, by whom, when, at what range; contacts, right and wrong classifications;
- the position heatmap on the theater chart;
- since October 29, 2026, the items for the new features:
  - **at the periscope:** right and wrong visual identifications, rangefinder measurements with the average error,
    AOB observations with the average error;
  - **missiles:** launched, hits, neutrals in the box;
  - **bottom and navigation:** fathometer pings, position fixes, average and maximum error of the estimated position;
  - **the intercept receiver:** torpedo alarms and torpedoes evaded after the alarm;
  - **mines:** detected (moored and bottom), fields crossed, mines avoided;
  - **radio:** messages authenticated and non-authentic ones recognized;
  - **collisions:** collisions, near collisions, gunfire hits taken (a salvo counts as one; totals from before
    November 5, 2026 count every round);
- since October 31, 2026:
  - **ice:** time under the pack ice, collisions with the ice, surfacings in the pack ice, ice keel warnings;
  - **night:** identifications by lights alone and by silhouette, those of ships running darkened, the time with
    your own lights on;
  - **trailing:** the longest stretch astern of a submarine, the minimum range to a foreign submarine, the times a
    submarine classified you;
  - **airborne ASW:** helicopter and aircraft overflights, air-launched torpedoes evaded;
  - **rescue:** the men saved.

**Cumulative statistics** (S from the Captains' Roster): for the commander or for all games, in the “ANALYSIS ROOM -
OVERALL STATISTICS” console. On the left, totals, per-mission averages, detections and records; on the right, the
“WHERE YOU WENT” chart with the heatmap by theater and, below it, weapons and ships sunk. Tab or a click on the chart
changes theater; the footer keys also respond to clicks. With no missions the values are dimmed dashes, and a box on
the chart explains how it fills up.
