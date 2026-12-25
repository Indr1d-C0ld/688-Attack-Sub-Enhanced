#!/bin/bash
# La schermata di prova a 960x540 (roadmap 40): compila i due strumenti sulle librerie della build di sviluppo.
# Uso: bozza_960.sh dati|disegno|tutto       (eseguibili in engine/build-principale/bozza_960/)
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); B=$R/engine/build-principale; O=$B/bozza_960; mkdir -p "$O"
D=$(readlink -f "$R/data/motore")
FL="-O2 -g -DNDEBUG -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-sign-conversion -DM688_DATI=\"$D\" -DTOML_ASSERT=(void)sizeof"
IN="-I$R/engine/app -I$R/engine/grafica/include -I$R/engine/nucleo/include -I$R/engine/missioni/include -isystem $R/engine/terzi/tomlplusplus"
A=$B/CMakeFiles/melchior688.dir/app
case "${1:-tutto}" in dati|tutto)
    rm -f "$O/libapp.a"; ar rcs "$O/libapp.a" $(ls "$A"/*.cpp.o | grep -v '/main.cpp.o')
    g++ $FL $IN "$R/engine/strumenti/bozza_960_dati.cpp" "$O/libapp.a" -L"$B" -lgrafica -lmissioni -lnucleo -llua54 -ldl -lpthread -o "$O/bozza_960_dati";; esac
case "${1:-tutto}" in disegno|tutto)
    g++ $FL $IN "$R/engine/strumenti/bozza_960.cpp" -L"$B" -lgrafica -lnucleo -lpthread -o "$O/bozza_960";; esac
