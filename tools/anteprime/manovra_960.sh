#!/bin/bash
# Istantanee della Manovra a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: manovra_960.sh CARTELLA [nome ...]   (senza nomi, tutte)      B = eseguibile (predefinito engine/build-principale/melchior688)
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); O=$(mkdir -p "$1" && cd "$1" && pwd); shift; B=${B:-$R/engine/build-principale/melchior688}
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
VOLUTE=" $* "
scatta() {   # nome secondi «tasti a tempo separati da ;» opzioni...
    local n=$1 s=$2 k=$3; shift 3
    [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
    while (( $(jobs -rp | wc -l) >= 4 )); do wait -n; done   # quattro alla volta
    {
    tr ';' '\n' <<< "$k" > "$O/$n.tasti"
    nice "$B" --regola simulazione --stazione 4 --seme 7 --missione SCENE5A --ora 11 --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
    } &
}
VIA="1 pulsante_7;2 clic:619,62"   # avanti standard, 250 m
scatta apertura 3 ""                                                                   # nessun ordine: la tela larga dal primo istante
scatta scende 170 "$VIA;150 timone_dritta;151 timone_dritta;152 timone_dritta"
scatta ordini 190 "$VIA;150 clic:520,110;151 manovra_pagina_1;152 mouse:838,266"
scatta elica 200 "1 pulsante_6;2 clic:577,72;140 manovra_pagina_3;180 pulsante_8"
scatta diario 200 "$VIA;60 timone_dritta;90 timone_centro;120 clic:520,110;150 manovra_pagina_4;151 rotella:0"
scatta indietro 90 "1 pulsante_1;60 timone_sinistra;61 timone_sinistra"
scatta alberi 440 "2 quota_periscopica;1 pulsante_6;400 periscopio;405 antenna;410 radar_giocatore;415 manovra_pagina_2"   # gli alberi fuori: le aperture rosse
scatta soffio 235 "$VIA;150 manovra_pagina_2;190 emersione_emergenza"
scatta sfoghi 330 "1 pulsante_7;5 emersione_emergenza;60 manovra_pagina_2;322 sfoga"
scatta notte 200 "1 pulsante_6;2 clic:577,72;140 manovra_pagina_3;180 pulsante_8" --ora 22
scatta inglese 170 "$VIA;150 timone_sinistra;155 manovra_pagina_1" --lingua en
scatta registro 60 "$VIA;50 registro_messaggi"
wait
