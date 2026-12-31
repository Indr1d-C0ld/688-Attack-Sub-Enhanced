#!/bin/bash
# Le istantanee della Radio dell’Alfa («Molnija») dal gioco vero: scatti.sh <cartella> [nome ...]
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; shift; mkdir -p "$D"; D=$(cd "$D" && pwd); VOLUTE=" $* "
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; s=$2; tr ';' '\n' <<< "$3" > "$D/$n.tasti"; shift 3
  [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
  while (( $(jobs -rp | wc -l) >= ${INSIEME:-4} )); do wait -n; done
  { nice "${B:-build-principale/melchior688}" --regola simulazione --seme 7 --stazione 2 --secondi "$s" --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" > "$D/$n.log" 2>&1
    "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')" || tail -3 "$D/$n.log"; } & }
[[ -n ${DATI:-} ]] && set_dati=(--dati "$DATI") || set_dati=()
SU='2 quota_periscopica;200 antenna;205 pulsante_2'   # a quota periscopica: l'albero e il filo
una quota 60 "2 pulsante_3" --missione SCENE5B "${set_dati[@]}"
una traffico 640 "$SU" --missione SCENE5B "${set_dati[@]}"
una trasmette 333 "$SU;330 radio_tipo_2;331 radio_guardia;331.8 radio_guardia" --missione SCENE8B "${set_dati[@]}"
una antenne 520 "$SU;500 antenna;505 radio_pagina_2" --missione SCENE2B "${set_dati[@]}"
una seduta 640 "$SU;630 pulsante_8" --missione SCENE7B "${set_dati[@]}"
una inglese 640 "$SU;630 radio_pagina_3" --missione SCENE3B "${set_dati[@]}" --lingua en
wait
