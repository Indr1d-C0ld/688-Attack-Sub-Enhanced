#!/bin/bash
# Ricompila da zero le tre build del lavoro su Windows (docs/32_windows.md): Linux di verifica (engine/build_linux_win),
# Windows di sviluppo (engine/build_win) e di rilascio (engine/build_win_rel), una dopo l'altra, -j6. Registro in
# engine/ricompila_tutto.log. Scritto il 15/12/2026, dopo un riavvio forzato che aveva interrotto le build.
R=$(cd "$(dirname "$0")/../.." && pwd)
export PATH=$R/tools/venv/bin:$PATH
S=$R/tools/deps/sysroot/usr
L=$R/engine/ricompila_tutto.log
: > "$L"
fase() { echo "== $(date +%T) $*" >> "$L"; }
fase linux
cmake -S "$R/engine" -B "$R/engine/build_linux_win" -G Ninja -DCMAKE_MAKE_PROGRAM="$R/tools/venv/bin/ninja" -DCMAKE_PREFIX_PATH="$S" \
      -DCMAKE_BUILD_RPATH="$S/lib/x86_64-linux-gnu" -DCMAKE_EXE_LINKER_FLAGS="-Wl,--disable-new-dtags" >> "$L" 2>&1
ninja -C "$R/engine/build_linux_win" -t clean >> "$L" 2>&1
nice ninja -C "$R/engine/build_linux_win" -j6 melchior688 rilievo_missioni serie_sandbox serie_ab prove prove_lingua prove_importatore missione_rapida >> "$L" 2>&1 || { fase "linux FALLITA"; exit 1; }
for b in build_win build_win_rel; do
    fase $b
    ninja -C "$R/engine/$b" -t clean >> "$L" 2>&1
    cmake "$R/engine/$b" >> "$L" 2>&1
    if [ $b = build_win ]; then T="melchior688 serie_sandbox serie_ab rilievo_missioni prove prove_lingua prove_importatore missione_rapida"; else T="melchior688 serie_sandbox serie_ab"; fi
    nice ninja -C "$R/engine/$b" -j6 $T >> "$L" 2>&1 || { fase "$b FALLITA"; exit 1; }
done
fase "fine, tutto compilato"
