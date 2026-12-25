#!/bin/bash
# Istantanee del Periscopio a 960x540 dal gioco vero (roadmap 40), senza finestra, in parallelo.
# Uso: periscopio_960.sh CARTELLA [nome ...]   (senza nomi, tutte)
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
    nice "$B" --regola simulazione --stazione 5 --seme 7 --missione SCENE1B --secondi "$s" --tasti-a-tempo "$O/$n.tasti" --istantanea "$O/$n.bmp" "$@" > "$O/$n.txt" 2>&1 \
        && python3 -c "from PIL import Image; import sys; Image.open(sys.argv[1]).convert('RGB').save(sys.argv[2])" "$O/$n.bmp" "$O/$n.png" && rm "$O/$n.bmp" || { echo "$n: guasto"; tail -3 "$O/$n.txt"; }
    } &
}
scatta giu 30 ""
scatta giorno 90 "2 quota_periscopica;60 periscopio" --periscopio-su 2
scatta ricerca 90 "2 quota_periscopica;50 pulsante_1;60 periscopio;80 pulsante_3" --periscopio-su 2
scatta tv 100 "2 quota_periscopica;50 pulsante_1;60 periscopio;80 pulsante_3;81 pulsante_4;82 pulsante_4;83 pulsante_5" --periscopio-su 2
scatta notte 90 "2 quota_periscopica;60 periscopio;80 peri_pagina_1" --periscopio-su 2 --ora 1
scatta libretto 100 "2 quota_periscopica;60 periscopio;80 libretto;85 pulsante_3" --periscopio-su 2
P="--cartella-missioni $R/data/missioni/prove"
scatta nave 120 "2 quota_periscopica;60 pulsante_2;90 pulsante_3;95 bersaglio;95 zona_avanti;95 conferma;100 stadimetro;101 mouse:814,223 rotella:3" --missione SCENE1A --periscopio-su 1
scatta nave18 120 "2 quota_periscopica;50 pulsante_1;60 pulsante_2;90 pulsante_3;91 pulsante_3;92 pulsante_5;100 peri_pagina_2" --missione SCENE1A --periscopio-su 1
scatta scelta 100 "2 quota_periscopica;60 pulsante_2;99 bersaglio;99 zona_avanti;99 zona_avanti" --missione SCENE1A --periscopio-su 1
scatta guardate 150 "2 quota_periscopica;50 pulsante_2;70 pulsante_2;80 pulsante_1;82 pulsante_2;125 pulsante_2;135 pulsante_2;140 peri_pagina_3;141 pulsante_6;142 pulsante_6" --missione SCENE1A --periscopio-su 1
scatta elicottero 344 "321 pulsante_2;322 pulsante_3;330 clic:180,372 tieni;330.5 tieni" $P --missione PROVA_T4_ELICOTTERO --ora 9 --rilevamento 295
scatta bassaluce 100 "2 quota_periscopica;50 pulsante_1;60 pulsante_2;80 pulsante_4;85 peri_pagina_2" --missione SCENE1A --periscopio-su 1 --ora 1
scatta inglese 120 "2 quota_periscopica;60 pulsante_2;90 pulsante_3;100 stadimetro;105 peri_pagina_3" --missione SCENE1A --periscopio-su 1 --lingua en
scatta inglese2 100 "2 quota_periscopica;50 pulsante_1;60 pulsante_2;80 peri_pagina_1" --missione SCENE1A --periscopio-su 1 --lingua en
scatta inglese3 100 "2 quota_periscopica;50 pulsante_1;60 pulsante_2;80 pulsante_4;81 pulsante_4;85 peri_pagina_2" --missione SCENE1A --periscopio-su 1 --lingua en --ora 1
scatta identifica 120 "2 quota_periscopica;60 pulsante_2;90 pulsante_3;95 bersaglio;95 zona_avanti;95 conferma;100 libretto;105 conferma" --missione SCENE1A --periscopio-su 1
wait
ls "$O"/*.png
