#!/bin/bash
# Disegna la bozza da un file di dati e la converte in PNG (stessi 256 colori). Uso: bozza_960_vedi.sh DATI.bin USCITA.png
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp --suffix=.bmp)
"$R/engine/build-principale/bozza_960/bozza_960" "$1" "$T"
"$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$T" "$2"; rm -f "$T"
