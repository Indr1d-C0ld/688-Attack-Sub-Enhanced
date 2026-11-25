#!/bin/bash
# melchior688_sonda: il gioco della build_sonar con la sola sonda delle tracce dei sonaristi (sonda_tracce.inc) innestata in
# SonarEnhanced::aggiorna. Gli oggetti sono quelli di build_sonar; nessun sorgente del gioco toccato.
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; T=$R/tools/re/prove/sonarista_b; C=$B/sonda
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
mkdir -p "$C"
python3 - "$E/app/sonar_enhanced.cpp" "$T/sonda_tracce.inc" "$C/sonar_enhanced_sonda.cpp" <<'P'
import sys
sor,inc,dest=sys.argv[1:4]; t=open(sor).read(); s=open(inc).read()
x="void SonarEnhanced::aggiorna(const Missione& m, int bersaglio) {\n"
assert t.count(x)==1
i=t.index("namespace m688 {")
t=t[:i]+s+t[i:]
t=t.replace(x,x+"    sonda_tracce(m);\n"+open(inc.replace("sonda_tracce.inc","stazione_corpo.inc")).read())
open(dest,"w").write(t)
P
cd "$B" || exit 1
K=$(ninja -t commands melchior688 | grep -F "CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o" | head -1)
K=$(sed -E "s#-o CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o#-o $C/sonar_enhanced_sonda.o -I$E/app#; s#-c [^ ]*app/sonar_enhanced.cpp#-c $C/sonar_enhanced_sonda.cpp#; s# -g # #; s#-MF [^ ]*#-MF $C/s.d#; s#-MT [^ ]*#-MT s.o#" <<< "$K")
nice -n 10 bash -c "$K" 2>&1 | grep -E "error" | cut -c1-300
[ -f "$C/sonar_enhanced_sonda.o" ] || exit 1
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o sonda/melchior688_sonda sonda/sonar_enhanced_sonda.o #; s#CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o##" <<< "$Q")
nice -n 10 bash -c "$Q" || exit 1
strip --strip-debug "$C/melchior688_sonda"; ls -la "$C/melchior688_sonda"; [ -n "$TIENI" ] || rm -f "$C/sonar_enhanced_sonda.o" "$C/s.d"
