#!/bin/bash
# Le istantanee dello Stato dell'Alfa («Ritm») dal gioco vero: scatti.sh <cartella> [nome ...]      B = eseguibile, DATI = cartella dei dati, URTO = carica,distanza,angolo
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; shift; mkdir -p "$D"; D=$(cd "$D" && pwd); VOLUTE=" $* "
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; s=$2; [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
  tr ';' '\n' <<< "$3" > "$D/$n.tasti"; shift 3
  while (( $(jobs -rp | wc -l) >= ${INSIEME:-2} )); do wait -n; done
  { nice "${B:-build-principale/melchior688}" --regola simulazione --seme 7 --stazione 3 --secondi "$s" --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" ${DATI:+--dati "$DATI"} > "$D/$n.log" 2>&1
    "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')" || tail -3 "$D/$n.log"; } & }
U="--urto-giocatore ${URTO:-200,20,90}"
una integro 20 "2 stato_canale_3" --missione SCENE5B
una colpito 60 "" --missione SCENE5B $U
una squadre 90 "50 stato_pagina_1" --missione SCENE5B $U
una scafo 150 "100 stato_pagina_2;110 stato_canale_4" --missione SCENE2B $U
una impianti 120 "100 stato_pagina_3;105 stato_impianto_8" --missione SCENE5B $U
una storico 600 "100 stato_pagina_4" --missione SCENE5B $U
una sgombero 85 "60 stato_porta_4" --missione SCENE5B $U
una isolato 160 "60 stato_porta_4;65 pulsante_1;70 stato_pagina_2" --missione SCENE5B $U
una emersione 80 "60 emersione_emergenza" --missione SCENE5B $U
una inglese 90 "50 stato_pagina_1" --missione SCENE5B $U --lingua en
una registro 90 "80 registro_messaggi" --missione SCENE5B $U
una incendio 45 "20 stato_porta_5" --missione SCENE5B --cartella-missioni "${MISSIONI:-$R/tools/re/prove/ritm/missioni}"
wait
