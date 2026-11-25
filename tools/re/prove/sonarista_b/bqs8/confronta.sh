#!/bin/bash
# Le partite dell'Enhanced con melchior688_prima (solo il BQS-15 udibile) e col gioco nuovo: l'impronta a 1800 s, seme 1-2,
# tutte le missioni della libreria e le scene originali. Uscita: esiti/<binario>/<missione>_<seme>.imp
R=/home/randolph/Claude/melchior-688; E=$R/engine; T=$R/tools/re/prove/sonarista_b/bqs8
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
una() { local bin=$1 nome=$2 mi=$3 se=$4; local o=$T/esiti/$nome; mkdir -p "$o"; local n; n=$(echo "${mi}_${se}" | tr '/' '_')
  ( cd "$E" && nice -n 15 "$bin" --missione "$mi" --secondi ${SECONDI:-1800} --seme "$se" --regola simulazione --traffico si --stazione 4 \
      --istantanea "$o/$n.bmp" 2>&1 | grep -E "impronta|ESITO" | sed "s|$o/||" > "$o/$n.imp"; rm -f "$o/$n.bmp" ); }
export -f una; export T E LD_LIBRARY_PATH
lista() { for f in $R/data/missioni/libreria/LIB_*.lua; do b=$(basename "$f" .lua); echo "libreria/$b"; done; for f in $R/data/missioni/SCENE*.lua; do basename "$f" .lua; done; }
for se in 1 2; do lista | while read -r mi; do echo "$E/build_sonar/prima/melchior688_prima prima $mi $se"; echo "$E/build_sonar/melchior688 nuovo $mi $se"; done; done | xargs -P ${P:-6} -L 1 bash -c 'una "$@"' _
cd $T/esiti; n=0; d=0; for f in prima/*.imp; do b=$(basename $f); n=$((n+1)); cmp -s "$f" "nuovo/$b" || { d=$((d+1)); echo "DIVERSA $b"; }; done; echo "diverse $d su $n"
