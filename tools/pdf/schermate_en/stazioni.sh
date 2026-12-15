#!/bin/bash
# Gruppo «stazioni» delle schermate del manuale inglese (principale, 14/12/2026): le 14 figure delle stazioni di bordo
# rifatte col gioco in inglese (--lingua en) in docs/manuale_enhanced_en/figure/, stessi nomi e dimensioni delle
# italiane. Le scene sono ricavate dalle didascalie italiane (non c'erano ricette): possono differire nei dettagli.
# Uso: stazioni.sh [NOME...]   (senza nomi le rifà tutte; XDG, SCRATCH e BIN si possono cambiare dall'ambiente)
R=$(cd "$(dirname "$0")/../../.." && pwd)
XDG=${XDG:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688/b13eaf30-10cc-4660-916c-925ff91c3549/scratchpad/stazioni/xdg}
SCRATCH=${SCRATCH:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688/b13eaf30-10cc-4660-916c-925ff91c3549/scratchpad/stazioni/scatti}
BIN=${BIN:-$R/engine/build-principale/melchior688}
OUT=$R/docs/manuale_enhanced_en/figure
PY="$R/tools/venv/bin/python -I"
PROVE=$R/data/missioni/prove
mkdir -p "$SCRATCH" "$OUT"
export XDG_DATA_HOME=$XDG/data XDG_CONFIG_HOME=$XDG/config
cd "$R/engine" || exit 1
png() { $PY -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$1" "$2"; }
tasti() { f=$SCRATCH/$1.tasti; shift; : > "$f"; for r in "$@"; do echo "$r" >> "$f"; done; echo "$f"; }
voglio() { [ $# -eq 0 ] && return 0; for x in "${SCELTE[@]}"; do [ "$x" = "$1" ] && return 0; done; return 1; }
SCELTE=("$@")
foto() {   # nome, poi le opzioni del motore
  n=$1; shift
  [ ${#SCELTE[@]} -gt 0 ] && ! voglio "$n" && return 0
  nice -n 19 "$BIN" --lingua en "$@" --istantanea "$SCRATCH/$n.bmp" > "$SCRATCH/$n.log" 2>&1 || { echo "ERRORE $n"; tail -3 "$SCRATCH/$n.log"; return 1; }
  png "$SCRATCH/$n.bmp" "$OUT/$n.png" && echo "$n ok"
}
E="--regola simulazione"

# 688: TORPEX '89 (SCENE1A, Fær Øer). Alfa: SCENE2B.
foto armi_688        --missione SCENE1A $E --secondi 120 --stazione 7
foto armi_alfa       --missione SCENE2B $E --secondi 120 --stazione 7
foto carta_688_mate  --missione SCENE1A $E --secondi 600 --stazione 6 --mate
foto carta_alfa      --missione SCENE2B $E --secondi 120 --stazione 6
foto manovra_688     --missione SCENE1A $E --secondi 300 --stazione 4
foto manovra_alfa    --missione SCENE2B $E --secondi 300 --stazione 4
foto radio_688       --missione SCENE1A $E --secondi 300 --stazione 2
# quadro danni dopo un'esplosione vicina (come il caso e3 della regressione)
foto stato_688       --missione SCENE1A $E --secondi 60 --stazione 3 --urto-giocatore 200,20,90
# pagina delle squadre: pulsante 5 della stazione Stato
foto squadre_688     --missione SCENE1A $E --secondi 90 --stazione 3 --urto-giocatore 200,20,90 \
  --tasti-a-tempo "$(tasti sq688 '70 pulsante_5')"
foto squadre_alfa    --missione SCENE2B $E --secondi 90 --stazione 3 --urto-giocatore 200,20,90 \
  --tasti-a-tempo "$(tasti sqalfa '70 pulsante_5')"
# periscopio d'attacco alzato a quota periscopica, col libretto di riconoscimento aperto
foto periscopio_688  --missione SCENE1A $E --secondi 120 --stazione 5 --periscopio-su 1 \
  --tasti-a-tempo "$(tasti peri '110 libretto')"
# schermata dei comandi sulla scheda del periscopio
foto comandi_688     --missione SCENE1A $E --secondi 30 --stazione 5 --tasti-a-tempo "$(tasti com '20 aiuto_comandi')"
# pagina di tiro dei missili: tubo 1 con l'Harpoon nella scena di prova
foto pagina_tiro_missili --cartella-missioni "$PROVE" --missione PROVA_M1_ANTINAVE $E --secondi 60 --stazione 7 \
  --tasti-a-tempo "$(tasti mis '50 tubo_1')"
foto sala_siluri     --missione SCENE1A $E --schermata siluri
