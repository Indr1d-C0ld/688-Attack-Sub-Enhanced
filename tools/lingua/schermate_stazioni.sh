#!/bin/bash
# Le schermate delle stazioni di bordo dell'Enhanced (engine/app/interfaccia.cpp) in una lingua, senza finestra, per
# controllare che le scritte stiano negli spazi e che non resti italiano. 688 (SCENE1A) e Alfa (SCENE2B), stazioni
# F2-F9, con le pagine che si aprono coi tasti (danni, punto nave, MATE, fondale, registro, libretto, schiera).
# Scritto il 14/12/2026 (traduzione inglese, interfaccia.cpp). Uso:
#   tools/lingua/schermate_stazioni.sh <melchior688> <cartella d'uscita> [it|en]
B=$(realpath "${1:?binario}")
D=${2:?cartella}
L=${3:-en}
R=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "$D"
D=$(cd "$D" && pwd)
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
cd "$R/engine" || exit 1
tasti() { f=$D/$1.tasti; shift; : > "$f"; for r in "$@"; do echo "$r" >> "$f"; done; echo "$f"; }
foto() {
  n=$1; shift
  nice -n 19 "$B" --lingua "$L" --regola simulazione "$@" --istantanea "$D/$n.bmp" > "$D/$n.log" 2>&1 || echo "$n: uscita $?"
}
M=SCENE1A
A=SCENE2B
for p in 688 alfa; do
  [[ $p == 688 ]] && X=$M || X=$A
  foto ${p}_f2_radio --missione $X --secondi 60 --stazione 2 --tasti-a-tempo "$(tasti ${p}_radio '5 antenna')"
  foto ${p}_f3_stato --missione $X --secondi 30 --stazione 3
  foto ${p}_f3_danni --missione $X --secondi 40 --stazione 3 --urto-giocatore 400,15,90
  foto ${p}_f4_manovra --missione $X --secondi 90 --stazione 4 --tasti-a-tempo "$(tasti ${p}_manovra '5 quadro_fondale' '8 quadro_fondale')"
  foto ${p}_f5_periscopio --missione $X --secondi 40 --stazione 5 --tasti-a-tempo "$(tasti ${p}_peri '2 periscopio' '20 libretto')"
  foto ${p}_f6_carta --missione $X --secondi 60 --stazione 6 --navigazione realistica --tasti-a-tempo "$(tasti ${p}_carta '50 punto_nave')"
  foto ${p}_f6_mate --missione $X --secondi 300 --stazione 6 --mate
  foto ${p}_f6_fondale --missione $X --secondi 60 --stazione 6 --tasti-a-tempo "$(tasti ${p}_fondale '5 quadro_fondale')"
  foto ${p}_f7_ripetitore --missione $X --secondi 60 --stazione 7
  foto ${p}_f7_armi --missione $X --secondi 60 --stazione 7 --tasti-a-tempo "$(tasti ${p}_armi '2 periscopio')"
  foto ${p}_f8_sonar --missione $X --secondi 120 --stazione 8 --tasti-a-tempo "$(tasti ${p}_sonar '5 pulsante_3')"
  foto ${p}_f9_centrale --missione $X --secondi 60 --stazione 9 --tasti-a-tempo "$(tasti ${p}_centrale '50 registro_messaggi')"
done
"$R/tools/venv/bin/python3" -I - "$D" <<'P'
import glob, sys
from PIL import Image
for f in glob.glob(sys.argv[1] + "/*.bmp"):
    Image.open(f).save(f[:-4] + ".png")
P
ls "$D"/*.png | wc -l
