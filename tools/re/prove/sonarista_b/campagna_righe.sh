#!/bin/bash
# Le tracce dei sonaristi (giocatore e IA) sulle scene del 07/11 (fin_scene di analizzatore/campagna_fin.sh) piu' alcune
# missioni della libreria con piu' sottomarini, semi 1-5. Uso: campagna.sh ETICHETTA [BINARIO]. Uscita: esiti/ETICHETTA/*.tsv
R=/home/randolph/Claude/melchior-688; E=$R/engine; T=$R/tools/re/prove/sonarista_b
BIN=${2:-$E/build_sonar/sonda/melchior688_sonda}; O=$T/esiti/$1
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
rm -rf "$O"; mkdir -p "$O"; cd "$E" || exit 1
una() {  # missione tempi traffico seme
    local mi=$1 te=$2 tr=$3 se=$4
    local n; n=$(echo "${mi}_${tr}_${se}" | tr '/,' '__')
    local fine=${te##*,}; fine=$((fine + 2))
    SONDA_ISTANTI="$te" SONDA_USCITA="$O/$n.tsv" SONDA_STAZIONE="${STAZ:+$te}" SONDA_STAZIONE_USCITA="$O/$n.sta" SONDA_SCENA="$mi/$tr" SONDA_SEME="$se" nice -n 15 "$BIN" --missione "$mi" --secondi "$fine" \
        --seme "$se" --sonar moderno --regola simulazione --traffico "$tr" --stazione 8 --istantanea "$O/$n.bmp" > "$O/$n.out" 2> "$O/$n.err"
    grep -hE "impronta|ESITO" "$O/$n.out" > "$O/$n.imp"; rm -f "$O/$n.bmp" "$O/$n.out"
}
export -f una; export O BIN LD_LIBRARY_PATH STAZ
base() { for x in "SCENE1A 200,400,800 si" "SCENE1A 200,400,800 no" "SCENE2A 250,600 si" "SCENE2A 250,600 no" "SCENE2B 299,600 si" "SCENE2B 299,600 no" "SCENE4A 900 si" "SCENE5A 900,3000 si" "prove/PROVA_M3_ORIZZONTE 2400 si" "prove/PROVA_S5_CONVOGLIO 3600 si" "libreria/LIB_S22_ROTTA_LUNGA 3000 si" \
  "libreria/LIB_I09_SOTTO_IL_BASTIONE 1800,3600 si" "libreria/LIB_I16_BASTIONE_BIANCO 1800,3600 si" "libreria/LIB_S07_TAPPO 1800,3600 si" "libreria/LIB_I17_SOGLIA_DI_EKATERINA 1800,3600 si" "libreria/LIB_S25_OMBRA_DEL_BOOMER 1800,3600 si" "libreria/LIB_S24_QUOTA_ZERO 1800,3600 si" "libreria/LIB_S12_GRUPPO_CACCIATORE 900,1800,3600 si"; do echo "$x $1"; done; }
for s in 1 2 3 4 5; do base $s; done | grep -E "${SOLO:-.}" | xargs -P ${P:-5} -L 1 bash -c 'una "$@"' _
find "$O" -name '*.err' -empty -delete
echo "corse $(ls "$O"/*.tsv 2>/dev/null | wc -l), errori $(ls "$O"/*.err 2>/dev/null | wc -l)"
