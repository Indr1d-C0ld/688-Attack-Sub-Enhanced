#!/bin/bash
# Il controllo della terraferma (24/11/2026): ogni missione della libreria e scena originale sui semi 1-2, le scene di prova
# sul seme 1, 7200 s col traffico; la posizione di ogni unita' ogni 10 minuti (SONDA_POSIZIONI). Segnala una nave con meno
# di 3 m d'acqua sotto o un sottomarino sotto il fondo. Uso: terra.sh ETICHETTA [BINARIO]
R=/home/randolph/Claude/melchior-688; E=$R/engine; T=$R/tools/re/prove/sonarista_b
BIN=${2:-$E/build_sonar/sonda/melchior688_sonda}; O=$T/esiti/terra_$1
export LD_LIBRARY_PATH=$R/tools/deps/sysroot/usr/lib/x86_64-linux-gnu
rm -rf "$O"; mkdir -p "$O"; cd "$E" || exit 1
ist=$(seq -s, 600 600 7200)
una() { local lib; lib=$(df --output=avail -k /home | tail -1); if [ "$lib" -lt 15728640 ]; then echo "SPAZIO: sotto 15 GB, salto $*" >> "$O/spazio.txt"; return; fi; local mi=$1 se=$2 extra=$3; local n; n=$(echo "${mi}_${se}" | tr '/' '_')
  SONDA_POSIZIONI=1 SONDA_ISTANTI="$ist" SONDA_USCITA="$O/$n.tsv" SONDA_SCENA="$mi" SONDA_SEME="$se" nice -n 15 "$BIN" --missione "$mi" --secondi 7202 \
      --seme "$se" --regola simulazione --traffico si --stazione 4 $extra --istantanea "$O/$n.bmp" > /dev/null 2> "$O/$n.err"
  rm -f "$O/$n.bmp"; grep -v '^pos' "$O/$n.tsv" > /dev/null; awk -F'\t' '$1=="pos"' "$O/$n.tsv" > "$O/$n.pos"; rm -f "$O/$n.tsv"; }
export -f una; export O BIN LD_LIBRARY_PATH ist
{ for se in 1 2; do for f in $R/data/missioni/libreria/LIB_*.lua; do echo "libreria/$(basename "$f" .lua) $se"; done
                    for f in $R/data/missioni/SCENE*.lua; do echo "$(basename "$f" .lua) $se"; done; done
  for f in $R/data/missioni/prove/PROVA_*.lua; do echo "prove/$(basename "$f" .lua) 1"; done; } | xargs -P ${P:-5} -L 1 bash -c 'una "$@"' _
find "$O" -name '*.err' -empty -delete
echo "corse $(ls "$O"/*.pos | wc -l), errori $(ls "$O"/*.err 2>/dev/null | wc -l)"
cat "$O"/*.pos | awk -F'\t' '$10!="inf" && (($6=="nave" && $10+0 < 3) || ($6=="sottomarino" && $10+0 < $9+0))' > "$O/su_terra.txt"
echo "righe su terra: $(wc -l < "$O/su_terra.txt")"; cut -f2,4,5,6 "$O/su_terra.txt" | sort | uniq -c | sort -rn | head -30
