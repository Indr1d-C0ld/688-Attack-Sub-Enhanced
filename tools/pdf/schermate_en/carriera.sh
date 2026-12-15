#!/bin/bash
# B1: the 13 "carriera" figures of the English manual (1_uso/01_introduzione, 02_battello_e_stazioni, 10_carriera,
# 11_missioni), remade with the English UI (--lingua en) into docs/manuale_enhanced_en/figure/.
# - control rooms (688 day/night, Alfa): the recipe of tools/pixellab_gioco/istantanee.sh (--grafica-pixellab, F9 at 1 s);
# - roster and service record: the test roster of tools/pixellab_gioco/albo_prova.py, written into $XDG/albo_prova;
# - Honor Roll: the test entries of engine/strumenti/anteprima_albo_onore.cpp written as albo_onore.toml into $XDG/prova,
#   shot in the real window path (menu -> C roster -> O) with --menu-prova and SDL dummy drivers;
# - achievements board and overall statistics: $XDG/prova (no achievements, the 4-mission statistics of the Italian figure);
# - mission selection and quick mission: an empty data folder ($XDG/vuoto), so "AT SEA: A NEW CAPTAIN" as in the Italian;
# - briefing, debriefing, patrol report: --schermata on the missions of the Italian figures.
# Usage: carriera.sh   (XDG, SCRATCH and BIN can be overridden from the environment)
R=$(cd "$(dirname "$0")/../../.." && pwd)
XDG=${XDG:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/xdg_g2}
SCRATCH=${SCRATCH:-/tmp/claude-1000/-media-randolph-Data-Claude-melchior-688-en/6c23ef3a-ac5c-4e3b-b3ea-9e1fc0a1c1be/scratchpad/scatti_g2}
BIN=${BIN:-$R/engine/build-principale/melchior688}
OUT=$R/docs/manuale_enhanced_en/figure
PY=$R/tools/venv/bin/python
mkdir -p "$SCRATCH" "$OUT"
cd "$R/engine" || exit 1

png() { "$PY" -I -c "import sys; from PIL import Image; Image.open(sys.argv[1]).save(sys.argv[2])" "$1" "$2" && echo "$(basename "$2" .png) ok"; }
# foto NAME DATA_DIR [options]: one headless snapshot with the player data in DATA_DIR
foto() {
  local n=$1 d=$2; shift 2
  XDG_DATA_HOME=$d XDG_CONFIG_HOME=$XDG/config nice -n 19 "$BIN" --lingua en "$@" --istantanea "$SCRATCH/$n.bmp" > "$SCRATCH/$n.log" 2>&1 \
    || { echo "ERROR $n"; tail -3 "$SCRATCH/$n.log"; return 1; }
  png "$SCRATCH/$n.bmp" "$OUT/$n.png"
}

# --- test data ----------------------------------------------------------------------------------------------------------
# the test roster (own copy of albo_prova.py, writing into $XDG/albo_prova instead of tools/pixellab_gioco)
rm -rf "$XDG/albo_prova" "$XDG/prova" "$XDG/vuoto"
sed "s|^import os|import os, sys|; s|QUI = os.path.dirname(os.path.abspath(__file__))|QUI = sys.argv[1]|" \
  "$R/tools/pixellab_gioco/albo_prova.py" > "$SCRATCH/albo_prova.py"
"$PY" -I "$SCRATCH/albo_prova.py" "$XDG" > /dev/null
mkdir -p "$XDG/prova/melchior688" "$XDG/vuoto/melchior688"
cp -r "$XDG/albo_prova/melchior688/fascicoli" "$XDG/albo_prova/melchior688/albo.toml" "$XDG/prova/melchior688/"
# the overall statistics of the Italian figure: 4 missions, 0 h 30 min at sea, 2.6 miles, mean depth 31 m, two theaters
cat > "$XDG/prova/melchior688/statistiche.toml" <<'EOF'
# statistiche cumulate: globali e per comandante (id del fascicolo)
versione = 1

[globali]
classificati = 9
distanza_min_sottomarino_m = 4020.58
distanza_nm = 2.58
durata_s = 1828.0
giuste = 9
missione_piu_lunga_s = 892.556
missioni = 4
quota_max_m = 60.0
quota_per_tempo = 56668.0
tempo_classificazione_tot_s = 3895.5
velocita_max_kn = 6.0

    [globali.heatmap]
    faroe = [ [ -69, -21, 1484.445 ], [ 3, -18, 176.222 ], [ 7, -26, 47.0 ] ]
    otranto = [ [ 3, 6, 65.445 ], [ 4, 6, 107.333 ], [ 27, -31, 172.0 ] ]
