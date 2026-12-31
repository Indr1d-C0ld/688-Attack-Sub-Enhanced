#!/bin/bash
# Le figure delle sei stazioni dell'Alfa nel manuale (volume 1, capitoli 2, 3, 4, 5 e 7), dal gioco vero a 960x540, nelle due lingue.
# Scrive in una cartella da guardare; con --copia, dopo averle guardate, le mette nei due manuali.
# Uso: figure_alfa_manuale.sh CARTELLA [--copia | nome ...]    B = eseguibile (predefinito engine/build-principale/melchior688), INSIEME = quante alla volta
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
D=$(mkdir -p "${1:?cartella}" && cd "$1" && pwd); shift
B=${B:-$R/engine/build-principale/melchior688}
NOMI="sonar_alfa sonar_alfa_1989 carta_alfa periscopio_alfa periscopio_alfa_ghiaccio manovra_alfa manovra_alfa_casse radio_alfa radio_alfa_antenne stato_alfa stato_alfa_incendio squadre_alfa"
if [ "${1:-}" = --copia ]; then
  for n in $NOMI; do
    cp "$D/it_$n.png" "$R/docs/manuale_enhanced/figure/$n.png" && cp "$D/en_$n.png" "$R/docs/manuale_enhanced_en/figure/$n.png" || exit 1
  done
  echo "figure copiate nei due manuali"; exit 0
fi
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
SIGNAL="--cartella-missioni $R/tools/re/prove/signal/missioni --missione PROVA_SIGNAL --periscopio-su 5 --ora 10"
URTO="--missione SCENE5B --urto-giocatore 200,20,90"   # la carica di prova che scoppia vicino
SU="2 quota_periscopica;200 antenna;205 pulsante_2"    # a quota periscopica: l'albero e il filo
PUNTI="1 stazione_navigazione;2 punto_di_rotta;3 clic:400,200;4 punto_di_rotta;5 clic:500,240;6 punto_di_rotta;7 clic:560,330;8 stazione_manovra"
una() {   # una <lingua> <nome>
  local l=$1 n=$2 f=$D/${1}_$2 k="" s m staz
  case $n in
    sonar_alfa) staz=8; s=600; k="300 pulsante_6"; m="--missione SCENE5B" ;;
    sonar_alfa_1989) staz=8; s=600; k="300 pulsante_6"; m="--missione SCENE5B --sonar 1989" ;;
    carta_alfa) staz=6; s=600; k="300 pulsante_3"; m="--missione SCENE5B" ;;
    periscopio_alfa) staz=5; s=70; k="2 quota_periscopica;20 pulsante_2;40 pulsante_3;60 bersaglio;60 zona_avanti;60 conferma;66 stadimetro;67 mouse:645,428 rotella:27"; m=$SIGNAL ;;
    periscopio_alfa_ghiaccio) staz=5; s=60; k="50 pulsante_7"; m="--cartella-missioni $R/data/missioni/libreria --missione LIB_I06_PONTE_DI_EKATERINA" ;;
    manovra_alfa) staz=4; s=400.4; k="$PUNTI;10 pulsante_7;12 clic:492,107;300 boksit_tappa;301 manovra_pagina_0"; m="--missione SCENE5B" ;;
    manovra_alfa_casse) staz=4; s=330; k="2 pulsante_6;3 clic:492,107;280 tan;300 emersione_emergenza;303 manovra_pagina_2"; m="--missione SCENE5B" ;;
    radio_alfa) staz=2; s=333; k="$SU;330 radio_tipo_2;331 radio_guardia;331.8 radio_guardia"; m="--missione SCENE8B" ;;
    radio_alfa_antenne) staz=2; s=520; k="$SU;500 antenna;505 radio_pagina_2"; m="--missione SCENE2B" ;;
    stato_alfa) staz=3; s=60; m=$URTO ;;
    stato_alfa_incendio) staz=3; s=45; k="20 stato_porta_5"; m="--cartella-missioni $R/tools/re/prove/ritm/missioni --missione SCENE5B" ;;
    squadre_alfa) staz=3; s=80; k="60 stato_porta_4;62 stato_pagina_1"; m=$URTO ;;
  esac
  tr ';' '\n' <<< "$k" > "$f.tasti"
  nice "$B" --lingua "$l" --regola simulazione --stazione $staz --seme 7 $m --secondi $s --tasti-a-tempo "$f.tasti" --istantanea "$f.bmp" > "$f.log" 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; i = Image.open(sys.argv[1]).convert('RGB'); i.save(sys.argv[2]); print(sys.argv[2], i.size)" "$f.bmp" "$f.png" || tail -3 "$f.log"
}
[ $# -gt 0 ] && NOMI="$*"
for l in ${LINGUE:-it en}; do for n in $NOMI; do while (( $(jobs -rp | wc -l) >= ${INSIEME:-4} )); do wait -n; done; una $l $n & done; done; wait
