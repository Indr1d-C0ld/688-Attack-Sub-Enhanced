#!/bin/bash
# Le istantanee del Periscopio dell'Alfa dal gioco vero: scatti.sh <cartella> [nome ...]   (la missione e' T8, coi fanali da vicino, con l'Alfa)
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; shift; mkdir -p "$D"; D=$(cd "$D" && pwd); VOLUTE=" $* "
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; s=$2; tr ';' '\n' <<< "$3" > "$D/$n.tasti"; shift 3
  [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
  while (( $(jobs -rp | wc -l) >= 4 )); do wait -n; done
  { nice "${B:-build-principale/melchior688}" --regola simulazione --seme 7 --stazione 5 --secondi "$s" --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" > "$D/$n.log" 2>&1
    "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')" || tail -3 "$D/$n.log"; } & }
M="--cartella-missioni $R/tools/re/prove/signal/missioni --missione PROVA_SIGNAL --periscopio-su 5"
SCELTA='60 bersaglio;60 zona_avanti;60 conferma'
una nave 64 "2 quota_periscopica;20 pulsante_2;40 pulsante_3;45 peri_pagina_1;$SCELTA" $M --ora 10
una telemetro 70 "2 quota_periscopica;20 pulsante_2;40 pulsante_3;$SCELTA;66 stadimetro;67 mouse:645,428 rotella:${GIRI:-27}" $M --ora 10
una libretto 60 "2 quota_periscopica;20 pulsante_2;40 pulsante_3;45 libretto;46 zona_avanti;47 zona_avanti" $M --ora 10
una notte 60 "2 quota_periscopica;20 pulsante_2;40 pulsante_3;42 pulsante_4;45 peri_pagina_3" $M --ora 22
una tv 60 "2 quota_periscopica;20 pulsante_2;42 pulsante_4;43 pulsante_4;45 peri_pagina_2" $M --ora 10
una vela 60 "2 quota_periscopica;40 pulsante_7" $M --ora 10
una costa 90 "2 quota_periscopica;60 periscopio;80 pulsante_4" --missione SCENE5B --periscopio-su 2
una inglese 64 "2 quota_periscopica;20 pulsante_2;40 pulsante_3;45 peri_pagina_1;$SCELTA" $M --ora 10 --lingua en
una ghiaccio 60 "50 pulsante_7" --cartella-missioni "$R/data/missioni/libreria" --missione LIB_I06_PONTE_DI_EKATERINA
wait
