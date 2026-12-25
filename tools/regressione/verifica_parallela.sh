#!/bin/bash
# La stessa verifica di verifica_completa.sh e verifica_lingue.sh (casi, rilievo del Classico, suite, partite sandbox, in
# italiano e in inglese, prove di contorno, catalogo, manuale), con le parti indipendenti in parallelo: ognuna ha la sua
# cartella di lavoro. In piu' confronta le impronte delle 72 partite sandbox con quelle della verifica precedente.
# Uso: verifica_parallela.sh [--senza-build|--riprendi] [processi insieme, predefiniti 6]. --riprendi: dopo
# un'interruzione rifa' solo le parti non finite, e solo se i binari sono gli stessi. Scritto il 22/12/2026 (principale).
set -u
R=$(cd "$(dirname "$0")/../.." && pwd); export R
B=$R/engine/build-principale; export B
P=${VERIFICA:-$R/tools/re/prove/verifica}; export P   # VERIFICA=cartella: due verifiche insieme non si scrivono addosso
export PATH=$R/tools/venv/bin:$PATH
# senza, prove_museo, prove_frecce e prove_menu non partono (rc 127, libsndio): visto il 23/12/2026
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
BUILD=si; RIPRENDI=no
[ "${1:-}" = --senza-build ] && { BUILD=no; shift; }
[ "${1:-}" = --riprendi ] && { BUILD=no; RIPRENDI=si; shift; }
INSIEME=${1:-6}
W=$P/parallela; export W
mkdir -p "$W" "$B/tmp"
if [ $BUILD = si ]; then
  TMPDIR=$B/tmp cmake --build "$B" --clean-first -j6 > "$P/build.log" 2>&1 || { echo "build fallita"; tail -30 "$P/build.log"; exit 1; }
  echo "build finita alle $(date +%T), avvisi: $(grep -c 'warning:' "$P/build.log")"
fi
if [ $RIPRENDI = si ]; then
  cmp -s "$B/melchior688" "$P/m688.verifica" && cmp -s "$B/prove" "$W/prove_688" || { echo "i binari sono cambiati: serve una verifica intera"; exit 1; }
else
  rm -f "$W"/*.finita; cp "$B/melchior688" "$P/m688.verifica"; cp "$B/prove" "$W/prove_688"
fi
N=$("$W/prove_688" --count | grep -oE '[0-9]+$' | tail -1); export N
QUOTE=8; export QUOTE
[ $RIPRENDI = no ] && [ -f "$P/scene.txt" ] && grep '^== ' "$P/scene.txt" | sort > "$W/scene_prima.txt"
parte() {
  nome=$1; [ -f "$W/$nome.finita" ] && return 0; mkdir -p "$W/$nome/tmp"; export TMPDIR=$W/$nome/tmp
  cd "$R/engine" || exit 1
  case $nome in
    casi_it) CARTELLA=$W/$nome bash "$R/tools/regressione/casi.sh" "$P/m688.verifica" > "$P/casi.txt" 2>&1 ;;
    casi_en) LINGUA=en CARTELLA=$W/$nome bash "$R/tools/regressione/casi.sh" "$P/m688.verifica" > "$P/casi_en.txt" 2>&1 ;;
    rilievo_it) CARTELLA=$W/$nome bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni" > "$W/$nome.txt" 2>&1 ;;
    rilievo_en) LINGUA=en CARTELLA=$W/$nome bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni" > "$W/$nome.txt" 2>&1 ;;
    scene_*) l=${nome#scene_}; seme=${l#*_}; l=${l%_*}; [ "$l" = en ] && export LINGUA=en
             SEMI=$seme CARTELLA=$W/$nome bash "$R/tools/regressione/sandbox_scene.sh" "$P/m688.verifica" 3600 > "$W/$nome.txt" 2>&1 ;;
    suite_*) k=${nome#suite_}; cd "$W/$nome" || exit 1
             "$W/prove_688" --first=$(( (k - 1) * N / QUOTE + 1 )) --last=$(( k * N / QUOTE )) > "$W/$nome.txt" 2>&1; echo "rc $?" >> "$W/$nome.txt" ;;
    *) cd "$W/$nome" || exit 1; "$B/$nome" > "$W/$nome.txt" 2>&1; echo "rc $?" >> "$W/$nome.txt" ;;
  esac
  touch "$W/$nome.finita"
  # una prova che non parte o non passa si deve vedere subito, non solo nel riepilogo
  case $nome in suite_*|prove_*) tail -1 "$W/$nome.txt" | grep -q '^rc 0$' || { echo "  $(date +%T) NON RIUSCITA $nome: $(tail -1 "$W/$nome.txt")"; return 0; } ;; esac
  echo "  $(date +%T) finita $nome"
}
export -f parte
{ echo rilievo_it; echo rilievo_en; for s in 1 2 3; do echo scene_it_$s; echo scene_en_$s; done
  for k in $(seq $QUOTE); do echo suite_$k; done; echo casi_it; echo casi_en
  echo prove_lingua; echo prove_importatore; echo prove_museo; echo prove_frecce; echo prove_menu; } | xargs -P "$INSIEME" -I{} bash -c 'parte {}'
echo "== esito"
diff "$R/tools/regressione/riferimento.txt" "$P/casi.txt" > "$P/casi.diff"; echo "casi: diff rc $? ($(wc -l < "$P/casi.diff") righe)"
diff <(grep -o 'impronta [0-9a-f]*' "$P/casi.txt") <(grep -o 'impronta [0-9a-f]*' "$P/casi_en.txt") > "$P/impronte_en.diff"
echo "casi en: impronte diverse dall'italiano: $(grep -c '^>' "$P/impronte_en.diff")"
for l in it en; do echo "rilievo $l: $(head -1 "$W/rilievo_$l.txt")"
  f=$P/scene.txt; [ $l = en ] && f=$P/scene_en.txt
  cat "$W"/scene_${l}_[123].txt > "$f"
  echo "scene $l: $(grep -c '^== ' "$f") partite, $(grep '^== ' "$f" | grep -vc 'uscita 0,') con uscita diversa da 0"; done
[ -f "$W/scene_prima.txt" ] && for l in it en; do f=$P/scene.txt; [ $l = en ] && f=$P/scene_en.txt
  echo "scene $l: impronte diverse dalla verifica precedente: $(grep '^== ' "$f" | sort | diff "$W/scene_prima.txt" - | grep -c '^>')"; done
# doctest scrive in ogni quota tutti i casi del filtro: contano le quote verdi e la somma delle asserzioni
echo "suite: $N casi in $QUOTE quote, verdi $(grep -l '^rc 0' "$W"/suite_[0-9]*.txt | wc -l); asserzioni $(cat "$W"/suite_[0-9]*.txt | awk '/assertions:/ {p+=$5; f+=$8} END {print p" passate, "f" fallite"}')"
grep -hE 'ERROR:' "$W"/suite_[0-9]*.txt | sort -u | head -20
for p in prove_lingua prove_importatore prove_museo prove_frecce prove_menu; do echo "$p: $(tail -1 "$W/$p.txt") $(grep 'test cases' "$W/$p.txt")"; done
cd "$R" && python -I tools/lingua/catalogo.py --controlla > "$P/catalogo.txt" 2>&1; echo "catalogo: rc $? ($(tail -1 "$P/catalogo.txt"))"
for l in it en; do python -I tools/pipeline/manuale.py --lingua $l --controlla > "$P/manuale_controlla_$l.txt" 2>&1; echo "manuale $l: rc $?"; done
echo "== fine $(date +%T)"
