#!/bin/bash
# melchior688_prima: il gioco di build_sonar con la spazzata udibile ai passivi solo per il BQS-15 (come prima del 18/11):
# per misurare quali partite dell'Enhanced cambiano perche' BQS-8, MG-70 e MG-24 ora si sentono. Sorgenti non toccati.
R=/home/randolph/Claude/melchior-688; E=$R/engine; B=$E/build_sonar; C=$B/prima
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
mkdir -p "$C"; cd "$B" || exit 1
python3 - "$E/missioni/src/missione_bqs15.cpp" "$C/missione_bqs15_prima.cpp" <<'P'
import sys
t=open(sys.argv[1]).read()
a="    auto sp = sorgente_acustica(u);\n    if (!sp) return;\n    sp->ping_hz = f_hz;"
assert t.count(a)==1
t=t.replace(a,"    if (chiave != \"bqs15\") return;\n"+a)
t=t.replace('#include "missioni/missione.hpp"','#include "'+sys.argv[1].rsplit('/src/',1)[0]+'/include/missioni/missione.hpp"')
open(sys.argv[2],"w").write(t)
P
K=$(ninja -t commands melchior688 | grep -F "missioni/src/missione_bqs15.cpp" | head -1)
K=$(sed -E "s#-o [^ ]*missione_bqs15.cpp.o#-o $C/bqs15_prima.o#; s#-c [^ ]*missioni/src/missione_bqs15.cpp#-c $C/missione_bqs15_prima.cpp#; s#-MF [^ ]*#-MF $C/p.d#; s#-MT [^ ]*#-MT p.o#" <<< "$K")
nice bash -c "$K" || exit 1
Q=$(ninja -t commands melchior688 | tail -1 | sed -E 's/^: && //; s/ && :$//')
Q=$(sed -E "s# -o melchior688 # -o prima/melchior688_prima prima/bqs15_prima.o #" <<< "$Q")
nice bash -c "$Q" -Wl,--allow-multiple-definition || exit 1
ls -la "$C/melchior688_prima"
