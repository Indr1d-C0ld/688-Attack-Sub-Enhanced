#!/bin/bash
# Gioco e prove con la Radio e lo Stato dell'Alfa, a fianco della build principale (che intanto serve a una verifica): ricompila solo i
# file che vedono radio_larga.hpp o stato_largo.hpp, li collega agli oggetti gia' fatti. Dati: una copia a collegamenti con il
# nuovo .con e le traduzioni.   affianco.sh <cartella>   ->  <cartella>/{melchior688,prove}, <cartella>/dati
set -e
R=$(cd "$(dirname "$0")/../../../.." && pwd); D=$1; mkdir -p "$D/o"; D=$(cd "$D" && pwd); B=$R/engine/build-principale; QUANTI=${QUANTI:-5}
# i dati
V=$(readlink -f "$R/data/motore"); rm -rf "$D/data" "$D/dati"; mkdir -p "$D/data/motore/consolle" "$D/data/motore/lingua/en"
# accanto a motore vogliono stare anche suoni, teatri, missioni e basi: senza data/suoni il modello acustico cambia in silenzio
for f in "$R"/data/*; do [[ $(basename "$f") == motore ]] || ln -s "$f" "$D/data/"; done; ln -s data/motore "$D/dati"
for f in "$V"/*; do n=$(basename "$f"); [[ $n == consolle || $n == lingua ]] || ln -s "$f" "$D/dati/$n"; done
for f in "$V"/consolle/*; do ln -s "$f" "$D/dati/consolle/"; done; for c in $CON; do ln -sf "$c" "$D/dati/consolle/"; done
for f in "$V"/lingua/*; do n=$(basename "$f"); [[ $n == en ]] || ln -s "$f" "$D/dati/lingua/$n"; done
for f in "$V"/lingua/en/*; do ln -s "$f" "$D/dati/lingua/en/"; done
rm "$D/dati/lingua/en/codice_app.tsv"; cat "$V/lingua/en/codice_app.tsv" "$R"/tools/re/prove/{molnija,ritm}/traduzioni.tsv > "$D/dati/lingua/en/codice_app.tsv"
cd "$B"
for t in melchior688 prove; do
  ninja -t commands $t > "$D/$t.comandi"
  : > "$D/$t.fare"; : > "$D/$t.sost"
  ninja -t deps | awk -v t="$t" '/: #deps/ {o=$1; sub(":$","",o)} /(radio_larga|stato_largo)(_posti)?\.hpp/ && index(o,"CMakeFiles/" t ".dir/") {print o}' | sort -u > "$D/$t.oggetti"
  while read -r o; do
    n=$t.$(basename "$o"); c=$(grep -F -- "-o $o " "$D/$t.comandi" | head -1)
    c=${c//-o $o /-o $D/o/$n }; c=$(sed -E 's/ -MF [^ ]*//; s/ -MT [^ ]*//; s/ -MD//' <<< "$c"); c=${c//$R\/engine\/..\/data\/motore/$D/data/motore}; c=$(sed -E "s#[^\"= ]*/engine/\.\./data/motore#$D/data/motore#g" <<< "$c")
    echo "[[ $D/o/$n -nt $R/engine/app/radio_larga.hpp && $D/o/$n -nt $R/engine/app/stato_largo.hpp && $D/o/$n -nt ${c##* } ]] && { ! grep -q stato_alfa_posti ${c##* } || [[ $D/o/$n -nt $R/engine/app/stato_alfa_posti.hpp ]]; } || { $c || echo NONRIUSCITO $n; }" >> "$D/$t.fare"
    echo "$o $D/o/$n" >> "$D/$t.sost"
  done < "$D/$t.oggetti"
  # i file nuovi dell'app, e per le prove anche i loro test
  NUOVI=
  nuovo() {   # il file gia' in build da cui prendere il comando, il nuovo
    local c o n=$t.$(basename "$2").o
    c=$(grep -F "$1.cpp" "$D/$t.comandi" | grep -F "CMakeFiles/$t.dir/" | head -1); o=$(grep -oE -- '-o [^ ]+' <<< "$c" | cut -c4-)
    c=${c//-o $o /-o $D/o/$n }; c=${c//$1.cpp/$2.cpp}; c=$(sed -E "s/ -MF [^ ]*//; s/ -MT [^ ]*//; s/ -MD//; s#[^\"= ]*/engine/\.\./data/motore#$D/data/motore#g" <<< "$c")
    echo "[[ $D/o/$n -nt $R/engine/$2.cpp && $D/o/$n -nt $R/engine/app/stato_largo.hpp && $D/o/$n -nt $R/engine/app/stato_alfa_posti.hpp ]] || { $c || echo NONRIUSCITO $n; }" >> "$D/$t.fare"; NUOVI="$NUOVI $D/o/$n"
  }
  nuovo app/manovra_larga_alfa app/radio_larga_alfa; nuovo app/manovra_larga_alfa app/stato_largo_alfa
  [[ $t != prove ]] || { nuovo test/prove_manovra_alfa test/prove_radio_alfa; nuovo test/prove_manovra_alfa test/prove_stato_alfa; }
  echo "$t: $(wc -l < "$D/$t.fare") file"
  tr '\n' '\0' < "$D/$t.fare" | xargs -0 -P "$QUANTI" -I{} nice bash -c '{}' 2>&1 | grep -E 'error|NONRIUSCITO' && exit 1
  l=$(tail -1 "$D/$t.comandi")
  while read -r a b; do l=${l// $a / $b }; done < "$D/$t.sost"
  l=$(sed -E "s# -o $t # $NUOVI -o $D/$t #" <<< "$l"); l=${l%%&& cd *}
  echo "$l" > "$D/$t.collega"; bash -c "$l"; ls -la "$D/$t"
done
