#!/bin/bash
# Ricompila da zero le build dei pacchetti: Linux di rilascio (engine/build_importatore_rel) e Windows di rilascio
# (engine/build_win_rel) insieme, -j3 ciascuna, poi Windows di sviluppo per le prove sotto Wine (engine/build_win), -j6:
# mai piu' di sei compilatori. Registri: engine/<build>/compila.log; riassunto in rilascio/.compila.log, che finisce con
# «== fine» o «== FALLITA». Uso: compila_rilascio.sh. Scritto il 23/12/2026 (v0.5.1).
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
export PATH=$R/tools/venv/bin:$PATH
O=$R/rilascio/.compila.log; : > "$O"
build() { # cartella, processi, bersagli
    local b=$R/engine/$1 j=$2; shift 2
    mkdir -p "$b/tmp"
    { ninja -C "$b" -t clean && cmake "$b" && TMPDIR=$b/tmp nice ninja -C "$b" -j"$j" "$@"; } > "$b/compila.log" 2>&1
    local rc=$?; echo "$(date +%T) $(basename "$b"): rc $rc, avvisi $(grep -c 'warning:' "$b/compila.log"), $(grep -oE '^\[[0-9]+/[0-9]+\]' "$b/compila.log" | tail -1)" >> "$O"; return $rc
}
echo "$(date +%T) inizio" >> "$O"
build build_importatore_rel 3 melchior688 serie_sandbox serie_ab & a=$!
build build_win_rel 3 melchior688 serie_sandbox serie_ab & b=$!
rc=0; wait $a || rc=1; wait $b || rc=1
echo "$(date +%T) == rilasci pronti (rc $rc)" >> "$O"
[ $rc = 0 ] && { build build_win 6 melchior688 serie_sandbox serie_ab rilievo_missioni prove prove_lingua prove_importatore prove_museo prove_frecce prove_menu || rc=1; }
[ $rc = 0 ] && echo "$(date +%T) == fine" >> "$O" || echo "$(date +%T) == FALLITA" >> "$O"
