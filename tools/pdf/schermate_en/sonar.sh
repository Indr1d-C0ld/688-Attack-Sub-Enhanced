#!/bin/bash
# B1: the eight sonar figures of the English manual (1_uso/03_sonar.md), remade with the English UI (--lingua en).
# Same recipe as tools/re/prove/figure_sonar/rifai_1911.sh, on the working copy. Traffic on, seed 1 (default).
# Keys: 9 advances the cursor mode (5 times lines, 6 times history), 4 opens the analyzer page, 6 beam on tracker.
# Usage: sonar.sh   (XDG, SCRATCH and BIN can be overridden from the environment)
R=$(cd "$(dirname "$0")/../../.." && pwd)
XDG=${XDG:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/xdg_g1}
SCRATCH=${SCRATCH:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/scatti_g1}
BIN=${BIN:-$R/engine/build-principale/melchior688}
OUT=$R/docs/manuale_enhanced_en/figure
K=$R/tools/re/prove/suite_acustica/sonda_figure/kit_vol1_c3
mkdir -p "$SCRATCH" "$OUT"
export XDG_DATA_HOME=$XDG/data XDG_CONFIG_HOME=$XDG/config
cd "$R/engine" || exit 1
tasti() { f=$SCRATCH/$1.tasti; shift; : > "$f"; for r in "$@"; do echo "$r" >> "$f"; done; echo "$f"; }
foto() {
  n=$1; shift
  nice -n 19 "$BIN" --lingua en "$@" --regola simulazione --stazione 8 --istantanea "$SCRATCH/$n.bmp" > "$SCRATCH/$n.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$SCRATCH/$n.bmp" "$OUT/$n.png" && echo "$n ok"
}
foto sonar_688 --missione SCENE1A --secondi 200 --sonar moderno
foto sonar_688_1989 --missione SCENE1A --secondi 200 --sonar 1989
# analyzer and DEMON: the Perry of the test scene, target designated, beam on the tracker (6)
foto sonar_analizzatore --cartella-missioni "$K/missioni" --missione KIT_DEMON --secondi 250 --sonar moderno --ordini "$K/bersaglio.ord" \
  --tasti-a-tempo "$(tasti analizzatore '100 pulsante_6' '248 pulsante_4')"
# a name: beam on designated merchant 3 of SCENE2B, from the Alfa, no traffic
printf "1 designa_bersaglio 0 0 3\n" > "$SCRATCH/b3.ord"
foto sonar_analizzatore_nome --missione SCENE2B --secondi 299 --sonar moderno --traffico no --ordini "$SCRATCH/b3.ord" \
  --tasti-a-tempo "$(tasti analizzatore_nome '297 pulsante_4')"
foto sonar_demon --cartella-missioni "$K/missioni" --missione KIT_DEMON --secondi 250 --sonar moderno --ordini "$K/bersaglio.ord" \
  --tasti-a-tempo "$(tasti demon '100 pulsante_6' '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9')"
foto sonar_righe --missione SCENE2A --secondi 250 --sonar moderno \
  --tasti-a-tempo "$(tasti righe '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9' '240 pulsante_9')"
foto sonar_storia --missione SCENE2A --secondi 250 --sonar moderno \
  --tasti-a-tempo "$(tasti storia '230 pulsante_9' '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9' '240 pulsante_9')"
foto sonar_alfa --missione SCENE2B --secondi 299 --sonar moderno
echo done
