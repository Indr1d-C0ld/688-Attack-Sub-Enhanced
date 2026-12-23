#!/bin/bash
# Verifica di un pacchetto Windows (tools/rilascio/pacchetto_windows.sh) sotto Wine: lo estrae in una cartella pulita su
# disco e lo prova solo con le DLL che ha dentro (WINEPATH vuota), con una casa di prova vuota (XDG_DATA_HOME).
# Uso: verifica_pacchetto_windows.sh ZIP CARTELLA (la cartella non deve esistere). Scritto il 23/12/2026 (v0.5.1), dalle
# prove fatte a mano il 15/12/2026 (docs/32_windows.md §4). Il gemello Linux e' verifica_pacchetto.sh.
#   0. lo sha256 dello zip e le impronte: nel base nessun file del 1989, nel privato tutti quelli attesi;
#   0b. solo nel base: importazione dalla copia del gioco (ORIGINALE, predefinito original-game/688_attack_sub.zip);
#   1. casi in italiano (riferimento.txt) e in inglese (tools/re/prove/verifica/casi_en.txt, l'ultima verifica Linux);
#   2. le schermate; il menu con la musica FM (driver audio disk: il file non deve essere muto);
#   3. le serie S e A; con TRACCE_LINUX=cartella le tracce della serie S si confrontano byte per byte con quelle Linux;
#   4. il pacchetto non deve cambiare: stessi file e stesse impronte di prima.
# Le parti 1-3 girano insieme.
set -u
R=$(cd "$(dirname "$0")/../.." && pwd)
Z=$(readlink -f "${1:?uso: verifica_pacchetto_windows.sh ZIP CARTELLA}"); V=${2:?CARTELLA}
[ -e "$V" ] && { echo "esiste gia': $V"; exit 1; }
mkdir -p "$V"/{estratto,casa,uscite} && V=$(cd "$V" && pwd) || exit 1
case "$V" in /tmp/*) echo "non in /tmp (tmpfs): $V"; exit 1;; esac
winp() { echo "Z:$(echo "$1" | tr / '\\')"; }
export WINE_SENZA_X=1 WINEPATH= XDG_DATA_HOME; XDG_DATA_HOME=$(winp "$V/casa")
W=$R/tools/windows/wine_688.sh
(cd "$(dirname "$Z")" && sha256sum -c "$(basename "$Z").sha256") || exit 1
python3 -I -c 'import sys, zipfile; zipfile.ZipFile(sys.argv[1]).extractall(sys.argv[2])' "$Z" "$V/estratto" || exit 1
P=$(ls -d "$V"/estratto/*/ | head -1); P=${P%/}
impronte() { (cd "$P" && find . -type f -print0 | sort -z | xargs -0 sha256sum); }
impronte > "$V/prima.txt"
BASE=0; [ -e "$P/data/motore/palette/giorno.pal" ] || BASE=1
echo "=== 0. $(basename "$P"): $(wc -l < "$V/prima.txt") file"
python3 -I - "$R" "$V/prima.txt" "$BASE" <<'PY'
import sys, tomllib
R, elenco, base = sys.argv[1], sys.argv[2], sys.argv[3] == '1'
att = tomllib.load(open(f'{R}/data/motore/importazione/attesi.toml', 'rb'))['file']
proibite = {a['sha256']: a['percorso'] for a in att}
for v in tomllib.load(open(f'{R}/data/motore/importazione/versioni.toml', 'rb'))['versione']:
    for n, h in v['sha256'].items(): proibite[h] = n
trovati = [r for r in open(elenco, encoding='utf-8') if r.split()[0].lstrip('\\') in proibite]
giusto = not trovati if base else len(trovati) == len(att)
print(f'  pacchetto {"BASE" if base else "PRIVATO"}: file del 1989 {len(trovati)} (attesi {0 if base else len(att)}): {"OK" if giusto else "NON VA"}')
PY
printf '#!/bin/bash\nexec "%s" "%s" "$@"\n' "$W" "$P/bin/melchior688.exe" > "$V/gioco"; chmod +x "$V/gioco"
if [ $BASE = 1 ]; then
    O=${ORIGINALE:-$R/original-game/688_attack_sub.zip}
    mkdir -p "$V/copia è qui" && cp -r "$O" "$V/copia è qui/" || exit 1   # lo spazio e l'accento sono voluti
    (cd "$V/uscite" && "$V/gioco" --importa "$(winp "$V/copia è qui/$(basename "$O")")" > "$V/importazione.txt" 2>&1; echo "=== 0b. importazione: rc $?, $(tr -d '\r' < "$V/importazione.txt" | tail -1)")
