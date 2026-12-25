#!/bin/bash
# La figura della schermata dei comandi (F11, scheda del Periscopio) nei due manuali, dal gioco vero.
# Uso: figura_comandi_manuale.sh    B = eseguibile (predefinito engine/build-principale/melchior688)
set -eu
R=$(cd "$(dirname "$0")/../.." && pwd); B=${B:-$R/engine/build-principale/melchior688}; T=$(mktemp -d); trap 'rm -r "$T"' EXIT
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
echo '5 aiuto_comandi' > "$T/tasti"
for l in it en; do
  d=$R/docs/manuale_enhanced; [ $l = en ] && d=${d}_en
  nice "$B" --lingua $l --regola simulazione --stazione 5 --seme 7 --missione SCENE5A --secondi 8 --tasti-a-tempo "$T/tasti" --istantanea "$T/$l.bmp" > /dev/null 2>&1
  "$R/tools/venv/bin/python" -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).convert('RGB').quantize(256, dither=0).save(sys.argv[2])" "$T/$l.bmp" "$d/figure/comandi_688.png"
done
