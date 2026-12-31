#!/bin/bash
# Le istantanee della Manovra dell'Alfa («Boksit») dal gioco vero: scatti.sh <cartella> [nome ...]
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; shift; mkdir -p "$D"; D=$(cd "$D" && pwd); VOLUTE=" $* "
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; s=$2; tr ';' '\n' <<< "$3" > "$D/$n.tasti"; shift 3
  [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
  while (( $(jobs -rp | wc -l) >= 4 )); do wait -n; done
  { nice "${B:-build-principale/melchior688}" --regola simulazione --seme 7 --stazione 4 --secondi "$s" --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" > "$D/$n.log" 2>&1
    "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')" || tail -3 "$D/$n.log"; } & }
M="--missione SCENE5B"
PUNTI="1 stazione_navigazione;2 punto_di_rotta;3 clic:400,200;4 punto_di_rotta;5 clic:500,240;6 punto_di_rotta;7 clic:560,330;8 stazione_manovra"
una programma 400.4 "$PUNTI;10 pulsante_7;12 clic:492,107;300 boksit_tappa;301 manovra_pagina_0" $M
una casse 330 "2 pulsante_6;3 clic:492,107;280 tan;300 emersione_emergenza;303 manovra_pagina_2" $M
una leva 224 "2 pulsante_8;5 clic:492,107;10 manovra_pagina_1;220 clic:451,396 tieni;221 mouse:470,380 tieni;222 mouse:486,366 tieni;223 mouse:490,364 tieni" $M
una elica 260 "2 pulsante_9;3 clic:534,86;5 tan;10 manovra_pagina_3" $M
una inglese 400.4 "$PUNTI;10 pulsante_7;12 clic:492,107;300 boksit_tappa;301 manovra_pagina_0" $M --lingua en
wait
