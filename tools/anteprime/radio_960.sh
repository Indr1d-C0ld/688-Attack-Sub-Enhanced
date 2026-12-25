#!/bin/bash
# Istantanee della sala radio a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: radio_960.sh CARTELLA [nome ...]   (senza nomi, tutte)      B = eseguibile (predefinito engine/build-principale/melchior688)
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
    nice "$B" --regola simulazione --stazione 2 --seme 7 --missione "$m" --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
    } &
}
SU="2 quota_periscopica;200 antenna;205 pulsante_2"   # a quota periscopica: l'albero e il filo
scatta apertura SCENE4A 3 ""                                                            # nessun ordine: la tela larga dal primo istante
scatta traffico SCENE9A 640 "$SU"                                                       # il FLASH sull'Oscar appena ricevuto, i radar del convoglio
scatta in_onda SCENE4A 330.5 "$SU;330 radio_pagina_1"                                   # un messaggio mentre si scrive
scatta antenne SCENE4A 270 "$SU;250 radio_pagina_2"                                     # il filo che esce
scatta intelligence SCENE9A 960 "$SU;700 radio_pagina_3"                                # due contatti del SOSUS
scatta inviati SCENE4A 700 "$SU;330 radio_tipo_2;332 pulsante_7;420 pulsante_7;500 radio_pagina_4"
scatta trasmette SCENE4A 332.3 "$SU;330 radio_tipo_1;331 radio_guardia;331.8 radio_guardia"
scatta satellite SCENE4A 420 "$SU;330 pulsante_8;400 radio_pagina_1"
scatta calati SCENE4A 520 "$SU;500 antenna;505 radio_pagina_2"                          # gli alberi giu': la memoria dell'ESM
scatta falso SCENE9A 1700 "$SU;1690 radio_verifica"
scatta notte SCENE5A 760 "$SU;700 radio_pagina_3" --ora 22
scatta inglese SCENE9A 960 "$SU;700 radio_pagina_3" --lingua en
scatta registro SCENE4A 340 "$SU;330 registro_messaggi"
scatta comandi SCENE4A 340 "$SU;330 aiuto_comandi"
wait
