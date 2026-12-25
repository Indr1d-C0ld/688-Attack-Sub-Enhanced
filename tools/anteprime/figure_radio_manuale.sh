#!/bin/bash
# Le figure della sala radio del 688 nel manuale (volume 1, capitolo 4), nel README e nella vetrina, dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_radio_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
NOMI="radio_688 radio_688_trasmette radio_688_antenne radio_688_notte"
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
  su='2 quota_periscopica;200 antenna;205 pulsante_2'   # a quota periscopica: l'albero e il filo
  case $n in
    # il FLASH sull'Oscar, i radar delle Perry del convoglio, i contatti del SOSUS nel terminale
    radio_688) k="$su;700 radio_pagina_3"; s=1190; m="--missione SCENE9A --ora 11" ;;
    # la guardia aperta, il pulsante premuto: un rapporto di situazione al satellite
    radio_688_trasmette) k="$su;330 radio_tipo_2;331 radio_guardia;331.8 radio_guardia"; s=333; m="--missione SCENE4A" ;;
    # gli alberi appena calati: il filo riceve ancora, l'ESM no
    radio_688_antenne) k="$su;500 antenna;505 radio_pagina_2"; s=520; m="--missione SCENE4A" ;;
    # prima dell'alba, in rosso: il FLASH sull'Oscar
    radio_688_notte) k="$su"; s=640; m="--missione SCENE9A" ;;
  esac
  tr ';' '\n' <<< "$k" > "$f.tasti"
  nice "$B" --lingua "$l" --regola simulazione --stazione 2 --seme 7 $m --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png"
}
for l in ${LINGUE:-it en}; do for n in $NOMI; do una $l $n & done; wait; done
