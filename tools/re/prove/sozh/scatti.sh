#!/bin/bash
# Le istantanee della Carta dell'Alfa: scatti.sh <cartella>   (contatti, nave col righello, mate, fondale, foglio bianco, inglese)
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; mkdir -p "$D"; D=$(cd "$D" && pwd)
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; tasti=$2; shift 2; printf '%b' "$tasti" > "$D/$n.tasti"
  ./build-principale/melchior688 --missione "${MISSIONE:-SCENE5B}" --regola simulazione --secondi 600 --seme 7 --stazione 6 --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" 2>&1 | grep impronta
  "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')"; }
una contatti '300 pulsante_3\n' & una righello '590 pulsante_4\n' & una mate '590 mate\n' &
wait
una fondale '590 quadro_fondale\n' & una bianco '590 sfondo\n591 sfondo\n592 carta_pagina_2\n' & una inglese '300 pulsante_3\n592 carta_pagina_3\n' --lingua en &
wait
