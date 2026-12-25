#!/bin/bash
# Le figure della Manovra del 688 nel manuale (volume 1, capitolo 2), nel README e nella vetrina, dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_manovra_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
NOMI="manovra_688 manovra_688_emergenza manovra_688_notte manovra_688_ordini"
if [ "${2:-}" = --copia ]; then
  for n in $NOMI; do
    cp "$D/it_$n.png" "$R/docs/manuale_enhanced/figure/$n.png"
    cp "$D/en_$n.png" "$R/docs/manuale_enhanced_en/figure/$n.png"
  done
  echo "figure copiate nei due manuali"; exit 0
fi
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
una() {   # una <lingua> <nome>
  l=$1; n=$2; f=$D/${l}_$n; m="--missione SCENE5A --ora 11"
  via='1 pulsante_7;2 clic:619,62'                     # avanti standard; 250 m toccati sul quadrante della quota
  case $n in
    # si scende accostando a dritta con 15 gradi di barra, un'occhiata al fondo con lo scandaglio
    manovra_688) k="$via;150 timone_dritta;151 timone_dritta;152 timone_dritta;160 manovra_scandaglio"; s=176 ;;
    # l'aria nelle casse: le leve tirate, la prua in su, il foglio delle casse
    manovra_688_emergenza) k="$via;150 manovra_pagina_2;190 emersione_emergenza"; s=226 ;;
    # di notte, in rosso: chi accelera cavita
    manovra_688_notte) k="1 pulsante_6;2 clic:577,72;140 manovra_pagina_3;141 timone_sinistra;142 timone_sinistra;180 pulsante_8"; s=200; m="--missione SCENE5A --ora 22" ;;
    # una rotta ordinata sulla bussola, il foglio degli ordini
    manovra_688_ordini) k="$via;150 clic:520,110;151 manovra_pagina_1;152 mouse:838,266"; s=186 ;;
  esac
  tr ';' '\n' <<< "$k" > "$f.tasti"
  nice "$B" --lingua "$l" --regola simulazione --stazione 4 --seme 7 $m --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png"
}
for l in ${LINGUE:-it en}; do for n in $NOMI; do una $l $n & done; wait; done
