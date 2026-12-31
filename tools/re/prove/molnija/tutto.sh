#!/bin/bash
# rifa' il .con di prova e le anteprime: tutto.sh <cartella> [modo ...]
Q=$(dirname "$0"); S=$1; shift
bash "$Q/prova.sh" "$S" con && cp "$S/radio_alfa.con" "$S/dati/consolle/" && bash "$Q/finta.sh" "$S" "$@"