fi
U=$V/uscite
casi() { # it|en, riferimento
    local l=$1; mkdir -p "$V/casi_$l"; [ $l = en ] && export LINGUA=en
    CARTELLA=$V/casi_$l bash "$R/tools/regressione/casi.sh" "$V/gioco" > "$V/casi_$l.txt" 2>&1
    echo "  casi $l: $(diff "$2" "$V/casi_$l.txt" | grep -c '^>') righe diverse da Linux ($(grep -c impronta "$V/casi_$l.txt") partite)"
}
schermata() { local n=$1; shift; (cd "$U" && "$V/gioco" "$@" --istantanea "$(winp "$U/$n.bmp")" > "$U/$n.txt" 2>&1); echo "  $n: rc $?$( [ -s "$U/$n.bmp" ] || echo ', NESSUNA ISTANTANEA')"; }
schermate() {
    schermata menu --menu
    schermata rapide --menu --schermata scelta-rapida
    schermata museo --schermata museo
    schermata enciclopedia --schermata museo --voce sottomarino.los_angeles --evento 1
    schermata albo --schermata albo
    schermata fascicolo --schermata fascicolo
    schermata classico --missione SCENE1A --secondi 120 --stazione 8
    schermata briefing --missione SCENE5A --regola simulazione --schermata briefing
    schermata briefing_en --lingua en --missione SCENE5A --regola simulazione --schermata briefing
    schermata siluri --missione SCENE1A --regola simulazione --schermata siluri
    schermata debriefing --missione SCENE1A --regola simulazione --secondi 300 --schermata debriefing
    schermata "nome è accentato" --missione SCENE1A --secondi 5 --stazione 4
}
musica() {   # il menu per 70 s (25 non bastano a macchina carica: 23/12/2026, privato muto per errore) con l'audio su file: poi si ferma con timeout (rc 124 e' giusto)
    (cd "$U" && SDL_VIDEO_DRIVER=offscreen SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE=$(winp "$U/menu.raw") timeout 70 "$V/gioco" --menu > "$U/musica.txt" 2>&1)
    python3 -I - "$U/menu.raw" <<'PY'
import array, os, sys
p = sys.argv[1]
if not os.path.exists(p) or os.path.getsize(p) < 4096: sys.exit(print('  musica del menu: NESSUN AUDIO'))
b = open(p, 'rb').read(); a = array.array('f'); a.frombytes(b[:len(b) // 4 * 4])
if max(map(abs, a)) > 4 or any(x != x for x in a): a = array.array('h'); a.frombytes(b[:len(b) // 2 * 2]); picco = max(map(abs, a)) / 32768
else: picco = max(map(abs, a))
print(f'  musica del menu: {len(b)} byte, picco {picco:.2f}')
PY
}
serie_s() {
    local t=$SECONDS
    (cd "$U" && "$W" "$P/bin/serie_sandbox.exe" --codice 8FZD3Q-4G0000-04K000-0000HZ-G002QH --semi 2 --lavori 2 --secondi 1800 \
        --motore "$(winp "$P/bin/melchior688.exe")" --uscita "$(winp "$U/serieS")" > "$U/serieS.txt" 2>&1)
    echo "  S (2 semi): rc $?, $(( SECONDS - t )) s, $(ls "$U"/serieS/*.m688tr 2>/dev/null | wc -l) tracce"
    if [ -n "${TRACCE_LINUX:-}" ]; then for f in "$U"/serieS/*.m688tr; do cmp -s "$f" "$TRACCE_LINUX/$(basename "$f")" && echo "  $(basename "$f"): identica a Linux" || echo "  $(basename "$f"): DIVERSA da Linux"; done; fi
}
serie_a() {
    local t=$SECONDS
    (cd "$U" && "$W" "$P/bin/serie_ab.exe" --esperimento "$(winp "$P/data/motore/esperimenti/burrasca.m688v")" --semi 1 --lavori 2 \
        --motore "$(winp "$P/bin/melchior688.exe")" --serie "$(winp "$P/bin/serie_sandbox.exe")" --uscita "$(winp "$U/serieA")" > "$U/serieA.txt" 2>&1)
    echo "  A (1 seme): rc $?, $(( SECONDS - t )) s, $(find "$U/serieA" -name '*.m688tr' | wc -l) tracce, $(find "$U/serieA" -name '*.bmp' -o -name '*.png' | wc -l) pagine"
}
casi it "$R/tools/regressione/riferimento.txt" > "$V/parte_1.txt" 2>&1 &
casi en "$R/tools/re/prove/verifica/casi_en.txt" > "$V/parte_2.txt" 2>&1 &
{ schermate; musica; } > "$V/parte_3.txt" 2>&1 &
serie_s > "$V/parte_4.txt" 2>&1 &
[ "${SENZA_A:-}" = 1 ] || serie_a > "$V/parte_5.txt" 2>&1 &
wait; echo "=== 1-3."; cat "$V"/parte_?.txt
impronte > "$V/dopo.txt"
echo "=== 4. pacchetto dopo le prove: $(diff "$V/prima.txt" "$V/dopo.txt" | grep -c '^[<>]') file cambiati, aggiunti o tolti (atteso 0)"
