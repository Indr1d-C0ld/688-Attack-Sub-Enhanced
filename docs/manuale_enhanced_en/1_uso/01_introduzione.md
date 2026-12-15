# 1. Introduction

*688 Attack Sub* came out in 1989 from Electronic Arts: an American 688 or a Soviet Alfa, ten missions ranging over
the Faroe Islands, the Barents Sea, Gibraltar and the Pacific. This **Enhanced** edition keeps the 256-color VGA
graphics and the period sound, but rebuilds everything underneath from scratch: acoustics, sensors, weapons, damage,
the sea, the opposition. The goal is for everything on the screen to come from documented physics, and for the
captain's decisions to carry the weight they carried at sea in 1989.

This chapter explains how the original game and the new one live side by side, what changes, the principle that
governs the AI, and the path from the menu to the sea.

## 1.1 Two games in one: the Classic and the Enhanced

The program contains two ways to play, carefully kept apart.

- **The Classic** is the 1989 game as it was: same missions, same rules, same outcomes. The ten original missions
  were converted from the scripts in the executable and run on an engine that reproduces their rules. A battery of
  110 test games checks, after every change, that weapon hits, successful attacks and destroyed units stay identical
  to the original. You start it from the command line with `--missione` (for example
  `melchior688 --missione SCENE1A`), with no other options.
- **The Enhanced** is the new simulation. You start it from the menu (`melchior688 --menu`), or with
  `--regola simulazione` from the command line. It uses the same missions, plus the quick missions, the editor's and
  the library's, but everything that happens at sea is decided by the new model.

In the Enhanced the stations have consoles drawn from the real watch stations of the two boats (ch. 2). The
`--consolle no` option brings back the plain panels of the early versions: it is there only for comparison. The
control room shown at the Conn (F9) and the captains' portraits are illustrations generated with PixelLab; `--grafica-procedurale` (or
`grafica = "procedurale"` in `preferenze.toml`, §2.9) brings back the ones drawn by code.

> **Note.** The translated original manual (`docs/traduzione/manuale`) still applies to the Classic. For the Enhanced,
> this manual applies: where the two differ, Appendix C lists the differences.

## 1.2 What changes in the Enhanced, area by area

| Area | In 1989 | In the Enhanced |
|---|---|---|
| **Acoustics** | one detection range per class | the sonar equation with real sound-speed profiles by theater and month, layer, shadow zones and convergence zones, ambient noise from sea state, rain, shipping and biologics (ch. 3) |
| **Sonar** | a contact list and a filter | broadband waterfalls, LOFAR and DEMON, trackers, a towed array with its own curves, headphones with sounds generated from the signatures, a reference library, a sonar operator in the crew (ch. 3) |
| **Periscope** | a picture and the range | two periscopes on the 688 with their own optics, stadimeter and rangefinder, angle on the bow (AOB) that feeds the TMA, the recognition book, running lights and lighthouses at night under the real light of the sky, waves washing over the glass, a mast that shows up on radar (ch. 4) |
| **Radio and ESM** | a message archive and a signal level | VLF on the floating wire, broadcasts at fixed times, teletype; radar warning receiver with identified emitters; the intercept receiver for active sonars and torpedoes (ch. 4) |
| **Chart** | contacts and waypoints | period NATO or Soviet charts, plotting tools, TMA with the MATE tool; uncertain navigation with fixes and, if you want it, GPS; the bottom and ice-canopy display (ch. 5) |
| **Weapons** | torpedoes with four controls | the torpedo room before the mission, real and noisy reloads, torpedo settings, wire guidance, missiles with their own firing page, decoys and mines (ch. 6) |
| **Damage** | percentages per system | compartments, hull breaches, flooding that depends on depth, fires, damage control parties; ships that sink according to hydrostatics (ch. 7) |
| **Enemy** | fixed script tracks | helicopters and patrol aircraft with sonobuoys and dipping sonar, naval gunfire, mines, collisions (ch. 8) |
| **Sea and sky** | always clear | theater and seasonal weather, sea state, day and night with real astronomy, the ice pack with its keels and open water (ch. 9) |
| **After the mission** | a score | debriefing with the events and the mini postcards, replay, career with ranks and decorations, statistics (ch. 10) |
| **Missions** | the ten from 1989 | also quick missions, the editor and the library of historical and original missions (ch. 11) |
| **Watching the AI** | — | the sandbox: a mission with no player, with spectator views and technical statistics; the God's-eye slide to step in and compare (ch. 12) |

