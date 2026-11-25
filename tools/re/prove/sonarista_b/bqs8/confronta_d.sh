#!/bin/bash
# Il lato «dopo» del confronto di B col binario finale (m688.sonar): esiti/nuovoC, confrontato con esiti/primaB (prima di B)
R=/home/randolph/Claude/melchior-688; E=$R/engine; T=$R/tools/re/prove/sonarista_b/bqs8
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
cp $E/build_sonar/melchior688 $E/build_sonar/m688.d
una() { local lib; lib=$(df --output=avail -k /home | tail -1); if [ "$lib" -lt 15728640 ]; then echo "SPAZIO: sotto 15 GB, salto $*" >> "$T/spazio.txt"; return; fi; local bin=$1 nome=$2 mi=$3 se=$4; local o=$T/esiti/$nome; mkdir -p "$o"; local n; n=$(echo "${mi}_${se}" | tr '/' '_')
  ( cd "$E" && nice -n 15 "$bin" --missione "$mi" --secondi ${SECONDI:-1800} --seme "$se" --regola simulazione --traffico si --stazione 4 \
      --istantanea "$o/$n.bmp" 2>&1 | grep -E "impronta|ESITO" | sed "s|$o/||" > "$o/$n.imp"; rm -f "$o/$n.bmp" ); }
export -f una; export T E LD_LIBRARY_PATH
lista() { for f in $R/data/missioni/libreria/LIB_*.lua; do b=$(basename "$f" .lua); echo "libreria/$b"; done; for f in $R/data/missioni/SCENE*.lua; do basename "$f" .lua; done; }
for se in 1 2; do lista | while read -r mi; do echo "$E/build_sonar/m688.d nuovoD $mi $se"; done; done | xargs -P ${P:-5} -L 1 bash -c 'una "$@"' _
cd $T/esiti; n=0; d=0; for f in nuovoC/*.imp; do b=$(basename $f); n=$((n+1)); cmp -s "$f" "nuovoD/$b" || { d=$((d+1)); echo "DIVERSA $b"; }; done; echo "diverse $d su $n"
