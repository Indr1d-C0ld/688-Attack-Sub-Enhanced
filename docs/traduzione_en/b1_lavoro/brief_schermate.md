# B1 brief: the manual's game screenshots, redone in English

Project: remake of *688 Attack Sub*, working copy `/media/randolph/Data/Claude/melchior-688-en` (never touch
`/media/randolph/Data/Claude/melchior-688`). The Enhanced manual has screenshots of the game with the Italian UI in
`docs/manuale_enhanced/figure/<name>.png`. The game now speaks English with `--lingua en`. Your job: for each figure of
your group, reproduce **the same scene** with the English UI and save it as
`docs/manuale_enhanced_en/figure/<name>.png` (same name, same pixel size as the Italian one, PNG).

## The engine

- Binary: `engine/build_en/melchior688` (session A builds it: **never** build anything yourself, never run cmake/make).
- Always run it from `engine/`: `cd /media/randolph/Data/Claude/melchior-688-en/engine && nice -n 19 build_en/melchior688 --lingua en …`
- One engine at a time in your session; each run takes seconds to a minute.
- Isolate player data: every command must be prefixed with
  `XDG_DATA_HOME=<your xdg>/data XDG_CONFIG_HOME=<your xdg>/config` (your xdg folder is given in your task; it holds a
  copy of the player's roster, statistics and preferences). Never use or modify `~/.local/share/melchior688` or
  `~/.config/melchior688` directly.
- Options (see `engine/app/main.cpp`, function that parses arguments, and `--help`): `--missione ID`, `--cartella-missioni DIR`,
  `--regola simulazione|classica`, `--secondi N` (simulated seconds before the snapshot), `--ora H`, `--data`,
  `--stazione N` (2-9, the F-key station), `--istantanea FILE.bmp` (headless snapshot, then exit), `--schermata NAME`
  (albo, fascicolo, bacheca, briefing, debriefing, debriefing_fallito, debriefing_riuscito, editor, replay, scelta,
  statistiche, rapida, serie, serie_sandbox, museo, importazione), `--evento K`, `--pagina`, `--tasti-a-tempo FILE`
  (lines `<second> <command>`, e.g. `1 stazione_centrale`, `100 pulsante_6`), `--ordini FILE`, `--grafica-pixellab`,
  `--sonar moderno|1989`, `--traffico no`, `--seme N`, `--sandbox`, `--meteo`, `--periscopio-su`, `--mate`, `--verita`,
  `--carta`, `--onde`, `--vento`, `--visibilita` … Read the code for what a flag takes.
- Convert: `../tools/venv/bin/python -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" in.bmp out.png`.
- Scratch files only in your scratch folder (given in your task).

## How to reproduce a figure

1. Look at the Italian figure (Read the PNG) and read its caption and the surrounding text in
   `docs/manuale_enhanced/1_uso/*.md` (and the English in `docs/manuale_enhanced_en/1_uso/*.md`; grep the file name).
   The status bar usually shows the mission, the station and the game time; the caption says what must be visible.
2. Find the recipe: known scripts are `tools/re/prove/figure_sonar/rifai_1911.sh` (sonar; it points to the old path
   `/home/randolph/Claude/melchior-688`: use the working copy instead) and `tools/pixellab_gioco/istantanee.sh` (control
   room day/night, roster, service record; its test roster is made by `tools/pixellab_gioco/albo_prova.py`: write your
   own copy of that roster into your xdg data folder, do not run it in place). Otherwise build the command from the
   bar and the caption: mission, station, seconds, keys/orders.
3. Shoot with `--lingua en`, convert, then **look at the whole image**: everything the caption describes must be there;
   **no Italian text left anywhere**; **no unit on dry land**; nothing cut off or overflowing. Compare with the Italian
   side by side. Iterate until it matches (same scene, same state; exact pixels need not match).
4. Write the final command(s) in `tools/pdf/schermate_en/<group>.sh` (a bash script that remakes all your figures from
   scratch into `docs/manuale_enhanced_en/figure/`, using `$XDG` variables at the top), so they can be redone later.

If an Italian string remains in the English game (missing catalog entry), or a label is cut, do not patch the game:
list it in your report (screen, exact Italian text) — session A fixes the catalog. If the scene can no longer be
reproduced (the game changed), take the closest equivalent and say what differs, so the caption can be adjusted.

Write only: your PNGs in `docs/manuale_enhanced_en/figure/`, your script in `tools/pdf/schermate_en/`, files in your
scratch folder. No git, no downloads, no sudo, never `pkill`/`pgrep -f`.

## Report (short)

A table: figure | done / partial / not done | how it was made (one line) | differences from the Italian figure |
Italian strings left in the game. Then anything the manual caption should change.