## 1.3 The principle of symmetry

The rule that drives the Enhanced is simple: **whatever the player can do and see, the AI can do and see too**, with
the means of its own unit and in its own situation. An enemy submarine does not know where you are until its sensors
hear you; an enemy torpedo obeys the same physics as yours.

In practice, today already:

- AI submarines move with the same dynamics as the player's boat: same turning circles, same acceleration, same
  cavitation;
- their damage uses the same compartment model as your boat, and ships that are hit sink with the same hydrostatics;
- ships open fire with their guns on AI submarines that expose themselves too, not just on you;
- enemy radars switch on and off according to an emission-control discipline, as you would.

AI units also interact with each other, with no player in between. A friendly submarine gets detected, an enemy
antisubmarine group hunts it, a friendly unit attacks on its own (ch. 8 §8.6, plan in
`docs/18_interazioni_ia.md`). The sandbox lets you watch them without playing (ch. 12).

## 1.4 1989: historical accuracy, 1989 mode and modern mode

Everything at sea matches what was in service in 1989, in the mission's theater. Where the original game got it wrong,
the Enhanced corrects it and says so:

- the destroyer *Forrest Sherman* in the first mission, decommissioned in 1982-83, is replaced by the *Spruance*;
- weapons that entered service after 1989 (for example the Mk 50 torpedo and the Spearfish) are flagged as
  anachronisms;
- in missions 7 and 10 the manual's geographic errors are corrected: the Kuril straits and the Danish straits.

Some features existed only after 1989. For these the game has an option, **1989 or modern stations** (Tab in the
mission selection):

- **1989**: the stations have only what was on board back then;
- **modern** (default): the aids of the 1990s are allowed. At the sonar you get automatic contrast control for the
  waterfalls (AUTO) and trackers that lock onto strong contacts by themselves; on the Alfa you get the sonar slots.
  In the torpedo room the 688 can embark the MOSS mobile decoy, marked “what-if”.

## 1.5 From the menu to the sea

![Mission selection](../figure/scelta_missione.png)

*The mission selection: the ten original missions with the 688 and Alfa indicator lights, the card with the theater and
the game options, and at the bottom the help line and the three keys.*

At startup the opening video plays, “The Same Sea”: about 1 minute 40 seconds, acted out by the engine with the 688 and
the Alfa, without words. Before it there are a few seconds of black while it gets ready. You skip it with Esc, Enter, a
click or almost any other key; keys with no command assigned do not skip it. A in the mission selection decides when you
see it again: OPENING VIDEO: ALWAYS, FIRST TIME ONLY, NEVER. The choice is kept in the `preferenze.toml` file (§1.6):
`[avvio] video` is `sempre`, `prima` or `mai`, and `visto` remembers whether it has already played once. From the
command line, `--senza-apertura` skips it for that launch.

**Classic or Enhanced.** On first launch, after the video, the game asks “HOW DO YOU WANT TO PLAY?”: two panels,
CLASSIC and ENHANCED (arrows, 1 and 2, or a click; Enter, or a second click, confirms). The choice is kept in the
preferences (`[avvio] modo`) and you are not asked again. You can change it whenever you like in the mission menu:
the first button at the top shows the mode, MODE: ENHANCED or MODE: CLASSIC, and you change it with a click or the O
key.

