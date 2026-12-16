#!/bin/bash
# Le stesse verifiche di verifica_linux.sh con la build Windows sotto Wine (docs/32_windows.md): casi (it, en) contro il
# riferimento Linux, rilievo del Classico (it, en), suite completa (prove.exe, con le missioni rapide), prove_lingua e
# prove_importatore. Registro in engine/build_win/verifica.txt. Non usare wineserver -k mentre gira.
R=$(cd "$(dirname "$0")/../.." && pwd)
B=$R/engine/build_win
O=$B/verifica.txt
W=$R/tools/windows/wine_688.sh
mkdir -p "$B/casi" "$B/casi_en" "$B/rilievo"
{
echo "== casi"; CARTELLA=$B/casi bash "$R/tools/regressione/casi.sh" "$B/m688_wine" > "$B/casi.txt" 2>&1
diff "$B/casi.txt" "$R/tools/regressione/riferimento.txt" && echo "casi: identici al riferimento Linux"
echo "== casi in inglese (contro la build Linux)"; LINGUA=en CARTELLA=$B/casi_en bash "$R/tools/regressione/casi.sh" "$B/m688_wine" > "$B/casi_en.txt" 2>&1
diff "$B/casi_en.txt" "$R/engine/build_linux_win/casi_en.txt" && echo "casi en: identici a Linux (impronte e istantanee)"
echo "== rilievo"; CARTELLA=$B/rilievo bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_wine"
echo "== rilievo en"; LINGUA=en CARTELLA=$B/rilievo bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_wine"
echo "== suite"; cp "$B/prove.exe" "$B/prove_win688.exe"
(cd "$R/engine" && WINE_SENZA_X=1 "$W" "$B/prove_win688.exe" > "$B/suite_wine.txt" 2>&1)
grep -E 'test cases:|Status' "$B/suite_wine.txt"; grep -B4 'ERROR' "$B/suite_wine.txt" | grep 'TEST CASE' | sort -u
for t in prove_lingua prove_importatore; do (cd "$R/engine" && WINE_SENZA_X=1 "$W" "$B/$t.exe" 2>&1 | grep -E 'test cases:' | sed "s/^/$t: /"); done
echo "== fine"
} > "$O" 2>&1
