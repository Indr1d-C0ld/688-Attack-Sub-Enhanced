#!/bin/bash
# melchior688_rete: la sonda con proto_rete/analisi_acustica.cpp (PROTO_SENZA_RETE: per nominare, una riga non di rete)
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; T=$R/tools/re/prove/sonarista_b; C=$B/sonda
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cd "$B" || exit 1
K=$(ninja -t commands nucleo | grep -F "nucleo/src/analisi_acustica.cpp" | head -1)
K=$(sed -E "s#-o [^ ]*analisi_acustica.cpp.o#-o $C/analisi_rete.o#; s#-c [^ ]*nucleo/src/analisi_acustica.cpp#-c $T/proto_rete/analisi_acustica.cpp -I$E/nucleo/src#; s#-MF [^ ]*#-MF $C/ar.d#; s#-MT [^ ]*#-MT ar.o#; s# -g # #" <<< "$K")
nice bash -c "$K" || exit 1
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o sonda/melchior688_rete sonda/analisi_rete.o sonda/sonar_enhanced_sonda.o #; s#CMakeFiles/melchior688.dir/app/sonar_enhanced.cpp.o##" <<< "$Q")
nice bash -c "$Q -Wl,--allow-multiple-definition" || exit 1
strip --strip-debug "$C/melchior688_rete"; ls -la "$C/melchior688_rete"
