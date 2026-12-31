#!/bin/bash
# L'anteprima della stazione con uno stato inventato: finta.sh <cartella> [modo ...]   (vuoto, emergenza, con «_en» in inglese)
R=$(cd "$(dirname "$0")/../../../.." && pwd); E=$R/engine; D=$1; shift; mkdir -p "$D"; cd "$D" || exit 1
F="-DM688_DATI=\"$R/data/motore\" -I$E/app -I$E/piattaforma/include -I$E/grafica/include -I$E/nucleo/include -I$E/missioni/include -isystem $E/terzi/tomlplusplus -O2 -std=c++20 -Wall -Wextra -Wshadow"
for f in $E/app/{manovra_larga,manovra_larga_alfa,consolle_larga,larga_comune}.cpp $R/tools/re/prove/boksit/finta.cpp; do o=$(basename "$f" .cpp).o; [[ $o -nt $f && $o -nt $E/app/manovra_alfa_posti.hpp && $o -nt $E/app/manovra_larga.hpp ]] || g++ $F -c "$f" -o "$o" & done; wait
g++ *.o -L"$E/build-principale" -lgrafica -lnucleo -lpthread -o finta || exit 1
for m in "${@:-governo}"; do a=${m%_en}; ./finta "$m.ppm" ${a/governo/} $([[ $m == *_en ]] && echo en); "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$m.ppm').resize((1920,1080),0).save('$m.png')"; done