EOF
# the test Honor Roll of engine/strumenti/anteprima_albo_onore.cpp, with English mission names; no game codes (the
# Italian figure predates them: only the quick missions carry one)
"$PY" -I - "$XDG/prova" <<'EOF'
import sys, os
nomi = ["Mark Reynolds", "Aleksej Voronin", "James T. Harlan", "Sergej Kuznecov", "Paul Whitaker"]
missioni = ["SCENE4A", "SCENE7B", "Quick", "SCENE2C", "Library: LIB-I02", "SCENE5A"]
q = lambda s: "'" + s + "'"
out = ["versione = 1", ""]
for i in range(20):
    marina = "vmf" if i % 5 in (1, 3) else "usn"
    grado = ("kap2" if i % 2 else "kap3") if marina == "vmf" else ("O-5" if i % 2 else "O-4")
    origine = "rapida" if i % 6 == 2 else "libreria" if i % 6 == 4 else "originale"
    codice = ("7F3A-91C2-04BE5" if i % 4 else "0D11-6A5F-E2C97") if origine == "rapida" else ""
    out += ["[[missioni]]", "punteggio = %.1f" % (1850 - i * 63), "missione = " + q(missioni[i % 6]), "origine = " + q(origine),
            "codice = " + q(codice), "data = " + q("1989-%d" % (1 + i % 12)), "data_reale = " + q("2026-10-%d" % (10 + i % 17)),
            "comandante = ''", "nome = " + q(nomi[i % 5]), "marina = " + q(marina), "grado = " + q(grado), ""]
stati = ["pensione", "morto", "congedo", "rimosso", "morto", "trasferito", "pensione", "congedo", "pensione", "morto"]
for i in range(10):
    marina = "vmf" if (i + 2) % 5 in (1, 3) else "usn"
    dec = "Ordine della Bandiera Rossa" if marina == "vmf" else ("Navy Cross" if i % 2 else "Legion of Merit")
    out += ["[[carriere]]", "punti = %.1f" % (24000 - i * 1700), "missioni = %d" % (31 - i * 2), "comandante = ''",
            "nome = " + q(nomi[(i + 2) % 5]), "marina = " + q(marina), "grado = " + q("kap1" if marina == "vmf" else "O-6"),
            "decorazione = " + q(dec), "stato = " + q(stati[i]), "data = " + q("199%d-0%d" % (i % 6, 1 + i % 9)), ""]
open(os.path.join(sys.argv[1], "melchior688", "albo_onore.toml"), "w").write("\n".join(out))
EOF

# --- control rooms (02_battello_e_stazioni) -------------------------------------------------------------------------------
echo "1 stazione_centrale" > "$SCRATCH/f9.txt"
foto centrale_688 "$XDG/data" --missione SCENE1A --regola simulazione --secondi 3 --ora 12 --tasti-a-tempo "$SCRATCH/f9.txt" --grafica-pixellab
foto centrale_688_notte "$XDG/data" --missione SCENE1A --regola simulazione --secondi 3 --ora 1 --tasti-a-tempo "$SCRATCH/f9.txt" --grafica-pixellab
foto centrale_alfa "$XDG/data" --missione PROVA_S6_USCITA --cartella-missioni "$R/data/missioni/prove" --regola simulazione --secondi 3 \
  --ora 12 --tasti-a-tempo "$SCRATCH/f9.txt" --grafica-pixellab

# --- roster, service record (10_carriera) ---------------------------------------------------------------------------------
foto albo_ritratti "$XDG/albo_prova" --schermata albo --grafica-pixellab
foto fascicolo_ritratto "$XDG/albo_prova" --schermata fascicolo --evento 3 --grafica-pixellab   # J. Whitford, page 1

# --- Honor Roll: windowed path with scripted frames (C opens the roster from the mission selection, O the Honor Roll) ----
rm -f "$SCRATCH/albo_onore.bmp"
printf '\n\ncerca\n\nlettera:O\n\n\nfoto:%s\n\n' "$SCRATCH/albo_onore.bmp" > "$SCRATCH/albo_onore.passi"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy XDG_DATA_HOME=$XDG/prova XDG_CONFIG_HOME=$XDG/config nice -n 19 "$BIN" --lingua en \
  --menu --senza-apertura --menu-prova "$SCRATCH/albo_onore.passi" > "$SCRATCH/albo_onore.log" 2>&1
[ -f "$SCRATCH/albo_onore.bmp" ] && png "$SCRATCH/albo_onore.bmp" "$OUT/albo_onore.png" || echo "ERROR albo_onore"

# --- achievements board, overall statistics -------------------------------------------------------------------------------
foto bacheca "$XDG/prova" --schermata bacheca
foto statistiche_globali "$XDG/prova" --schermata statistiche-cumulate

# --- patrol report, debriefing, briefing ----------------------------------------------------------------------------------
foto rapporto_pattuglia "$XDG/data" --missione SCENE0A --regola simulazione --secondi 10 --schermata esito --pagina 1
foto debriefing "$XDG/data" --missione prove/PROVA_S5_CONVOGLIO --regola simulazione --secondi 1800 --schermata debriefing --evento 4
foto briefing "$XDG/data" --missione SCENE1A --regola simulazione --schermata briefing

# --- mission selection, quick mission (01_introduzione, 11_missioni) ------------------------------------------------------
foto scelta_missione "$XDG/vuoto" --schermata scelta
foto missione_rapida "$XDG/vuoto" --schermata scelta-rapida --codice 8002-BHSJ-0VY30
echo done
