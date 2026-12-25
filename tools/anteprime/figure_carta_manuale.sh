#!/bin/bash
# Le figure della Carta del 688 nel manuale (volume 1, capitolo 5), dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_carta_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
NOMI="carta_688_mate quadro_fondale"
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
  case $n in
    # il bersaglio designato col mouse, le linee dei tracker, e il MATE portato con le frecce a 2 miglia e rotta 107: scarto 0,88 gradi
    carta_688_mate) { printf '20 pulsante_5\n30 pulsante_5\n200 clic:316,234\n560 mate\n'
                      awk 'BEGIN { for (i = 0; i < 48; i++) printf "%.2f %s\n", 562 + i * 0.23, i < 16 ? "giu" : "destra" }'; } > "$f.tasti"; s=600 ;;
    quadro_fondale) echo '100 quadro_fondale;101 pulsante_2;102 pulsante_4;103 telegrafo_avanti;104 telegrafo_avanti' | tr ';' '\n' > "$f.tasti"; s=400 ;;
  esac
  nice "$B" --lingua "$l" --regola simulazione --stazione 6 --seme 7 --missione SCENE1A --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png"
}
for l in it en; do for n in $NOMI; do una $l $n & done; done; wait