In Classic mode the menu has only the original missions and, among the options, only music and video. Quick, editor,
slide, codes and roster are disabled. Enter takes you straight to sea, with no briefing and no career: it is the same
game as `--regola classica`, with new variants and dice rolls every game. If you switch to the Enhanced with no
captain, the roster opens. From the command line, `--regola classica` or `simulazione` overrides the preferences and
does not write them.

This is the path of an Enhanced game.

1. **Captains' Roster** (C from the mission selection). Up to eight careers, each with its own service record. The
   captain currently in command for each navy goes to sea with that side's next mission: the 688 belongs to the US
   Navy, the Alfa to the VMF. On first launch the roster opens by itself.
2. **Mission selection.** Three tabs: the original missions, the quick mission (ch. 11) and the editor. At the bottom
   is the footer shared by all the front-end screens: three keys, which also work with a click (Esc exits, R moves to
   the next tab, Enter goes to the briefing), and above them a help line with the keys for the other commands. The
   help line also shows the code while you type it, and any notices. For the original missions, arrows or digits pick
   the mission, Left and Right pick the boat.
   - Game options, each with its own key drawn beside it, and every line can also be clicked: Tab 1989 or modern
     stations, D period chart or real bottom, W theater weather or fixed, K enemy difficulty (airborne ASW and guns),
     S the sonar operator in the crew, N perfect or realistic navigation (ch. 5).
   - M the music: the Enhanced theme in FM or for the MT-32, the 1989 title music for AdLib, Tandy or Covox, or off
     (§1.6).
   - A the opening video: always, the first time, or never.
   - F1 opens the Museum, the encyclopedia of everything in the simulation. On the left is the card file: the section
     between two `<` and `>` buttons and, below, the entries. The sections are the categories: submarines, ships,
     aircraft, torpedoes, sonars and so on. Left and Right, or a click on `<` and `>`, move to the next section; Up
     and Down, or a click on a line, select the entry. Enter, or a click on the section name, opens the index of all
     sections: there Up and Down scroll, Enter or a click opens the one selected, Esc closes it again. On the right is
     the entry: the picture (Tab changes it, “1/8”), the data sheet on a tag, and the text on paper, in pages
     (“(CONTINUED) 1/3”: Page Up and Page Down turn them). “IN GAME”, the gameplay tip, is written in blue ink; the
     “SEE” cross-references are in red and open with the digit. Every base has the chart of its area, with the
     location dot in the middle. The line above the footer reminds you of the keys. The footer keys (Esc, Tab, Page)
     also respond to a click, and the ones that do nothing are disabled.
   - P lets you type a game code or a quick-mission code, to replay a game (ch. 11).
   - V opens the sandbox on the selected mission: a game with no player, to watch (ch. 12).
   - Every game has a new seed: even the original missions change from game to game, as in 1989.
3. **Briefing.** The mission orders come in on the teletype on continuous-feed paper, stamped with the message's
   classification. They come in pages: the Up and Down arrows turn them, with “(CONTINUED) 1/3” or “(END)” at the
   bottom; Shift speeds up the printing. Tab closes the orders and uncovers the theater chart, with the “P” marking
   the departure point; once the orders are closed, the arrows or dragging move the chart, I and O or the mouse wheel
   zoom. The information layers (1-8, or a click on the line; 9 all or none) are green indicator lights: the ones the
   mission does not have stay off and are written in dark letters. The card on the right gives the boat, the theater
   and the radio window, the rules of engagement, the forecast weather and, if there is room left, the game code
   (it is always at the bottom of the outcome sheet in the debriefing). Esc declines the mission
   and returns to the mission selection; the three footer keys also work with a click.
4. **Torpedo room** (F7 from the briefing). The loadout: what to draw from the depot and what to have in the tubes at
   departure (ch. 6).
5. **At sea** (Enter). The mission.
6. **Debriefing, outcome and ceremonies.** The events one at a time on the chart, the patrol report, the decorations
   and the promotions (ch. 10).

