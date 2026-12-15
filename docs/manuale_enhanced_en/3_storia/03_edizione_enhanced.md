# 3. The Enhanced edition

*From the project presentation (`docs/presentazione/progetto_en.md`) and the roadmap (`docs/00_ROADMAP.md`).*

## 3.1 What it is

A non-commercial remake of *688 Attack Sub*, written from scratch as a new program, in two layers:

- **the Classic**: the 22 original missions with the original rules, recovered from the DOS executable and the mission
  scripts, not imitated by eye. Results are checked against reference runs: the same orders and the same seed must give
  the same game;
- **the Enhanced**: the same missions and the same boats, plus what a 1989 home computer could not do. Sound propagates
  according to physics, sonar and electronic warfare work as on the real boats, weather and sea come from climate data;
  then damage, a career with real ranks and medals, the editor and a library of new missions drawn from Cold War
  episodes.

It is a fan project, not affiliated with Electronic Arts. The original game's assets (graphics, font, texts, mission
files) are not redistributed: the game reads them from the player's own copy.

## 3.2 The requirements

The project's author set them at the start (roadmap, “Requisiti del progetto”), and since then they have guided every
choice:

1. everything in **Italian**: texts, shipboard voices, interfaces, manuals;
2. **single player only**: the modem code is not ported;
3. **mechanics rewritten** realistically and in depth, on the official, technical, academic and historical sources of
   both blocs;
4. real **sonar, radar and oceanography**, and a mature **AI**, inspired by doctrine;
5. the **extraction** of all the original assets;
6. the **documentation**: the translation of the original manual and this manual;
7. **dynamic weather**;
8. **day and night** with real astronomy, rebuilt **periscopes**, all the **stations** realistic;
9. **armament** consistent with the theater and the year;
10. a free **mission editor**, quick missions and the library;
11. realistic **damage and repairs**;
12. the **Alfa** without unreadable Cyrillic: Latin characters in a “Soviet” stencil font;

and so on up to the thirty-first, the symmetry between player and AI (Volume 1, chapter 1). Two principles run through
them all: **the Classic stays identical**, and **the aesthetic is the period's 256-color VGA**, with AdLib and Sound
Blaster audio.

## 3.3 How the work is done

The project is developed with Claude Code (Anthropic), as a small team of artificial-intelligence sessions working in
parallel, coordinated by a human designer, the project's author: he or she sets the direction, approves every research
proposal before code is written, and judges the results.

- **The main session** coordinates: it keeps the roadmap and the list of open items, assigns the work so that no two
  sessions touch the same files, approves the interfaces between modules and wires the pieces into the game screens.
- **Four specialist sessions** work together:
  - reverse engineering, acoustics and sonar: the disassembly of the original, the mission virtual machine, the sound
    model, the sonar stations, the weapons load-out, the career, the achievements, the replay, the statistics;
  - the mission runtime: the simulation, the radio room, airborne ASW, collisions, naval gunfire, mines, the AI's
    doctrine;
  - the graphics kit: the 3D models from photographs, ship damage and sinking, the effects, the consoles of the two
    boats, the encyclopedia and this manual;
  - missions and media: the quick-mission generator, the editor, the library, the trailers.
- **Contracts first.** When a feature spans several sessions (naval gunfire: data, firing, damage, graphics, audio,
  screens), its interface is written down and approved before the code, and every piece is delivered against it.
- **Research first.** Every major feature starts from a written dossier, with the sources and the confidence of every
  number: twenty-four so far. Values without a source are marked **ESTIMATE** in code and data, so they can be found and
  replaced later.
- **Regression as a rule.** Every change is checked with the automated tests, with the survey of 110 Classic games
  (which must stay identical) and with the fingerprints of the simulation and of the screens.

## 3.4 Reverse engineering

- The DOS executables were unpacked (EXEPACK) and analyzed with **Ghidra 12**, through an MCP server that gives an agent
  function-by-function access, with **Capstone** for the 16-bit disassembly and **Python** scripts for the data formats.
- The mission virtual machine was rebuilt, and the 22 missions converted to readable **Lua**, which the new engine runs
  with the original semantics.
