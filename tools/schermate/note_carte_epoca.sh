#!/bin/bash
# Schermate della carta d'epoca alla scala 4 vicino alle note dei difetti del 08/11 (annotazioni sulla terra o fuori
# cornice): Fær Øer NATO («ED (1977)») e Gibilterra NATO («PA (1974)»). Il battello del giocatore e' spostato in mare
# aperto in una copia della missione (SCENE1A, SCENE4A); le altre unita' restano dove sono.
# Uso: note_carte_epoca.sh BINARIO CARTELLA_DATI_MOTORE USCITA_PREFISSO
set -eu
QUI=$(cd "$(dirname "$0")" && pwd); R=$(cd "$QUI/../.." && pwd)
M=$1; DATI=$2; OUT=$3
T=$R/engine/build_carta/note_carte; mkdir -p "$T/missioni"
sposta() {   # missione x y: il giocatore (riga dopo «giocatore = true») in x, y in tutte le varianti
  awk -v X="$2" -v Y="$3" '/giocatore = true/ {g=1; print; next}
       g && /posizione = \{/ {sub(/posizione = \{ x = [-0-9.]+, y = [-0-9.]+ \}/, "posizione = { x = " X ", y = " Y " }"); g=0}
       {print}' "$R/data/missioni/$1.lua" > "$T/missioni/$1.lua"
}
sposta SCENE1A 27220 -55792
sposta SCENE4A -2000 3000
printf '1 stazione_navigazione\n2 ingrandisci\n' > "$T/carta4.txt"
png() { python3 -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$1" "$2"; rm -f "$1"; }
for mis in SCENE1A SCENE4A; do
  (cd "$R/engine" && "$M" --dati "$DATI" --cartella-missioni "$T/missioni" --missione $mis --regola simulazione --seme 1 \
     --carta epoca --secondi 4 --ora 12 --tasti-a-tempo "$T/carta4.txt" --istantanea "$T/$mis.bmp" > "$T/$mis.log" 2>&1) \
     || { echo "ERRORE $mis"; tail -5 "$T/$mis.log"; exit 1; }
  png "$T/$mis.bmp" "${OUT}_$mis.png"; echo "${OUT}_$mis.png"
done
