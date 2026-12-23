#!/bin/bash
# Verifica i quattro pacchetti di una data: Linux privato e base nell'isola (verifica_pacchetto.sh), poi Windows privato e
# base sotto Wine (verifica_pacchetto_windows.sh), con le tracce della serie S confrontate con quelle Linux. I due sistemi
# girano insieme, i pacchetti di uno stesso sistema in fila; tutto con nice. Uso: verifica_pacchetti.sh AAAA-MM-GG
# Registri in rilascio/.verifica_{privato,base,win_privato,win_base}.log; rilascio/.verifica.log finisce con «== fine».
# Si lancia da ~/Claude/melchior-688: l'isola nasconde /home/randolph e la cartella di verifica deve starci dentro.
# Scritto il 23/12/2026.
set -u
D=${1:?AAAA-MM-GG}
R=$HOME/Claude/melchior-688
V=$R/.verifica-688-$D; N=$R/rilascio/melchior688-anteprima-$D
[ -e "$V" ] && { echo "esiste gia': $V"; exit 1; }
mkdir -p "$V"; O=$R/rilascio/.verifica.log; : > "$O"
una() { local n=$1; shift; nice "$@" > "$R/rilascio/.verifica_$n.log" 2>&1; echo "$(date +%T) $n: rc $?" >> "$O"; }
{ una privato bash "$R/tools/rilascio/verifica_pacchetto.sh" "$N-linux-x86_64-PRIVATO.tar.xz" "$V/privato"
  una base bash "$R/tools/rilascio/verifica_pacchetto.sh" "$N-linux-x86_64.tar.xz" "$V/base"; } &
{ until grep -q ' privato: ' "$O"; do sleep 5; done   # servono le tracce Linux della serie S
  export TRACCE_LINUX=$V/privato/uscite/serieS
  una win_privato bash "$R/tools/rilascio/verifica_pacchetto_windows.sh" "$N-windows-x86_64-PRIVATO.zip" "$V/win_privato"
  una win_base bash "$R/tools/rilascio/verifica_pacchetto_windows.sh" "$N-windows-x86_64.zip" "$V/win_base"; } &
wait; echo "$(date +%T) == fine" >> "$O"