- Every asset was extracted and converted: sprites, palettes, fonts, screens, the OPL2 music, the 4-bit samples. The ship
  database, the sensor ranges, the damage tables and the messages are mapped, with their addresses.
- The original manual (about 21,000 words) and all the game's texts have been translated into Italian.
- Comparison with the original running in **DOSBox Staging** keeps the Classic honest.

## 3.5 Sources

- **Declassified intelligence**: CIA estimates of Soviet naval and antisubmarine forces, DTIC technical reports, NATO
  publications.
- **Naval references**: Polmar and Moore, Friedman, the period *Jane's*, the Naval History and Heritage Command, the
  Federation of American Scientists, GlobalSecurity, NavWeaps, and the Russian-language sources (deepstorm.ru,
  militaryrussia.ru, Apalkov, Pavlov).
- **Acoustics**: Urick, *Principles of Underwater Sound*; Ross, *Mechanics of Underwater Noise*; Waite, *Sonar for
  Practising Engineers*; Coté, *The Third Battle*.
- **Ocean and weather**: EMODnet Bathymetry and NOAA ETOPO 2022; World Ocean Atlas 2023; Copernicus ERA5 (1981-1990).
- **Images and sounds**: US Navy and Department of Defense photographs in the public domain, Wikimedia Commons files under
  CC0, CC BY or CC BY-SA, audio samples under CC0, public domain or CC BY: each with its credits.
- **Generated illustrations**: the control room (F9) and the Enhanced's commander portraits are generated with PixelLab
  (pixellab.ai) and finished for the game; PixelLab's terms leave the images to whoever generates them and allow their
  distribution (details in `data/motore/immagini/pixellab/CREDITI.md`).

Every number in the data files carries its source and its confidence. The photo credits are in the game's Museum; the
complete ones in the package's `LICENZE/CREDITI.txt` file.

## 3.6 The software

- **Engine**: C++20, SDL3, a 640×480 indexed 256-color canvas, CMake and Ninja, doctest for the tests, Lua 5.4 for the
  missions, toml++ for the data, ymfm (Aaron Giles) to emulate the FM chip of the original music.
- **Data pipeline**: Python 3.13 with NumPy, SciPy, Pillow, xarray, netCDF4 and gsw (the TEOS-10 seawater equations). It
  turns the research data, bathymetry, climate and 3D models into the engine's formats.
- **Reverse engineering**: Ghidra with the JDK, the MCP server for Ghidra, Capstone, DOSBox Staging.
- **Media**: FFmpeg for the trailers; FluidSynth with the MuseScore General soundfont for the music.

## 3.7 Milestones

A short chronology of the blocks of work, from the dates of the project documents (`docs/`). Every block has its plan
before the code.

| Date (2026) | Block | Document |
|---|---|---|
| Oct. 22-23 | reverse engineering of the original, the technical decisions, the new engine | `00_ROADMAP.md`, `01`-`04` |
| Oct. 24-25 | damage and sinking, weather and sea, naval gunfire, the mission library | `10`, `15`, `16`, `17` |
| Oct. 26 | interactions between AI units and symmetry with the player | `18` |
| Oct. 27 | the sandbox, the AI slide | `19` |
| Oct. 28 | the missile fire-control station, the bottom display and the echo sounder | `21`, `24` |
| Oct. 29 | the recognition handbook and the rangefinder; achievements, statistics and career; navigation lights | `25`, `26`, `27` |
| Oct. 30-31 | pack ice and life under the ice; the coastal lighthouses | Volume 2, E11 and C9 |
| Oct. 31 | God's slide (the spectator steps in); the opening video | `28`, `29` |
| Oct. 31-Nov. 3 | critical damage: magazines with their charge, fuel, submarines with live loads, ships that blow up | Volume 2, E2 and B3 |

## 3.8 Legal note

*688 Attack Sub* is a trademark of its respective owners. This is a non-commercial fan project, not affiliated with
Electronic Arts. No original asset is distributed: the game reads them from the player's own copy. Third-party data and
media are used under their licenses, listed in the credits.
