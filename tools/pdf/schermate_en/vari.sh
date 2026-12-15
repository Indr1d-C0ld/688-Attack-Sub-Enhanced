#!/bin/bash
# B1, group "vari": the miscellaneous figures of the English manual, remade with the English UI (--lingua en) into
# docs/manuale_enhanced_en/figure/ (same names and pixel sizes as the Italian ones).
# Usage: vari.sh   (XDG, SCRATCH and BIN can be overridden from the environment)
R=$(cd "$(dirname "$0")/../../.." && pwd)
XDG=${XDG:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/xdg_g4}
SCRATCH=${SCRATCH:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/scatti_g4}
BIN=${BIN:-$R/engine/build-principale/melchior688}
B=$(dirname "$BIN")
OUT=$R/docs/manuale_enhanced_en/figure
PY="$R/tools/venv/bin/python -I"
PROVE=$R/data/missioni/prove
mkdir -p "$SCRATCH" "$OUT"
export XDG_DATA_HOME=$XDG/data XDG_CONFIG_HOME=$XDG/config
cd "$R/engine" || exit 1
png() { $PY -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$1" "$2"; }
tasti() { f=$SCRATCH/$1.tasti; shift; : > "$f"; for r in "$@"; do echo "$r" >> "$f"; done; echo "$f"; }
foto() {   # name, then the engine options
  n=$1; shift
  nice -n 19 "$BIN" --lingua en "$@" --istantanea "$SCRATCH/$n.bmp" > "$SCRATCH/$n.log" 2>&1 || { echo "ERROR $n"; tail -3 "$SCRATCH/$n.log"; return 1; }
  png "$SCRATCH/$n.bmp" "$OUT/$n.png" && echo "$n ok"
}

# 1. Ka-27 hovering with the dipping sonar down (PROVA_T4_ELICOTTERO): Periscope (F5), bearing 295 fixed (not locked on the
#    helicopter, so the cable stays off the reticle), mast up at 321 s, 6x at 322 s, shot at 344 s (EXPOSED 00:19), 09:05Z
foto elicottero_sonar_calato --cartella-missioni "$PROVE" --missione PROVA_T4_ELICOTTERO --regola simulazione --ora 9 \
  --secondi 344 --stazione 5 --rilevamento 295 --tasti-a-tempo "$(tasti eli '321 pulsante_2' '322 pulsante_3')"

# 2. The seabed page (Ctrl+H) in TORPEX '89 (SCENE1A), Navigation (F6), 10:02:00Z
foto quadro_fondale --missione SCENE1A --regola simulazione --secondi 120 --stazione 6 \
  --tasti-a-tempo "$(tasti qf '2 quadro_fondale')"

# 3. The mission editor, new mission
foto editor --schermata editor

# 4. Sandbox live view, SCENE0A after five minutes
foto vivo_sandbox --missione SCENE0A --sandbox --schermata vivo --secondi 300

# 5. Sandbox statistics, page 1, prove/PROVA_S5_CONVOGLIO after ten minutes
foto statistiche_sandbox --missione prove/PROVA_S5_CONVOGLIO --sandbox --schermata statistiche-sandbox --secondi 600

# 6. A series of three seeds of the S5 (the Italian figure's code 451Y62-CG0000-02K000-0000HZ-G002TV, re-encoded with the
#    current fingerprint of PROVA_S5_CONVOGLIO: same settings, 120 min), page 2
rm -rf "$SCRATCH/serie"
nice -n 19 "$B/serie_sandbox" --semi 3 --lavori 1 --uscita "$SCRATCH/serie" --motore "$BIN" \
  --codice 4FZD3Q-4G0000-02K000-0000HZ-G002KK > "$SCRATCH/serie.log" 2>&1
foto serie_sandbox --serie "$SCRATCH/serie/serie.toml" --schermata serie --pagina 2

# 7. The replay of the S5 convoy in the truth reading (page 2) at 0:12:45: a sandbox game of 1798 s saved as a trace
nice -n 19 "$BIN" --lingua en --missione prove/PROVA_S5_CONVOGLIO --sandbox --secondi 1798 --salva-traccia "$SCRATCH/s5.m688tr" \
  --istantanea "$SCRATCH/s5_fine.bmp" > "$SCRATCH/s5.log" 2>&1
foto replay --schermata replay --replay "$SCRATCH/s5.m688tr" --secondi 765 --pagina 2

# 8. Sea states 2, 5, 7 and the polynya: anteprima_periscopio with M688_LINGUA=en (its title line in English); the sea
#    plate is the three views cropped side by side, as in the Italian figure (the title line cut by the crop)
for c in mare_2 mare_5 mare_7 ghiaccio_polynya; do
  M688_LINGUA=en nice -n 19 "$B/anteprima_periscopio" ../data/motore "$c" "$SCRATCH/$c.bmp" > /dev/null
done
$PY - "$SCRATCH" "$OUT" <<'EOF'
import sys
from PIL import Image
d, out = sys.argv[1], sys.argv[2]
c = Image.new('RGB', (1020, 400))
for k, n in enumerate(['mare_2', 'mare_5', 'mare_7']):
    c.paste(Image.open(f'{d}/{n}.bmp').convert('RGB').crop((150, 0, 490, 400)), (340 * k, 0))
c.save(f'{out}/mare_2_5_7.png')
Image.open(f'{d}/ghiaccio_polynya.bmp').convert('RGB').save(f'{out}/ghiaccio_polynya.png')
print('mare_2_5_7 ok\nghiaccio_polynya ok')
EOF

# 9. The graphics-kit plates of the panels (anteprima_stazioni, M688_LINGUA=en for its sample text): the 688 under red
#    light and the Alfa (white light); with M688_LINGUA=it they match the Italian figures pixel for pixel
M688_LINGUA=en nice -n 19 "$B/anteprima_stazioni" ../data/motore "$SCRATCH/pannelli_688_rossa" 688 rossa pannelli > /dev/null \
  && png "$SCRATCH/pannelli_688_rossa.bmp" "$OUT/pannelli_688_rossa.png" && echo "pannelli_688_rossa ok"
M688_LINGUA=en nice -n 19 "$B/anteprima_stazioni" ../data/motore "$SCRATCH/pannelli_alfa" alfa bianca pannelli > /dev/null \
  && png "$SCRATCH/pannelli_alfa.bmp" "$OUT/pannelli_alfa.png" && echo "pannelli_alfa ok"

# 10. The ONI recognition plate of the Krivak II (libretto_tavole, M688_LINGUA=en)
mkdir -p "$SCRATCH/libretto"
M688_LINGUA=en nice -n 19 "$B/libretto_tavole" ../data/motore "$SCRATCH/libretto" krivak2 > /dev/null \
  && png "$SCRATCH/libretto/tavola_krivak2.bmp" "$OUT/libretto_tavola_krivak2.png" && echo "libretto_tavola_krivak2 ok"

# 11. The sound profile under the unit card of the live view (sandbox intervention: layer from 225 to 100 m): the
#     doctest that made the Italian figure, in English with M688_LINGUA=en; it writes suono_vivo.bmp in M688_ISTANTANEE
mkdir -p "$SCRATCH/prova_suono"
M688_ISTANTANEE="$SCRATCH/prova_suono" M688_LINGUA=en TMPDIR="$SCRATCH/prova_suono" nice -n 19 "$B/prove" \
  -tc="scheda dello spettatore: istantanea alle Faroe" > "$SCRATCH/prova_suono.log" 2>&1 \
  && png "$SCRATCH/prova_suono/suono_vivo.bmp" "$OUT/profilo_suono_vivo.png" && echo "profilo_suono_vivo ok"
echo done