![Briefing](../figure/briefing.png)

*The TORPEX '89 briefing: the first page of the orders on the continuous-feed paper, with the “CONFIDENTIAL” stamp,
above the chart; on the right the layers (orders and bottom switched on) and the mission card.*

**At sea, F11 shows all the commands** (Enhanced and Classic): from any station, on that station's tab, with time
stopped. F2-F8 or Tab change tabs, the Up and Down arrows turn the pages, F11 or Esc close it. The keys shown are the
real ones, even if you have changed them (§2.9).

![Commands screen](../figure/comandi_688.png)

*The commands screen on the periscope tab: in red, what to do before you raise it.*

**To raise the periscope** you need speed and depth, in that order: engine order telegraph ahead, Ctrl+P, wait for the
PERI indicator light on F4, then U. You cannot come up from a dead stop. The steps and the timings are in §4.1.

## 1.6 Music and sound

M in the mission selection cycles through the music outputs; the “M  MUSIC” line shows the one in use:
- **FM**: the Enhanced theme, on the emulated FM chip (OPL2, with ymfm).
- **MT-32**: the same theme for the Roland MT-32. It plays with samples rendered from the player's own MT-32 ROMs, if
  they are there (WAV files in `~/.cache/melchior688/mt32`); without them, it plays on FM.
- **1989 ADLIB**, **1989 TANDY**, **1989 COVOX**: the 1989 title music, by Rob Hubbard, in the three period versions
  taken from the 1989 executable (`CALLS.EXE`). The AdLib has nine FM voices, about 3 minutes, the best according to
  the 1989 manual. The Tandy 1000 has two square-wave voices, one noise voice and 4-bit samples, about 2 and a half
  minutes. The Covox Speech Thing has one sampled voice, a little over a minute. They play only once, as at the
  start of the original.
- **OFF**.

At every change the music starts over from the beginning. With FM and MT-32 each screen has its own music:
- menu and settings;
- briefing and torpedo room;
- debriefing, successful or failed;
- ceremony, once;
- roster, with service record, awards board, Honor Roll, statistics and series;
- Museum;
- editor.

On patrol, in the live God's-eye slide and in the replay there is no music. Interface clicks have a sound.

**At sea, in the Enhanced**, the shipboard alarms sound:
- diving and emergency diving;
- collision, flooding, fire, chlorine, SCRAM;
- battle stations.

Notices sound too:
- ESM, FLASH and teletype, ELF;
- ice and mines;
- periscope and antenna;
- launch and reload;
- the bosun's pipe at the start of the mission.

On the 688 they are the US Navy ones, on the Alfa the siren (ревун) and the Soviet bells.

**Ctrl+Q** mutes all audio, outside the sea and at sea in the Enhanced. In the Classic, at sea, the 1989 mute stays.

The choice carries over from one launch to the next, in the `preferenze.toml` file in the player data
(`~/.local/share/melchior688/` or `$XDG_DATA_HOME/melchior688/`):
- `[audio] musica_uscita` is the output;
- `[audio] musica` is the music volume, from 0 to 1 (default 0.7).

The old `musica.txt` file is read only once, to carry its choice over into the preferences. The choice does not go
into the game code. With `--audio spento`, or with no sound card, everything is silent.

In 1989 you chose the sound card once and for all at installation; here you change it from the menu.

## 1.7 How to read this manual

- Chapters 2-7 describe the boat and its stations, in the order you use them in a hunt: drive, listen, look, plot,
  shoot, survive.
- Chapters 8-9 describe the world outside the hull: the enemy and the sea.
- Chapters 10-11 describe what surrounds the mission.
- Numbers that come from estimates (because the sources are silent or still classified) are marked as such in the
  Museum too, with their confidence. The sources are in the research dossiers (`docs/ricerca`) and in Appendix D.
- **Planned** marks a feature that has been decided and is in development, but that the game does not have yet.
