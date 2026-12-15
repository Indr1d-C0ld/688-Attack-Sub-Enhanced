#!/bin/bash
# Le schermate del gioco in una lingua, senza finestra, per controllare gli spazi a 640x480 (traduzione inglese,
# docs/traduzione_en/convenzioni.md §5): le stazioni del Classico e dell'Enhanced e le schermate del menu e della
# carriera, in PNG. Uso: schermate.sh [it|en] [cartella] [binario]. Predefiniti: en, la cartella schermate_<lingua> nello
# scratch indicato da $CARTELLA o in engine/build_en/schermate_<lingua>, il binario di engine/build_en.
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
L=${1:-en}
D=${2:-${CARTELLA:-$R/engine/build_en}/schermate_$L}
B=${3:-$R/engine/build_en/melchior688}
mkdir -p "$D"
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
cd "$R/engine" || exit 1
foto() { n=$1; shift; "$B" --lingua "$L" "$@" --istantanea "$D/$n.bmp" > "$D/$n.log" 2>&1 || echo "$n: uscita $?"; }
for s in 2 3 4 6 7 8 9; do
    foto classico_f$s --missione SCENE1A --secondi 120 --stazione $s
    foto enhanced_f$s --missione SCENE1A --regola simulazione --secondi 120 --stazione $s --traffico no
done
foto alfa_classico_f4 --missione SCENE3B --secondi 60 --stazione 4
foto alfa_enhanced_f8 --missione SCENE3B --regola simulazione --secondi 60 --stazione 8 --traffico no
for x in scelta albo bacheca fascicolo museo regolazioni siluri statistiche editor; do
    foto schermata_$x --missione SCENE1A --schermata $x
done
foto schermata_esito --missione SCENE1A --secondi 60 --schermata esito
foto schermata_debriefing --missione SCENE1A --regola simulazione --secondi 300 --schermata debriefing --traffico no
foto schermata_briefing --missione SCENE1A --regola simulazione --schermata briefing
"$R/tools/venv/bin/python" -I - "$D" <<'PY'
import pathlib, sys
from PIL import Image
d = pathlib.Path(sys.argv[1])
for b in sorted(d.glob('*.bmp')):
    Image.open(b).save(b.with_suffix('.png'))
    b.unlink()
print(f'{len(list(d.glob("*.png")))} schermate in {d}')
PY
