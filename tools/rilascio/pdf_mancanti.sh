#!/bin/bash
# Stampa i volumi del manuale che mancano, uno alla volta, staccata dalla sessione. Uso: pdf_mancanti.sh USCITA "it 3" "en 2" ...
# Registro in USCITA/stampa.log, che finisce con «== fine» o «== FALLITA». Scritto il 31/12/2026.
cd "$(dirname "$0")/../.." || exit 1
D=$1; shift; O=$D/stampa.log; : > "$O"; rc=0
for x in "$@"; do set -- $x; u=$D; [ "$1" = en ] && u=$D/en
  nice tools/venv/bin/python tools/pipeline/manuale_pdf.py --lingua "$1" --volume "$2" --uscita "$u" >> "$O" 2>&1 || { rc=1; echo "$x: NON RIUSCITA" >> "$O"; }
done
[ $rc = 0 ] && echo "== fine" >> "$O" || echo "== FALLITA" >> "$O"
