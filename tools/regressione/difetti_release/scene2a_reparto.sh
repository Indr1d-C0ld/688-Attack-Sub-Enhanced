#!/bin/bash
# Difetto della release (18/11/2026): SCENE2A, seme 1, a 1800 s l'esito era FALLIMENTO ma la pagina 2 (la cerimonia)
# conferiva la Meritorious Unit Commendation. Le pagine 1 e 2 dell'esito su un fascicolo nuovo, in una casa isolata.
# Promosso se la pagina 2 non c'e' (nessuna cerimonia) o non e' quella di reparto: il conto delle pagine lo stampa il gioco.
#   tools/regressione/difetti_release/scene2a_reparto.sh BINARIO [CARTELLA_LAVORO]
set -u
R=$(cd "$(dirname "$0")/../../.." && pwd)
BIN=$(realpath "$1")
L=$(realpath -m "${2:-$R/engine/build_difetti/scene2a_reparto}")
rm -rf "$L"; mkdir -p "$L/casa/dati" "$L/tmp"
cd "$R/engine"
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
for k in 1 2; do
    HOME=$L/casa XDG_DATA_HOME=$L/casa/dati XDG_CONFIG_HOME=$L/casa/.config TMPDIR=$L/tmp SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
        timeout 1200 nice "$BIN" --missione SCENE2A --regola simulazione --seme 1 --secondi 1800 --schermata esito --pagina $k \
        --istantanea "$L/pagina$k.bmp" > "$L/uscita$k.txt" 2>&1
    grep "schermata esito" "$L/uscita$k.txt"
done
# il binario corretto: la sola pagina del rapporto (nessuna cerimonia di reparto con l'esito di fallimento)
if grep -q "pagina 1 di 1" "$L/uscita1.txt"; then
    echo "PROMOSSO: missione fallita, nessuna decorazione di reparto"; exit 0
fi
echo "BOCCIATO: con l'esito di fallimento c'e' ancora una cerimonia"; exit 1
