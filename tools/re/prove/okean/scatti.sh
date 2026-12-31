#!/bin/bash
# Le istantanee del Sonar dell'Alfa: scatti.sh <cartella>   (moderno, 1989, libreria, analizzatore, righe, inglese)
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; mkdir -p "$D"
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cd "$R/engine" || exit 1
una() { n=$1; tasti=$2; shift 2; printf '%b' "$tasti" > "$D/$n.tasti"
  ./build-principale/melchior688 --missione SCENE5B --regola simulazione --secondi 600 --seme 7 --stazione 8 --tasti-a-tempo "$D/$n.tasti" --istantanea "$D/$n.bmp" "$@" 2>&1 | grep impronta
  "$R/tools/venv/bin/python" -I -c "from PIL import Image;Image.open('$D/$n.bmp').convert('RGB').resize((1920,1080),0).save('$D/$n.png')"; }
una moderno '300 pulsante_6\n' & una mod1989 '300 pulsante_6\n' --sonar 1989 & una libreria '300 pulsante_6\n590 sfondo\n' &
wait
una analizza '300 pulsante_6\n590 pulsante_4\n' & una righe '300 pulsante_6\n580 pulsante_9\n581 pulsante_9\n582 pulsante_9\n583 pulsante_9\n584 pulsante_9\n' & una inglese '300 pulsante_6\n301 pulsante_6\n' --lingua en &
wait
