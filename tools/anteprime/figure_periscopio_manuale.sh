#!/bin/bash
# La figura del Periscopio del 688 nel manuale (volume 1, capitolo 4), nel README e nella vetrina, dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_periscopio_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
NOMI="periscopio_688 periscopio_688_libretto periscopio_688_stadimetro periscopio_688_notte periscopio_688_costa"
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
  m="--cartella-missioni $R/data/missioni/prove --missione PROVA_T8_FANALI --periscopio-su 5 --ora 10"   # il Kara a un miglio, nello Stretto
  case $n in
    periscopio_688) k='2 quota_periscopica;20 pulsante_2;40 pulsante_3;45 peri_pagina_1;60 bersaglio;60 zona_avanti;60 zona_avanti;60 conferma'; s=64 ;;
    # il Type 18 in televisione, il libretto alla tavola del Kara
    periscopio_688_libretto) k='2 quota_periscopica;5 pulsante_1;20 pulsante_2;40 pulsante_3;42 pulsante_4;43 pulsante_4;44 pulsante_5;45 libretto;46 zona_avanti;47 zona_avanti'; s=60 ;;
    # bersaglio designato e identificato: 35 m sul quadrante; poi la copia fantasma sulla testa d'albero
    periscopio_688_stadimetro) k='2 quota_periscopica;20 pulsante_2;40 pulsante_3;60 bersaglio;60 zona_avanti;60 zona_avanti;60 conferma;61 libretto;62 zona_avanti;63 zona_avanti;64 conferma;65 libretto;66 stadimetro;67 mouse:814,223 rotella:16;68 mouse:814,223 rotella:17'; s=70 ;;
    periscopio_688_notte) k='2 quota_periscopica;20 pulsante_2;40 pulsante_3;45 peri_pagina_1'; s=60; m="${m% *} 22" ;;
    periscopio_688_costa) k='2 quota_periscopica;60 periscopio'; s=90; m="--missione SCENE1B --periscopio-su 2" ;;
  esac
  tr ';' '\n' <<< "$k" > "$f.tasti"
  nice "$B" --lingua "$l" --regola simulazione --stazione 5 --seme 7 $m --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png"
}
for l in it en; do for n in $NOMI; do una $l $n & done; wait; done
