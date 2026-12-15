# 13. Installation and the original game files

*Applies to both the Classic and the Enhanced. The mechanism: `docs/30_importatore_originale.md`.*

The game is distributed in two forms:

- the **base package**, which can be given to anyone: it contains the program, the project data, the manual and the
  translations, but **no Electronic Arts files**;
- the **private package**, for personal use, which already includes the files extracted from the 1989 game.

With the base package, on first launch the game extracts those files from **your copy** of *688 Attack Sub* (DOS
version, 1989). It does this only once, in a few seconds, and keeps them in your home folder, never in the package.

## 13.1 What you need

The DOS game folder (the one with `GAME.EXE`), or the zip that contains it. The game reads six files from it:

| File | What it takes from it |
|---|---|
| `GAME.EXE` | the original's font, the on-board texts in English (to link them to the translation), the class names |
| `CALLS.EXE` | the title music, in its three versions: AdLib, Tandy and Covox |
| `TITLE.PAK`, `TITLE.PAL` | the title screen |
| `DISK1.MLB` | the day and night palettes, the 22 missions (scripts and briefings) |
| `DISK2.MLB` | the main screen and the six sounds of the Classic |

The files are opened read-only: your 1989 copy stays as it is. What matters is the content, not the names, upper or
lower case. The folder can also sit inside another one (up to three levels deep). The tested version is the one with
the `GAME.EXE` dated June 12, 1989. The Amiga version uses different formats and does not work.

## 13.2 First launch

If the original files are missing, the game opens on the **ORIGINAL GAME FILES** screen:

1. it lists the copies it finds by itself: in your home folder (also in `Games`, `dosbox`, `.dosbox`, `Scaricati`,
   `Downloads`, `Documenti`) and on attached drives (`/media`, `/run/media`). You pick one by number or with the
   arrows and **Enter**;
2. **C** opens the system dialog to choose the folder;
3. **P** lets you type the path by hand (starting from your home folder), then **Enter**;
4. **R** repeats the search.

During the import a bar shows the current step; the music is the longest part. At the end, the report says how many
files are ready and which are not, and why. **Enter** takes you to the game.

From the command line, with no window:

```bash
./688.sh --importa "/percorso/della/cartella/688 attack sub"
```

It also accepts the zip. The report is printed on the terminal. With `--schermata importazione` the screen reopens so
you can import again, for example from another copy.

## 13.3 Where the files go

In `~/.local/share/melchior688/originale/` (if `XDG_DATA_HOME` is set, in `$XDG_DATA_HOME/melchior688/originale/`):

- `motore/` and `missioni/`: the extracted files, with the same structure as the package;
- `importazione.toml`: the report of the last import (date, source, recognized version, result file by file);
- `vista/`: the data folder the game reads. It is made of links to the package, with the extracted files mixed in.
  It is rebuilt at every launch, so the package can be moved or updated without importing again.

**They are for personal use only:** they must not be redistributed, just like the game they come from.

## 13.4 How the game checks the files

The package does not contain the original files, but it knows their fingerprint (SHA-256). Every extracted file is
compared with its fingerprint and is installed **only if it is identical** to the one the project uses. That is why
the Classic stays identical to 1989 even with the base package. The only exception is the Tandy title music: its
rebuilt filter can differ in rounding, so it is compared against a “signature” of the piece (length and intensity of
every tenth of a second).

The Italian translations of the briefings and of the on-board messages travel in the package linked to the English
text: if the text in your copy is different, the translation does not apply and that file is not installed.

## 13.5 If something is missing

| Missing | What happens |
|---|---|
| palettes, font, on-board messages, quick-mission kit (extracted from `SCENE1A` and `SCENE3B`) | the game does not start: it stays on the import screen, which tells you so |
| an original mission | that mission does not appear in the list |
| the title music | no 1989 music in the menu (FM and MT-32 remain) |
| one of the Classic's sounds | the Classic plays without its samples |
| the title screens | only the view of the original screens is missing (`--immagine TITLE`) |

A file whose fingerprint does not match is not installed, and the report says so. If you have a version of the game
that the report calls “unknown”, the fingerprints of the six files read are in `importazione.toml`: send them
to the project and that version can be added.
