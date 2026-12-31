#!/bin/bash
# Gioco e prove con la Radio dell'Alfa, a fianco della build principale (che intanto serve a una verifica): ricompila solo i
# file che vedono radio_larga.hpp o sono cambiati, li collega agli oggetti gia' fatti. Dati: una copia a collegamenti con il
# nuovo .con e le traduzioni.   affianco.sh <cartella>   ->  <cartella>/{melchior688,prove}, <cartella>/dati
set -e
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; mkdir -p "$D/o"; D=$(cd "$D" && pwd); B=$R/engine/build-principale; QUANTI=${QUANTI:-5}
# i dati
V=$(readlink -f "$R/data/motore"); rm -rf "$D/data" "$D/dati"; mkdir -p "$D/data/motore/consolle" "$D/data/motore/lingua/en"
# accanto a motore vogliono stare anche suoni, teatri, missioni e basi: senza data/suoni il modello acustico cambia in silenzio
for f in "$R"/data/*; do [[ $(basename "$f") == motore ]] || ln -s "$f" "$D/data/"; done; ln -s data/motore "$D/dati"
for f in "$V"/*; do n=$(basename "$f"); [[ $n == consolle || $n == lingua ]] || ln -s "$f" "$D/dati/$n"; done
for f in "$V"/consolle/*; do ln -s "$f" "$D/dati/consolle/"; done; ln -sf "$CON" "$D/dati/consolle/radio_alfa.con"
for f in "$V"/lingua/*; do n=$(basename "$f"); [[ $n == en ]] || ln -s "$f" "$D/dati/lingua/$n"; done
for f in "$V"/lingua/en/*; do ln -s "$f" "$D/dati/lingua/en/"; done
rm "$D/dati/lingua/en/codice_app.tsv"; cat "$V/lingua/en/codice_app.tsv" "$R/tools/re/prove/molnija/traduzioni.tsv" > "$D/dati/lingua/en/codice_app.tsv"
cd "$B"
for t in melchior688 prove; do
  ninja -t commands $t > "$D/$t.comandi"
  : > "$D/$t.fare"; : > "$D/$t.sost"
  ninja -t deps | awk -v t="$t" '/: #deps/ {o=$1; sub(":$","",o)} /radio_larga(_posti)?\.hpp/ && index(o,"CMakeFiles/" t ".dir/") {print o}' | sort -u > "$D/$t.oggetti"
  while read -r o; do
    n=$t.$(basename "$o"); c=$(grep -F -- "-o $o " "$D/$t.comandi" | head -1)
    c=${c//-o $o /-o $D/o/$n }; c=$(sed -E 's/ -MF [^ ]*//; s/ -MT [^ ]*//; s/ -MD//' <<< "$c"); c=${c//$R\/engine\/..\/data\/motore/$D/data/motore}; c=$(sed -E "s#[^\"= ]*/engine/\.\./data/motore#$D/data/motore#g" <<< "$c")
    echo "[[ $D/o/$n -nt $R/engine/app/radio_larga.hpp && $D/o/$n -nt ${c##* } ]] || { $c || echo NONRIUSCITO $n; }" >> "$D/$t.fare"
    echo "$o $D/o/$n" >> "$D/$t.sost"
  done < "$D/$t.oggetti"
  # il file nuovo dell'app, e per le prove anche il suo test
  c=$(grep -F "app/manovra_larga_alfa.cpp" "$D/$t.comandi" | grep -F "CMakeFiles/$t.dir/" | head -1); o=$(grep -oE -- '-o [^ ]+' <<< "$c" | cut -c4-)
  c=${c//-o $o /-o $D/o/$t.radio_larga_alfa.o }; c=$(sed -E 's/ -MF [^ ]*//; s/ -MT [^ ]*//; s/ -MD//; s/manovra_larga_alfa\.cpp/radio_larga_alfa.cpp/g' <<< "$c")
  echo "$c || echo NONRIUSCITO radio_larga_alfa" >> "$D/$t.fare"; NUOVI="$D/o/$t.radio_larga_alfa.o"
  if [[ $t == prove ]]; then
    c=$(grep -F "test/prove_manovra_alfa.cpp" "$D/$t.comandi" | head -1); o=$(grep -oE -- '-o [^ ]+' <<< "$c" | cut -c4-)
    c=${c//-o $o /-o $D/o/prove_radio_alfa.o }; c=$(sed -E "s/ -MF [^ ]*//; s/ -MT [^ ]*//; s/ -MD//; s/prove_manovra_alfa\.cpp/prove_radio_alfa.cpp/g; s#[^\"= ]*/engine/\.\./data/motore#$D/data/motore#g" <<< "$c")
    echo "$c || echo NONRIUSCITO prove_radio_alfa" >> "$D/$t.fare"; NUOVI="$NUOVI $D/o/prove_radio_alfa.o"
  fi
  echo "$t: $(wc -l < "$D/$t.fare") file"
  tr '\n' '\0' < "$D/$t.fare" | xargs -0 -P "$QUANTI" -I{} nice bash -c '{}' 2>&1 | grep -E 'error|NONRIUSCITO' && exit 1
  l=$(tail -1 "$D/$t.comandi")
  while read -r a b; do l=${l// $a / $b }; done < "$D/$t.sost"
  l=$(sed -E "s# -o $t # $NUOVI -o $D/$t #" <<< "$l"); l=${l%%&& cd *}
  echo "$l" > "$D/$t.collega"; bash -c "$l"; ls -la "$D/$t"
done
