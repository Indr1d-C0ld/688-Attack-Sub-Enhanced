#!/bin/bash
# Gli sfondi delle consolle a 960x540 (roadmap 40) in data/motore/consolle. Serve la build di sviluppo (libgrafica, libnucleo).
# Uso: consolle_960.sh [-o cartella di uscita] [sonar|carta|periscopio|manovra|radio|stato|sonar_alfa|carta_alfa|periscopio_alfa|manovra_alfa|radio_alfa|stato_alfa ...]      (senza nomi, tutte)
#      consolle_960.sh --prova cartella carta                          (solo gli sfondi a colori pieni, in fretta)
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); B=$R/engine/build-principale; D=$(readlink -f "$R/data/motore"); O=$D/consolle; PROVA=
while [[ ${1:-} == -* ]]; do case $1 in -o) O=$2;; --prova) PROVA=--prova; O=$2;; *) echo "opzione sconosciuta: $1"; exit 2;; esac; shift 2; done
mkdir -p "$O" "$B/bozza_960"; O=$(cd "$O" && pwd)
una() {   # sonar -> consolle_sonar_688, sonar_alfa -> consolle_sonar_alfa
    local n=$1; [[ $n == *_alfa ]] || n=${n}_688
    g++ -O2 -DNDEBUG -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-sign-conversion -DM688_DATI="\"$D\"" -I"$R/engine/app" \
        -I"$R/engine/grafica/include" -I"$R/engine/nucleo/include" "$R/engine/strumenti/consolle_$n.cpp" -L"$B" -lgrafica -lnucleo -lpthread -o "$B/bozza_960/consolle_$n"
    nice "$B/bozza_960/consolle_$n" $PROVA "$O"
}
[[ $# -gt 0 ]] || set -- sonar carta periscopio manovra radio stato sonar_alfa carta_alfa periscopio_alfa manovra_alfa radio_alfa stato_alfa
P=(); for n in "$@"; do una "$n" & P+=($!); done
for p in "${P[@]}"; do wait "$p"; done
ls -l "$O"
