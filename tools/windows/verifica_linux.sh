#!/bin/bash
# Verifica che il Linux non sia cambiato (docs/32_windows.md): casi (it, en), rilievo del Classico (it, en) e suite
# completa con la build engine/build_linux_win. Registro in engine/build_linux_win/verifica.txt.
R=$(cd "$(dirname "$0")/../.." && pwd)
B=$R/engine/build_linux_win
O=$B/verifica.txt
mkdir -p "$B/casi" "$B/casi_en" "$B/rilievo" "$B/tmp"
{
echo "== casi"; CARTELLA=$B/casi bash "$R/tools/regressione/casi.sh" "$B/melchior688" > "$B/casi.txt" 2>&1
diff "$B/casi.txt" "$R/tools/regressione/riferimento.txt" && echo "casi: identici al riferimento"
echo "== casi in inglese (impronte come l'italiano)"; LINGUA=en CARTELLA=$B/casi_en bash "$R/tools/regressione/casi.sh" "$B/melchior688" > "$B/casi_en.txt" 2>&1
diff <(grep impronta "$B/casi_en.txt") <(grep impronta "$R/tools/regressione/riferimento.txt") && echo "casi en: impronte identiche"
echo "== rilievo"; CARTELLA=$B/rilievo bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni"
echo "== rilievo en"; LINGUA=en CARTELLA=$B/rilievo bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni"
echo "== suite"; cp "$B/prove" "$B/prove_688w"; (cd "$B" && TMPDIR=$B/tmp ./prove_688w > suite_linux.txt 2>&1); grep -E 'test cases:|Status' "$B/suite_linux.txt"
for t in prove_lingua prove_importatore; do (cd "$B" && ./$t 2>&1 | grep -E 'test cases:' | sed "s/^/$t: /"); done
echo "== fine"
} > "$O" 2>&1
