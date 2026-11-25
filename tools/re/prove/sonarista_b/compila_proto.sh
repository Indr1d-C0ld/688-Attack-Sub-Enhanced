#!/bin/bash
# melchior688_proto: la sonda delle tracce con proto/sonarista.cpp al posto di nucleo/src/sonarista.cpp (prima nel link).
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; T=$R/tools/re/prove/sonarista_b; C=$B/sonda
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cd "$B" || exit 1
K=$(ninja -t commands nucleo | grep -F "nucleo/src/sonarista.cpp" | head -1)
K=$(sed -E "s#-o [^ ]*sonarista.cpp.o#-o $C/sonarista_proto.o#; s#-c [^ ]*nucleo/src/sonarista.cpp#-c $T/proto/sonarista.cpp#; s#-MF [^ ]*#-MF $C/sp.d#; s#-MT [^ ]*#-MT sp.o#; s# -g # #" <<< "$K")
nice bash -c "$K" || exit 1
for f in analisi_acustica:nucleo missione_sonarista:missioni; do n=${f%%:*}; l=${f##*:}
  K=$(ninja -t commands $l | grep -F "$l/src/$n.cpp" | head -1)
  K=$(sed -E "s#-o [^ ]*$n.cpp.o#-o $C/${n}_proto.o#; s#-c [^ ]*$l/src/$n.cpp#-c $T/proto/$n.cpp -I$E/$l/src#; s#-MF [^ ]*#-MF $C/sp.d#; s#-MT [^ ]*#-MT sp.o#; s# -g # #" <<< "$K")
  nice bash -c "$K" || exit 1
done
[ -f "$C/sonar_enhanced_sonda.o" ] || { echo "manca sonar_enhanced_sonda.o: compila.sh con TIENI=1"; exit 1; }
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o sonda/melchior688_proto sonda/sonarista_proto.o sonda/analisi_acustica_proto.o sonda/missione_sonarista_proto.o sonda/sonar_enhanced_sonda.o #; s#CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o##" <<< "$Q")
nice bash -c "$Q -Wl,--allow-multiple-definition" || exit 1
strip --strip-debug "$C/melchior688_proto"; ls -la "$C/melchior688_proto"
