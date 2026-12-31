#!/bin/bash
# Dalla compilazione alle prove, staccato dalla sessione: aspetta compila_rilascio.sh, compone i quattro pacchetti di una
# data, li verifica (verifica_pacchetti.sh) e poi lancia la verifica sotto Wine. Non pubblica niente.
# Uso: setsid nohup prepara_tutto.sh AAAA-MM-GG &   Registro in rilascio/.prepara.log, che finisce con «== fine» o
# «== FALLITA». Si puo' rilanciare: salta quello che c'e' gia'. Scritto il 31/12/2026 (v0.7.0).
set -u
D=${1:?AAAA-MM-GG}
R=$HOME/Claude/melchior-688; cd "$R" || exit 1
O=rilascio/.prepara.log; N=rilascio/melchior688-anteprima-$D
dice() { echo "$(date +%T) $*" >> "$O"; }
fallita() { dice "$*"; dice "== FALLITA"; exit 1; }
dice inizio
until grep -qE '== (fine|FALLITA)' rilascio/.compila.log; do sleep 15; done
grep -q '== fine' rilascio/.compila.log || fallita "compilazione non riuscita"
dice "compilazione finita"
fa() { # nome del registro, file atteso, comando...
    local n=$1 f=$2; shift 2
    [ -f "$f.sha256" ] && { dice "$n: c'e' gia'"; return 0; }
    nice env "$@" > "rilascio/.pacchetto_$n.log" 2>&1 || fallita "$n: rc $?"
    dice "$n: fatto, $(( $(stat -c %s "$f") / 1000000 )) MB"
}
L=engine/build_importatore_rel/melchior688; W=engine/build_win_rel/melchior688.exe
fa privato "$N-linux-x86_64-PRIVATO.tar.xz" BASE=no bash tools/rilascio/pacchetto_linux.sh "$L" "$D"
fa win_privato "$N-windows-x86_64-PRIVATO.zip" BASE=no bash tools/rilascio/pacchetto_windows.sh "$W" "$D"
fa base "$N-linux-x86_64.tar.xz" BASE=si bash tools/rilascio/pacchetto_linux.sh "$L" "$D"
fa win_base "$N-windows-x86_64.zip" BASE=si bash tools/rilascio/pacchetto_windows.sh "$W" "$D"
[ -d ".verifica-688-$D" ] || bash tools/rilascio/verifica_pacchetti.sh "$D"
dice "pacchetti verificati: $(grep -v '== fine' rilascio/.verifica.log | tr '\n' ';')"
nice bash tools/windows/verifica_wine_parallela.sh 6 > rilascio/.verifica_wine.log 2>&1
dice "Wine: rc $?"
dice "== fine"
