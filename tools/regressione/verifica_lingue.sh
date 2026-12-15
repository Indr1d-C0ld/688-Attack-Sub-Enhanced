#!/bin/bash
# Verifica in inglese, dopo verifica_completa.sh (che fa la build pulita di engine/build-principale e l'italiano).
# Scritto il 14/12/2026 (principale), quando la traduzione inglese e' entrata nel progetto (docs/31_traduzione_inglese.md).
# - casi in inglese: le impronte devono essere quelle dell'italiano (le istantanee cambiano, perche' cambia il testo);
# - rilievo del Classico in inglese: 0/110;
# - scene sandbox in inglese: tutte con uscita 0;
# - prove_lingua e prove_importatore; catalogo.py --controlla; manuale.py --controlla.
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
B=$R/engine/build-principale
P=$R/tools/re/prove/verifica
mkdir -p "$P/regressione_en" "$B/tmp"
export PATH=$R/tools/venv/bin:$PATH TMPDIR=$B/tmp
cmake --build "$B" -j6 --target prove_lingua prove_importatore > "$P/build_lingue.log" 2>&1 || { echo "build prove fallita"; tail -20 "$P/build_lingue.log"; exit 1; }
cd "$R/engine"
LINGUA=en CARTELLA=$P/regressione_en bash "$R/tools/regressione/casi.sh" "$P/m688.verifica" > "$P/casi_en.txt" 2>&1
diff <(grep -o 'impronta [0-9a-f]*' "$P/casi.txt") <(grep -o 'impronta [0-9a-f]*' "$P/casi_en.txt") > "$P/impronte_en.diff"
echo "casi en: impronte diverse dall'italiano: $(grep -c '^>' "$P/impronte_en.diff")"
LINGUA=en bash "$R/tools/regressione/rilievo_classico.sh" "$B/rilievo_missioni" 2>&1 | tail -3
LINGUA=en bash "$R/tools/regressione/sandbox_scene.sh" "$P/m688.verifica" 3600 > "$P/scene_en.txt" 2>&1
echo "scene en: $(grep -c '^== ' "$P/scene_en.txt") partite, $(grep '^== ' "$P/scene_en.txt" | grep -vc 'uscita 0,') con uscita diversa da 0"
mkdir -p "$P/suite/tmp"
for p in prove_lingua prove_importatore; do
  (cd "$P/suite" && TMPDIR=$P/suite/tmp "$B/$p" > "$P/suite/$p.txt" 2>&1; echo "$p: rc $? $(grep 'test cases' $p.txt)")
done
cd "$R" && python -I tools/lingua/catalogo.py --controlla > "$P/catalogo.txt" 2>&1; echo "catalogo --controlla: rc $? ($(tail -1 "$P/catalogo.txt"))"
python -I tools/pipeline/manuale.py --controlla > "$P/manuale_controlla.txt" 2>&1; echo "manuale --controlla: rc $?"
