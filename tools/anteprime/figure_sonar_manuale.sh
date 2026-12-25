#!/bin/bash
# Le sei figure del Sonar del 688 nel manuale (volume 1, capitolo 3), dal gioco vero: dal 24/12/2026 a 960x540.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali. Stesse scene, semi e
# tasti di sempre (tools/re/prove/figure_sonar/rifai_1911.sh, tools/pdf/schermate_en/sonar.sh): la partita non cambia.
# Uso: figure_sonar_manuale.sh CARTELLA [--copia]    B = eseguibile (predefinito engine/build-principale/melchior688); NOMI="..." = solo quelle
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd)
B=${B:-$R/engine/build-principale/melchior688}
K=$R/tools/re/prove/suite_acustica/sonda_figure/kit_vol1_c3
NOMI=${NOMI:-sonar_688 sonar_688_1989 sonar_analizzatore sonar_demon sonar_righe sonar_storia}
if [ "${2:-}" = --copia ]; then
  for n in $NOMI; do
    cp "$D/it/$n.png" "$R/docs/manuale_enhanced/figure/$n.png"
    cp "$D/en/$n.png" "$R/docs/manuale_enhanced_en/figure/$n.png"
  done
  echo "figure copiate nei due manuali"; exit 0
fi
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
export B D K R
una() {   # una <lingua> <nome>
  l=$1; n=$2; T=$D/$l/$n.tasti; mkdir -p "$D/$l"; : > "$T"
  tasti() { for r in "$@"; do echo "$r" >> "$T"; done; }
  case $n in
    sonar_688)          set -- --missione SCENE1A --secondi 200 --sonar moderno ;;
    sonar_688_1989)     set -- --missione SCENE1A --secondi 200 --sonar 1989 ;;
    sonar_analizzatore) tasti '100 pulsante_6' '248 pulsante_4'
                        set -- --cartella-missioni "$K/missioni" --missione KIT_DEMON --secondi 250 --sonar moderno --ordini "$K/bersaglio.ord" ;;
    sonar_demon)        tasti '100 pulsante_6' '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9'
                        set -- --cartella-missioni "$K/missioni" --missione KIT_DEMON --secondi 250 --sonar moderno --ordini "$K/bersaglio.ord" ;;
    sonar_righe)        tasti '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9' '240 pulsante_9'
                        set -- --missione SCENE2A --secondi 250 --sonar moderno ;;
    sonar_storia)       tasti '230 pulsante_9' '232 pulsante_9' '234 pulsante_9' '236 pulsante_9' '238 pulsante_9' '240 pulsante_9'
                        set -- --missione SCENE2A --secondi 250 --sonar moderno ;;
  esac
  [ -s "$T" ] && set -- "$@" --tasti-a-tempo "$T"
  nice -n 10 "$B" --lingua "$l" "$@" --regola simulazione --stazione 8 --istantanea "$D/$l/$n.bmp" > "$D/$l/$n.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]); i.save(sys.argv[2]); print(sys.argv[3], i.size)" "$D/$l/$n.bmp" "$D/$l/$n.png" "$l/$n"
}
export -f una
for l in it en; do for n in $NOMI; do echo "$l $n"; done; done | xargs -P 3 -L 1 bash -c 'una "$0" "$1"'
