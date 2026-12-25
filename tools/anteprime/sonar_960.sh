#!/bin/bash
# Istantanee del Sonar a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: sonar_960.sh CARTELLA [nome ...]   (senza nomi, tutte)
set -uo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); O=$(mkdir -p "$1" && cd "$1" && pwd); shift; B=${B:-$R/engine/build-principale/melchior688}
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
VOLUTE=" $* "
scatta() {   # nome secondi «tasti a tempo separati da ;» opzioni...
    local n=$1 s=$2 k=$3; shift 3
    [[ $VOLUTE != "  " && $VOLUTE != *" $n "* ]] && return
    tr ';' '\n' <<< "$k" > "$O/$n.tasti"
    nice "$B" --regola simulazione --stazione 8 --seme 7 --missione SCENE1A --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
}
scatta moderno 480 "100 pulsante_6;400 pulsante_9" &
scatta 1989 480 "100 pulsante_6" --sonar 1989 &
scatta inglese 300 "100 pulsante_6;200 pulsante_1" --lingua en &
scatta analizza 300 "100 pulsante_6;250 siluro;280 pulsante_4" &
wait
scatta libreria 120 "100 sfondo" &
scatta storia 400 "390 pulsante_9 pulsante_9 pulsante_9 pulsante_9 pulsante_9 pulsante_9" &
scatta righe 400 "390 pulsante_9 pulsante_9 pulsante_9 pulsante_9 pulsante_9" &
scatta confronto 400 "100 pulsante_6;200 siluro;300 cerca;390 ingrandisci ingrandisci" &
wait
# le immagini 03, 13 e 19 del README pubblico: Gibilterra (l'ultimo --missione vince)
scatta readme_03 960 "600 pulsante_6" --seme 1 --missione SCENE5A &
scatta readme_13 700 "400 pulsante_6" --seme 1 --missione SCENE5A --lingua en &
scatta readme_19 960 "800 clic:392,125;802 mate" --seme 1 --missione SCENE5A --sonar 1989 &
wait
ls "$O"/*.png
