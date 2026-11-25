#!/bin/bash
# Difetto della release (18/11/2026): Esc nella sala briefing aperta dal menu chiudeva il gioco invece di tornare al menu.
# Giro senza mani (--menu-prova, SDL dummy) in una casa isolata: menu -> Invio (prima missione) -> briefing -> Esc -> menu.
# Promosso se dopo l'Esc c'e' di nuovo la scelta della missione com'era (foto «dopo_esc» uguale a «menu») e il gioco
# esce solo con «chiudi».
#   tools/regressione/difetti_release/esc_briefing.sh BINARIO [CARTELLA_LAVORO]
set -u
R=$(cd "$(dirname "$0")/../../.." && pwd)
BIN=$(realpath "$1")
L=$(realpath -m "${2:-$R/engine/build_difetti/esc_briefing}")
rm -rf "$L"; mkdir -p "$L/casa/.config/melchior688" "$L/casa/dati" "$L/tmp"
cat > "$L/casa/.config/melchior688/preferenze.toml" <<'P'
[audio]
musica_uscita = "fm"

[avvio]
video = "mai"
visto = true
modo = "enhanced"
P
{
    for i in $(seq 30); do echo; done
    echo esci                          # l'albo dei comandanti (vuoto, si apre da solo): Esc al menu
    for i in $(seq 30); do echo; done
    echo "foto:$L/menu.bmp"
    echo conferma                      # la prima missione: la sala briefing
    for i in $(seq 60); do echo; done
    echo "foto:$L/briefing.bmp"
    echo esci                          # Esc: rifiuta la missione
    for i in $(seq 40); do echo; done
    echo "foto:$L/dopo_esc.bmp"
    echo conferma                      # di nuovo la stessa missione: il briefing si riapre dopo il ritorno
    for i in $(seq 60); do echo; done
    echo "foto:$L/briefing2.bmp"
    echo esci
    for i in $(seq 20); do echo; done
    echo chiudi
} > "$L/passi.txt"
cd "$R/engine"
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
HOME=$L/casa XDG_DATA_HOME=$L/casa/dati XDG_CONFIG_HOME=$L/casa/.config XDG_CACHE_HOME=$L/casa/.cache TMPDIR=$L/tmp \
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout 300 "$BIN" --menu --senza-apertura --menu-prova "$L/passi.txt" > "$L/uscita.txt" 2>&1
rc=$?
echo "uscita $rc; foto: $(cd "$L" && ls *.bmp 2>/dev/null | tr '\n' ' ')"
# il menu si riconosce dalla scritta del fondo della scelta; l'albo ha «NUOVA CARRIERA»
# e la schermata dopo l'Esc dev'essere la stessa scelta di prima (non l'albo che si riapre): quasi tutti i pixel uguali
uguali=$("$R/tools/venv/bin/python" -I -c '
import sys
from PIL import Image, ImageChops
a, b = (Image.open(f).convert("RGB") for f in sys.argv[1:3])
d = ImageChops.difference(a, b).convert("L").point(lambda v: 255 if v > 8 else 0)
print(f"{1 - d.histogram()[255] / (a.width * a.height):.3f}")' "$L/menu.bmp" "$L/dopo_esc.bmp" 2>/dev/null || echo 0)
echo "dopo l'Esc, pixel uguali al menu di prima: $uguali"
if [ -f "$L/briefing.bmp" ] && [ -f "$L/briefing2.bmp" ] && [ $rc -eq 0 ] && awk "BEGIN{exit !($uguali >= 0.95)}"; then echo "PROMOSSO: dopo l'Esc si torna alla scelta della missione"; exit 0; fi
echo "BOCCIATO: dopo l'Esc il gioco non torna alla scelta della missione"; tail -5 "$L/uscita.txt"; exit 1
