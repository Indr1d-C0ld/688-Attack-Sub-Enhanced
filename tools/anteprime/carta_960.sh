#!/bin/bash
# Istantanee della Carta a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: carta_960.sh CARTELLA [nome ...]   (senza nomi, tutte)
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); O=$(mkdir -p "$1" && cd "$1" && pwd); shift; B=${B:-$R/engine/build-principale/melchior688}
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
VOLUTE=" $* "
scatta() {   # nome secondi «tasti a tempo separati da ;» opzioni...
    local n=$1 s=$2 k=$3; shift 3
    [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
    while (( $(jobs -rp | wc -l) >= 5 )); do wait -n; done   # cinque alla volta
    {
    tr ';' '\n' <<< "$k" > "$O/$n.tasti"
    nice "$B" --regola simulazione --stazione 6 --seme 7 --missione SCENE1A --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
    } &
}
scatta base 300 "20 pulsante_1;30 pulsante_5;200 pulsante_3"
scatta righello 200 "20 pulsante_1;150 pulsante_4;150 clic:560,150;160 pulsante_6"
scatta mate 420 "20 pulsante_5;30 pulsante_5;400 mate"
scatta tempo 420 "20 pulsante_5;30 pulsante_5;200 pulsante_9"
scatta ekelund 420 "20 pulsante_5;30 pulsante_5;400 carta_ekelund"
scatta fondale 400 "100 quadro_fondale;101 pulsante_2;102 pulsante_4;103 telegrafo_avanti;104 telegrafo_avanti"
scatta eco 400 "100 quadro_fondale;101 pulsante_2;102 pulsante_4;103 telegrafo_avanti;104 telegrafo_avanti;380 quadro_fondale;390 carta_evento;391 carta_pagina_2"
scatta notte 200 "20 pulsante_1;190 zona_avanti" --ora 1
scatta nautica 200 "20 sfondo;150 punto_di_rotta;150 clic:560,190;151 punto_di_rotta;151 clic:640,90;152 punto_di_rotta;152 clic:420,330;160 telegrafo_avanti;162 telegrafo_avanti;164 telegrafo_avanti;190 carta_pagina_1"
scatta segni 200 "150 pulsante_7;150 clic:480,190;150 carta_segno_4;150 carta_affiliazione_1;160 conferma;161 clic:560,300"
scatta scelta 200 "199 punto_di_rotta;199 clic:560,190;199.5 punto_di_rotta;199.5 mouse:600,250"
scatta contatti 420 "20 pulsante_5;400 carta_contatto_0;400 clic:316,234;410 pulsante_8;419 mouse:326,212"
scatta nave 420 "20 pulsante_1;400 punto_nave;401 pulsante_2;419 carta_pagina_2" --navigazione realistica --gps
scatta punti 420 "400 punto_nave" --navigazione realistica --gps
scatta meteo 200 "190 carta_pagina_3;191 mouse:300,300 rotella:1;192 mouse:300,300 rotella:1"
scatta inglese 300 "20 pulsante_5;30 pulsante_5;200 pulsante_9" --lingua en
scatta foglio 200 "20 sfondo;21 sfondo;22 pulsante_6;190 carta_pagina_2"
wait
ls "$O"/*.png
