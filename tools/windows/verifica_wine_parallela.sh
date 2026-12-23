#!/bin/bash
# La verifica di verifica_wine.sh divisa in parti indipendenti che girano insieme (docs/32_windows.md): casi e rilievo in
# italiano e in inglese, la suite in 24 quote, prove_lingua, prove_importatore, prove_museo, prove_frecce, prove_menu, con
# la build di sviluppo engine/build_win. I casi si confrontano col riferimento e, in inglese, con quelli dell'ultima
# verifica Linux (tools/re/prove/verifica/casi_en.txt), impronte e istantanee.
# Uso: verifica_wine_parallela.sh [--riprendi] [processi insieme, predefiniti 6]. Riassunto a video, parti in
# engine/build_win/parallela. Non usare wineserver -k mentre gira. Scritto il 23/12/2026.
set -u
R=$(cd "$(dirname "$0")/../.." && pwd); export R
B=$R/engine/build_win; export B
export W=$B/parallela WINE=$R/tools/windows/wine_688.sh WINE_SENZA_X=1
RIPRENDI=no; [ "${1:-}" = --riprendi ] && { RIPRENDI=si; shift; }
INSIEME=${1:-6}
mkdir -p "$W"
if [ $RIPRENDI = no ]; then rm -f "$W"/*.finita; cp "$B/prove.exe" "$W/prove_win688.exe"
else cmp -s "$B/prove.exe" "$W/prove_win688.exe" || { echo "i binari sono cambiati: serve una verifica intera"; exit 1; }; fi
winp() { echo "Z:$(echo "$1" | tr / '\\')"; }; export -f winp
"$WINE" cmd /c ver > /dev/null 2>&1   # il wineserver parte una volta sola, prima delle parti
N=$(cd "$W" && "$WINE" "$W/prove_win688.exe" --count 2>/dev/null | tr -d '\r' | grep -oE '[0-9]+$' | tail -1); export N
[ -n "$N" ] || { echo "prove.exe non parte"; exit 1; }
QUOTE=24; export QUOTE
prova() { # nome, eseguibile, argomenti: cartella di lavoro e TMP propri (le prove usano nomi fissi in TMP)
    local nome=$1 exe=$2; shift 2
    cd "$W/$nome" || exit 1
    "$WINE" cmd /c "set TMP=$(winp "$W/$nome/tmp")&&set TEMP=$(winp "$W/$nome/tmp")&&$(winp "$exe") $*" > "$W/$nome.txt" 2>&1
    echo "rc $?" >> "$W/$nome.txt"
}; export -f prova
parte() {
    nome=$1; [ -f "$W/$nome.finita" ] && return 0; mkdir -p "$W/$nome/tmp"
    case $nome in
        casi_it) CARTELLA=$W/$nome bash "$R/tools/regressione/casi.sh" "$B/m688_wine" > "$W/$nome.txt" 2>&1 ;;
        casi_en) LINGUA=en CARTELLA=$W/$nome bash "$R/tools/regressione/casi.sh" "$B/m688_wine" > "$W/$nome.txt" 2>&1 ;;
        rilievo_it) CARTELLA=$W/$nome bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_wine" > "$W/$nome.txt" 2>&1 ;;
        rilievo_en) LINGUA=en CARTELLA=$W/$nome bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_wine" > "$W/$nome.txt" 2>&1 ;;
        suite_*) k=${nome#suite_}; prova "$nome" "$W/prove_win688.exe" --first=$(( (k - 1) * N / QUOTE + 1 )) --last=$(( k * N / QUOTE )) ;;
        *) prova "$nome" "$B/$nome.exe" ;;
    esac
    touch "$W/$nome.finita"
    case $nome in suite_*|prove_*) tail -1 "$W/$nome.txt" | grep -q '^rc 0' || { echo "  $(date +%T) NON RIUSCITA $nome: $(tail -1 "$W/$nome.txt")"; return 0; } ;; esac
    echo "  $(date +%T) finita $nome"
}; export -f parte
{ echo rilievo_it; echo rilievo_en; echo casi_it; echo casi_en; for k in $(seq $QUOTE); do echo suite_$k; done
  for p in lingua importatore museo frecce menu; do echo prove_$p; done; } | xargs -P "$INSIEME" -I{} bash -c 'parte {}'
echo "== esito"
echo "casi it: $(diff "$R/tools/regressione/riferimento.txt" "$W/casi_it.txt" | grep -c '^>') righe diverse dal riferimento Linux"
echo "casi en: $(diff "$R/tools/re/prove/verifica/casi_en.txt" "$W/casi_en.txt" | grep -c '^>') righe diverse da Linux (impronte e istantanee)"
for l in it en; do echo "rilievo $l: $(head -1 "$W/rilievo_$l.txt")"; done
echo "suite: $N casi in $QUOTE quote, verdi $(grep -l '^rc 0' "$W"/suite_[0-9]*.txt | wc -l); asserzioni $(cat "$W"/suite_[0-9]*.txt | tr -d '\r' | awk '/assertions:/ {p+=$5; f+=$8} END {print p" passate, "f" fallite"}')"
grep -hE 'ERROR:' "$W"/suite_[0-9]*.txt "$W"/prove_*.txt | sort -u | head -20
for p in prove_lingua prove_importatore prove_museo prove_frecce prove_menu; do echo "$p: $(tail -1 "$W/$p.txt") $(tr -d '\r' < "$W/$p.txt" | grep 'test cases')"; done
echo "== fine $(date +%T)"
