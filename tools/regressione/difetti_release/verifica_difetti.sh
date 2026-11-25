#!/bin/bash
# Verifica completa della sessione dei difetti della release (18/11/2026): copia di verifica_completa.sh su engine/build_difetti
# (build incrementale, la cartella e' nuova), i casi (diff col riferimento), il rilievo del classico, la suite e le partite
# sandbox; in fondo le prove dei due difetti. Uscite in engine/build_difetti/verifica.
set -u
R=$(cd "$(dirname "$0")/../../.." && pwd)
B=$R/engine/build_difetti
P=$B/verifica
mkdir -p "$P/regressione" "$B/tmp"
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cmake --build "$B" -j6 --target melchior688 prove prove_frecce rilievo_missioni > "$P/build.log" 2>&1 || { echo "build fallita"; tail -30 "$P/build.log"; exit 1; }
cp "$B/melchior688" "$P/m688.verifica"
echo "build finita alle $(date +%T): la finestra senza header si puo' chiudere"
cd "$R/engine"
CARTELLA=$P/regressione bash "$R/tools/regressione/casi.sh" "$P/m688.verifica" > "$P/casi.txt" 2>&1
diff "$R/tools/regressione/riferimento.txt" "$P/casi.txt" > "$P/casi.diff"; echo "casi: diff rc $? ($(wc -l < "$P/casi.diff") righe)"
bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni" 2>&1 | tail -3
# la suite senza limite di tempo e col registro intero: con la macchina carica suite.sh muore a un'ora (04/11/2026)
mkdir -p "$P/suite/tmp"; cp "$B/prove" "$P/suite/prove_688"  # nome proprio: un `pkill -x prove` di un altro progetto ha gia' fermato una suite (05/11/2026)
(cd "$P/suite" && TMPDIR=$P/suite/tmp ./prove_688 > "$P/suite/registro.txt" 2>&1; echo "suite: rc $?"; tail -3 registro.txt)
bash "$R/tools/regressione/sandbox_scene.sh" "$P/m688.verifica" 3600 > "$P/scene.txt" 2>&1
echo "scene: $(grep -c '^== ' "$P/scene.txt") partite, $(grep '^== ' "$P/scene.txt" | grep -vc 'uscita 0,') con uscita diversa da 0"
# le prove dei due difetti: la sala briefing (prove_frecce) e il giro menu -> briefing -> Esc -> menu del binario
(cd "$P" && LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$B/prove_frecce" -tc='briefing*' > "$P/frecce.txt" 2>&1; echo "prove_frecce briefing: rc $?"; tail -2 "$P/frecce.txt")
bash "$R/tools/regressione/difetti_release/esc_briefing.sh" "$P/m688.verifica" "$P/esc_briefing" | tail -1
