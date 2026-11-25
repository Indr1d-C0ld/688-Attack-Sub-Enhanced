#!/bin/bash
# melchior688_staz: il prototipo intero (sonarista, LOFAR ai raggi per sonarista e stazione, P3), sulla sonda delle tracce e della stazione
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; T=$R/tools/re/prove/sonarista_b; C=$B/sonda
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cd "$B" || exit 1
[ -f "$C/sonar_enhanced_sonda.cpp" ] || { echo "manca la sonda: compila.sh"; exit 1; }
python3 "$T/staz_patch.py" "$C/sonar_enhanced_sonda.cpp" "$C/sonar_enhanced_staz.cpp" || exit 1
K=$(ninja -t commands melchior688 | grep -F "CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o" | head -1)
K=$(sed -E "s#-o CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o#-o $C/sonar_enhanced_staz.o -I$E/app#; s#-c [^ ]*app/sonar_enhanced.cpp#-c $C/sonar_enhanced_staz.cpp#; s# -g # #; s#-MF [^ ]*#-MF $C/st.d#; s#-MT [^ ]*#-MT st.o#" <<< "$K")
nice bash -c "$K" 2>&1 | grep -E "error" | cut -c1-300
[ -f "$C/sonar_enhanced_staz.o" ] || exit 1
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o sonda/melchior688_staz sonda/sonarista_proto.o sonda/analisi_acustica_proto.o sonda/missione_sonarista_proto.o sonda/sonar_enhanced_staz.o #; s#CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o##" <<< "$Q")
nice bash -c "$Q -Wl,--allow-multiple-definition" || exit 1
strip --strip-debug "$C/melchior688_staz"; ls -la "$C/melchior688_staz"; rm -f "$C/sonar_enhanced_staz.o"
