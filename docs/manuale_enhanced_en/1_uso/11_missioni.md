# 11. Quick missions, editor and library

Besides the ten original missions, the Enhanced has three ways to put to sea: a mission generated on the spot, a
mission built with the editor, or one of the ready-made missions in the library.

## 11.1 Quick missions

![Quick mission](../figure/missione_rapida.png)

*The quick missions tab: the parameters on the left, the generated orders and the game options on the right.*

The “Quick mission” tab of the mission selection (R) generates a mission from a handful of parameters. The parameters
are on the left, the generated operation on the right.

**The parameters:**
- theater, season, time of day (dawn, day, dusk, night);
- mission type: patrol, hunt, anti-surface, escort, reconnaissance, minelaying, insertion;
- boat (688 or Alfa), forces in play, the enemy's “paranoia”, difficulty;
- airborne ASW, weather, whether it should count for the career;
- the seed.

Any field can be left “random”: the parentheses show what the seed picked.

**The mission code.** Seed and parameters are packed into a 13-character code, such as `XXXX-XXXX-XXXXX`. The same
code always gives the same mission, byte for byte: trade codes and you play the same game. You type the code in the
tab (Enter, or P from any tab), or pass it on the command line with `--codice`.

**On the right**, the operation: name, code, side, theater with date and time, a preview of the bottom, the first four
lines of the briefing, and whether it counts for the career. Enter plays it, starting from the briefing like the
originals. E opens it in the editor so you can modify it.

**For the career**, a quick mission counts only if it asks to, if it meets the thresholds and if the commander has not
already played that code.

## 11.2 The mission editor

![Mission editor](../figure/editor.png)

*The mission editor: the theater chart with the units, the mission tabs on the right, and below, the line of errors
and warnings.*

The “Editor” tab lists the missions: those from the library (LIB.), the player's own and the imported ones (IMP.),
plus “+ New mission” and “+ From an original”. Enter opens the editor; G plays the selected mission at once; I imports
a package.

**The editor** is a console, “PLANNING ROOM”: on the left, the theater chart in the graphics of the Navigation
station; on the right, the eight tabs as index tabs in two rows (1-8 or click). The fields are in phosphor, the label
dimmed and the value bright; in the Mission tab they come in three groups (the mission; place and time; rules). The
date is a single line (“15 OCT 1989”): the line below it, “CHANGING”, chooses whether a click changes the day, the month
or the year.

| Tab | What you do there |
|---|---|
| Mission | title (Italian and English), author, theater, side (688 or Alfa), situation, date and time, duration, difficulty, the enemy's “paranoia”, weather (simplified, the theater's own or fixed), the boat's initial damage |
| Units | friendly, enemy and neutral units, with class and behavior |
| Routes | the units' waypoints |
| Zones | the mission areas, which the rules monitor |
| Objectives | what the player must do, primary and secondary |
| Rules | the triggers: when something happens, what the mission does |
| Briefing | the text of the orders |
| Test | the check and the sea trial |

**On the chart:** left-click selects, dragging moves a unit or a zone, right-click adds (a unit of the selected class, a
waypoint, a zone, the center of an objective); dragging empty space moves the chart, I and O zoom. In the tabs every
field changes with a click (left forward, right back); text fields are typed, Enter confirms and Esc cancels.

**At the bottom of the tab** the check is always in view, with its indicator light, and above it the first two
warnings: a click shows the offending unit. The common footer has four keys, which also take a click: **Esc** returns
to the menu, **S** saves, **E** exports the package, **G** runs a sea trial (the mission is played from the briefing,
and in a career it counts as an editor mission). Editor messages appear in place of the help line.

**From an original** opens one of the 1989 missions in the editor, with units, routes, loadout and briefing: not the
logic of the original scripts.

## 11.3 The mission library

The library collects ready-made missions, built with the editor, to play or to use as a starting point. There are
two series:

- **scenarios inspired by real events** of the Cold War, from the dossier on historical episodes (Volume 3): Vestfjord,
  Mining Ship, Quarantine, Ivy Bells, The Cable Guard, Tankers, Cork, Valona, Operation Aport, The Frigate's Cable,
  Hold the Line, The Hunter Group, Outlaw Shark, The Waiting Trailer, The Anchorage, The Ladder, Under the Bow, The
  Archipelago, Holy Stone, Five Hundred Yards, The Long Way Round, Two-Degree Water, Zero Depth, Boomer's Shadow;
- **original scenarios**: The Iron Whale, The Teriberka Fisherman, Shallow Water, Taut Nerves, The Gate of Hercules,
  The Defector, The Yekaterina Bridge, Wounded Wolf, Long Shadow, Under the Bastion, Race to the Wreck, The First Echo,
  Launch Window, and the three recognition missions in the Strait of Gibraltar: Silhouettes in the Strait, Levanter
  (the morning after, in fog) and Running Lights (at night, with navigation lights); then the two under the ice, The
  White Bastion and The Yekaterina Sill.

There are 41 today, 24 historical (S01 to S25; there is no S21) and 17 original (I01 to I17), for both boats. Each one
has been tested: it plays without errors, and it can be won and lost in the intended ways. Three use the missiles of
the fire control page (§6.4): The First Echo with the Harpoon, Outlaw Shark with the TASM in an exercise, Launch
Window with the land-attack Tomahawk.

## 11.4 The game code

Every game started from the menu gets a **new seed**: even the original missions come back as in 1989, with
different variants and dice rolls every game. The seed and the choices are stored in the **game code**, 18 characters
long, such as `XXXXXX-XXXXXX-XXXXXX`:
- the fingerprint of the mission file (the mission and its version);
- the seed;
- the menu options: 1989 or modern stations, chart, weather, enemies, sonar operator, navigation and GPS. The music
  (M, §1.6) is not part of it: it is a menu choice, not a game choice;
- whether the game has no civilian traffic (§3.1). Codes from before October 28, 2026 have traffic on.

Codes from before October 29, 2026 (they begin with 4-7) can still be read, with GPS off; new ones begin with 8-B.

**Where you see it:** at the bottom of the right-hand column of the briefing, on the outcome page of the debriefing
(E), in the Honor Roll, in the replay data.

**How you use it:** P in the mission selection, on any tab, lets you type a code.
- A **quick mission** code (13 characters) takes you to the “Quick mission” tab with its parameters.
- A **game** code looks for the mission among the originals, the library, the editor and the imported ones, and starts
  it at once with that seed and those options. If the mission file is gone or has changed, the selection screen says
  “mission for this code not found, or changed since”.
- A **sandbox** code (30 characters) reopens the sandbox settings already filled in (§12.7).
- On the command line, `--codice` accepts all of them.

The code is case-insensitive and ignores hyphens; O counts as zero, I and L count as one. A wrong character, or two
adjacent characters swapped, are always caught.

The same code, with the same orders, replays the same game, but only with the same version of the game: an engine
update can change the course of events.

## 11.5 Sharing missions

An editor mission is exported (E) as a **package**, `.m688m`: a single file with the mission data, the briefing and
the checks. The package carries the format version, an integrity check and the list of what it needs (theater,
classes, game version), so whoever imports it knows right away whether they can play it.

Imported missions run in an **isolated** environment: their Lua scripts cannot touch files, the network or the system,
because they come from other people.

## 11.6 The sandbox, the AI on a slide

V in the mission selection, on any tab, opens the **sandbox** on the selected mission: a game with no player, where
the boat too is commanded by the AI. Settings, AI commander, God's-eye view, technical statistics and the sandbox code are
covered in chapter 12.
