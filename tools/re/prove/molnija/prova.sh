#!/bin/bash
# compila il generatore della Radio dell'Alfa e ne mostra gli sfondi ingranditi:   prova.sh <cartella> [con]   (con: scrive anche il .con)
set -e
R=$(cd "$(dirname "$0")/../../../.." && pwd); S=$1; B=$R/engine/build-principale; mkdir -p "$S"
g++ -O2 -std=c++20 -Wall -Wextra -Wshadow -DM688_DATI="\"$R/data/motore\"" -I"$R/engine/app" -I"$R/engine/grafica/include" -I"$R/engine/nucleo/include" "$R/engine/strumenti/consolle_radio_alfa.cpp" -L"$B" -lgrafica -lnucleo -lpthread -o "$S/gen"
"$S/gen" --prova "$S"
[[ ${2:-} != con ]] || "$S/gen" "$S"
"$R/tools/venv/bin/python" -I -c "import sys
from PIL import Image
for n in ('spento','acceso'): Image.open(f'{sys.argv[1]}/radio_{n}.ppm').resize((1920,1080),0).save(f'{sys.argv[1]}/radio_{n}.png')" "$S"
