#!/bin/bash
# Istantanee del quadro del controllo danni a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: stato_960.sh CARTELLA [nome ...]   (senza nomi, tutte)      B = eseguibile (predefinito engine/build-principale/melchior688)
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); O=$(mkdir -p "$1" && cd "$1" && pwd); shift; B=${B:-$R/engine/build-principale/melchior688}
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
VOLUTE=" $* "
scatta() {   # nome missione secondi «tasti a tempo separati da ;» opzioni...
    local n=$1 m=$2 s=$3 k=$4; shift 4
    [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
    while (( $(jobs -rp | wc -l) >= ${INSIEME:-4} )); do wait -n; done   # quattro alla volta
    {
    tr ';' '\n' <<< "$k" > "$O/$n.tasti"
    nice "$B" --regola simulazione --stazione 3 --seme 7 --missione "$m" --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
    } &
}
URTO="--urto-giocatore 200,20,90"   # la carica di prova che scoppia vicino, come nel manuale
scatta integro SCENE1A 3 ""                                                             # nessun danno: la tela larga dal primo istante
scatta colpito SCENE1A 60 "" $URTO
scatta squadre SCENE1A 90 "50 stato_pagina_1" $URTO
scatta scafo SCENE1A 150 "100 stato_pagina_2;110 stato_comp_2" $URTO
scatta impianti SCENE1A 120 "100 stato_pagina_3;105 stato_sistema_4" $URTO
scatta storico SCENE1A 600 "100 stato_pagina_4" $URTO
scatta sgombero SCENE1A 85 "60 stato_porta_2" $URTO
scatta isolato SCENE1A 160 "60 stato_porta_2;65 pulsante_1;70 stato_pagina_2" $URTO
scatta emersione SCENE1A 80 "60 emersione_emergenza" $URTO
scatta notte SCENE1A 90 "" $URTO --ora 22
scatta inglese SCENE1A 90 "50 stato_pagina_1" $URTO --lingua en
scatta inglese_scafo SCENE1A 90 "50 stato_pagina_2" $URTO --lingua en
scatta registro SCENE1A 90 "80 registro_messaggi" $URTO
scatta comandi SCENE1A 90 "80 aiuto_comandi" $URTO
wait
