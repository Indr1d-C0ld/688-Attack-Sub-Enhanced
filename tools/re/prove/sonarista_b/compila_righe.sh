#!/bin/bash
# melchior688_righe: la sonda col sonarista di proto_righe (PROBSUB dalle sole righe con PROTO_RIGHE_N)
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; T=$R/tools/re/prove/sonarista_b; C=$B/sonda
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cd "$B" || exit 1
K=$(ninja -t commands nucleo | grep -F "nucleo/src/sonarista.cpp" | head -1)
K=$(sed -E "s#-o [^ ]*sonarista.cpp.o#-o $C/sonarista_righe.o#; s#-c [^ ]*nucleo/src/sonarista.cpp#-c $T/proto_righe/sonarista.cpp#; s#-MF [^ ]*#-MF $C/sr.d#; s#-MT [^ ]*#-MT sr.o#; s# -g # #" <<< "$K")
nice bash -c "$K" || exit 1
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o sonda/melchior688_righe sonda/sonarista_righe.o sonda/sonar_enhanced_sonda.o #; s#CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o##" <<< "$Q")
nice bash -c "$Q -Wl,--allow-multiple-definition" || exit 1
strip --strip-debug "$C/melchior688_righe"; ls -la "$C/melchior688_righe"
