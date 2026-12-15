# 2. How it was built

*What this project's reverse engineering found inside the 1989 game. The technical details, with formats and addresses,
are in `docs/01_analisi_tecnica_originale.md`, `docs/04_vm_missioni.md` and `docs/originale/`.*

## 2.1 The files

The game came on two disks. On the hard disk, after installation:

| File | What it is |
|---|---|
| `688.BAT` | runs `TITLE.EXE`, then `GAME n` according to the exit code: the mission choice |
| `TITLE.EXE` | titles and mission choice (17 KB) |
| `GAME.EXE` | the game (105 KB packed) |
| `CALLS.EXE` | the title music player (65 KB) |
| `DISK1.MLB`, `DISK2.MLB` | the resource archives: 205 files in all |
| `688.PAK`, `ALFA.PAK`, `TITLE.PAK` | VGA screens at 320×200, with their palettes |
| `MODEM.688` | the modem initialization string |

The three executables are written in Borland **Turbo C 2.0** (1988) and packed with Microsoft **EXEPACK**. To study
them the project wrote an EXEPACK unpacker from scratch: without it, Ghidra was analyzing code that was still packed.
`TITLE.EXE` even keeps its debug symbols, with the module names: `TITLE.C`, `DECODE.ASM`, `FBLOAD.ASM`, `SETEGA.ASM`,
`HERC_CGA.ASM`, `PALETTE.ASM`.

## 2.2 Graphics

- **Screens** at 320×200 in 256 colors (VGA mode 13h), with 8-bit-per-color palettes. One palette for day and one for
  night (`DAY.PAL`, `NIGHT.PAL`).
- **Sprites** run-length encoded (RLE), four bits per pixel on a palette “bank”: bank 0 for the interface (the 16 EGA
  colors), bank 144 for the photos digitized in 16 greys (ships, helicopters, missiles, smoke, crew). Ships have five
  views, the *Nimitz* eight.
- 9-12-bit **LZW compression** with no reset code, for the larger images: the control rooms, the **bathymetric charts of
  the seven theaters** (`SURFA` … `SURFG`, sixteen depth levels), the desk and the end-of-mission postcards.
- The **EGA, CGA, Hercules and Tandy** versions had their own graphics modules.

## 2.3 Sound

- **The title music**, by Rob Hubbard, in three different arrangements inside the same `CALLS.EXE`:
  - **AdLib**: nine FM voices (OPL2), 177 seconds;
  - **Tandy/PCjr**: two square-wave voices, one noise voice and 4-bit samples, 155 seconds;
  - **Covox Speech Thing**: one sampled voice with five instruments, 78 seconds.

  In the remake all three play in the menu (Volume 1, §1.6): the AdLib through ymfm, which emulates the OPL2 chip; the
  Tandy and the Covox through the project's own emulators (`tools/re/tandy_musica.py` and `covox_musica.py`).
- **Six 4-bit samples** for the effects: the ping, two sets of screws, the torpedo, the explosion, the whale. They played
  on the PC speaker, on the Tandy or on the Covox, with a wait loop calibrated on the CPU speed measured at start-up.
  Every sound stopped the game until it was over. The remake's Classic plays them on the same events, but without
  stopping the game.
- **ANALYZE**, the sonar room's analyzer, resampled the screw and whale sounds at a rate that depended on the type of
  unit: that was the “signature” of each class. The analyzer's graph was a fixed signature too: six bars that spelled
  out the type number in binary.

## 2.4 The missions: a virtual machine

The missions are not data: every scene (`SCENE1A.TOK` and the other 21) is a **program** for a small virtual machine
inside `GAME.EXE`, with 118 instructions. The same program:

- creates the units and drives their behaviour: every unit has three scripts, on arrival, on target and on target lost,
  and reassigns them by itself, so every behaviour is a small state machine;
- even drives the **player's submarine**: a key becomes a command code, and the dispatcher writes the parameters (the
  engine order, the rudder angle) straight into the arguments of the first instruction of the handler written in the
  script;
- handles the **timers** (one tick every 2 seconds), the scene variables, randomness (a one-byte linear congruential
  generator), the shipboard messages and the outcome: message codes from 100 up are the end-of-mission pages.

The briefing and the texts are in the `SCENE*.LZA` files, compressed, with a small token language for the lines, the
colors and the mission's values.

The ten missions have variants for the 688 (A) and for the Alfa (B); the C scenes have both submarines at the head and
are probably the two-player modem game (Volume 2, chapter A3): 22 scenes in all. The “0” is the tenth.

## 2.5 How the sonar “heard”

The detection model, rebuilt instruction by instruction:

- **one observer per step**, nine steps a second, taking turns through the unit list; non-combatant ships do not
  observe;
- **only in the bow sector**: ±30° with the hull sonar, ±90° with the towed array. That is why almost every script puts
  the bow on the target's bearing;
- the **range** is the sum of three terms: the gain of the sector, the target's noise (which grows with its speed, and
  triples beyond flank) multiplied by the sensitivity of the sonar and by the observer's listening ability (which falls
  with its speed), and the acoustic events under way (pings, launches, explosions);
- **every thermal layer** between the two depths divides the gain by two and the noise by four;
- beyond 20 miles nothing is heard. A stopped Alfa heard a stopped 688 ahead of it out to about 17 miles; with a layer in
  between, 4.

Listening ability counts for more than the target's noise: whoever goes slow hears. It is the same lesson as the
Enhanced, with a much simpler model.

## 2.6 Time and scale

The authors chose not to use the real distances (chapter 1, §1.4). Motion in the game is **3.46 times** the real one: a
displayed knot is worth 0.048 game units per second instead of 0.014. Without that factor the mission times (the 15
minutes of TORPEX, the torpedo runs, the script timers) do not square with the distances. To stay faithful, the Enhanced
keeps that motion in the ten original missions, at both levels: laid on the real charts, they run 2 to 4.3 times faster
than real depending on the theater. The quick missions, the library missions and those from the editor run at real
speeds instead (Volume 2, chapter A2).

## 2.7 Copy protection

In the radio room, the SEND CODE command. The game picks one of the 89 questions at random: the name of a boat and a
fragment of a sentence. The player looks in the manual for the paragraph marked with that boat and types the first three
letters of the word that follows. The questions are in a file called `HELICOP.ENC`: a name chosen, it seems, to mislead
(interpretation). The project checked all 89 against a copy of the manual.

## 2.8 Leftovers

- `TARGETS.LZW`, a 41-page list of class names in teletype style, is loaded by no executable: the leftover of an earlier
  version.
- `DIALOG.CLS` holds the messages of a demo version.
- Two briefing paragraphs are truncated in the original; in the translation they are completed with the bare minimum.
