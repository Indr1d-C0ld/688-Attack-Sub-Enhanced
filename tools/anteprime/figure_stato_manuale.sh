#!/bin/bash
# Le figure della stazione Stato del 688 nel manuale (volume 1, capitolo 7), nel README e nella vetrina, dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_stato_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
NOMI="stato_688 squadre_688 stato_688_storico stato_688_notte"
if [ "${2:-}" = --copia ]; then
  for n in $NOMI; do
    cp "$D/it_$n.png" "$R/docs/manuale_enhanced/figure/$n.png"
    cp "$D/en_$n.png" "$R/docs/manuale_enhanced_en/figure/$n.png"
  done
  echo "figure copiate nei due manuali"; exit 0
fi
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
una() {   # una <lingua> <nome>
  l=$1; n=$2; f=$D/${l}_$n
  m="--missione SCENE1A --urto-giocatore 200,20,90"   # la carica di prova che scoppia vicino
  case $n in
    stato_688) k=""; s=60 ;;
    # le macchine in sgombero, il foglio delle squadre
    squadre_688) k="60 stato_porta_2;62 stato_pagina_1"; s=80 ;;
    # l'emersione d'emergenza: l'aria delle bombole cala, l'acqua sale piu' piano
    stato_688_storico) k="110 stato_emersione;111 stato_emersione;120 stato_pagina_4"; s=190.3 ;;
    stato_688_notte) k="60 stato_pagina_2"; s=90; m="$m --ora 22" ;;
  esac
  tr ';' '\n' <<< "$k" > "$f.tasti"
  nice "$B" --lingua "$l" --regola simulazione --stazione 3 --seme 7 $m --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png"
}
for l in ${LINGUE:-it en}; do for n in $NOMI; do una $l $n & done; wait; done
