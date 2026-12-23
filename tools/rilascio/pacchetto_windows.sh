#!/bin/bash
# Pacchetto Windows di anteprima, autonomo: rilascio/melchior688-anteprima-AAAA-MM-GG-windows-x86_64[-PRIVATO].zip nella
# radice del progetto, dai binari della build di rilascio per Windows (llvm-mingw, cmake -DM688_RILASCIO=ON,
# docs/32_windows.md). Gemello di pacchetto_linux.sh: stessi dati, stesse regole (privato o BASE=si), stesso manuale.
# Uso: [BASE=si] [MT32=CARTELLA] pacchetto_windows.sh BUILD_WIN/melchior688.exe [AAAA-MM-GG]
# Scritto il 15/12/2026.
#
# Estratto, lo zip ha tutto: 688.bat (o bin\melchior688.exe) parte da solo (il menu), senza installazione.
# - bin\: melchior688.exe, serie_sandbox.exe e serie_ab.exe dalla stessa build, senza i simboli di debug (si controlla
#   che le sezioni di codice e dati restino identiche); accanto le sole DLL che non sono di Windows: SDL3.dll (SDL3 3.2.10
#   MinGW), libc++.dll e libunwind.dll (il runtime C++ di llvm-mingw). Il resto (KERNEL32, la UCRT api-ms-win-crt-*,
#   USER32, GDI32...) e' di Windows 10 e 11: lo script lo controlla con llvm-objdump -p, e si ferma se un eseguibile o
#   una DLL del pacchetto chiede una DLL che non e' ne' nel pacchetto ne' nell'elenco di sistema qui sotto;
# - data\motore, data\suoni, data\missioni (e data\mt32 nel privato): come nel pacchetto Linux, il gioco li trova in
#   ..\data accanto a bin\ (app/percorsi_pacchetto.hpp). Con BASE=si restano fuori i file derivati dal gioco del 1989,
#   che il giocatore rifa' con l'importatore dalla sua copia (in %APPDATA%\melchior688\originale);
# - manuale\ (e manuale\en), LICENZE\ (tools/pipeline/licenze.py, piu' le licenze del runtime di llvm-mingw e di
#   mingw-w64 che entrano negli eseguibili e nelle DLL, e la LGPL delle funzioni matematiche di glibc 2.41,
#   engine/terzi/glibc_libm), LEGGIMI.txt e README.txt con gli a capo di Windows;
# - mai nel pacchetto: original-game/, extracted/, re/, roland-mt32/, le ROM MT-32, i sorgenti.
# Il gioco scrive solo in %APPDATA%\melchior688 (e la cache in %LOCALAPPDATA%\melchior688), mai nel pacchetto.
# I file di lavoro vanno in rilascio/.lavoro.PID (su disco, non in /tmp) e si tolgono alla fine.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
B=${1:?uso: [BASE=si] [MT32=CARTELLA] pacchetto_windows.sh BUILD_WIN/melchior688.exe [AAAA-MM-GG]}
DATA=${2:-$(date +%F)}
BASE=${BASE:-no}
W=$R/tools/windows
LLVM=$W/llvm-mingw
T3=$LLVM/bin/x86_64-w64-mingw32
OBJDUMP=$LLVM/bin/llvm-objdump
SDL3_DLL=$W/sdl3/x86_64-w64-mingw32/bin/SDL3.dll
RUNTIME=$LLVM/x86_64-w64-mingw32/bin
NOME=melchior688-anteprima-$DATA-windows-x86_64
[ "$BASE" = si ] || NOME=$NOME-PRIVATO
USCITA=${USCITA:-$R/rilascio}
L=$USCITA/.lavoro.$$
P=$L/$NOME
[[ $DATA =~ ^[0-9]{4}-[0-9]{2}-[0-9]{2}$ ]] || { echo "data non valida (AAAA-MM-GG): $DATA"; exit 1; }
file -L "$B" | grep -q "PE32+ executable.*x86-64" || { echo "non e' un eseguibile Windows x86-64: $B"; exit 1; }
STRUMENTI=$(dirname "$B")
MT32=${MT32:-$HOME/.cache/melchior688/mt32}
for x in serie_sandbox serie_ab; do [ -f "$STRUMENTI/$x.exe" ] || { echo "manca $STRUMENTI/$x.exe (della stessa build)"; exit 1; }; done
grep -q '^M688_RILASCIO:BOOL=ON' "$STRUMENTI/CMakeCache.txt" 2>/dev/null || { echo "$B non e' della build di rilascio (cmake -DM688_RILASCIO=ON)"; exit 1; }
# niente percorsi del progetto compilati come dati predefiniti: nel rilascio il gioco li cerca solo accanto a se'
if strings "$B" | grep -q -F "$R/data/motore"; then echo "$B ha il percorso dei dati del progetto: non e' la build di rilascio"; exit 1; fi
[ "$BASE" = si ] || ls "$MT32"/*.wav > /dev/null 2>&1 || { echo "nessun brano MT-32 in $MT32"; exit 1; }
for x in "$T3-strip" "$LLVM/bin/llvm-objcopy" "$OBJDUMP" python3; do command -v "$x" > /dev/null || { echo "manca $x"; exit 1; }; done
for x in "$SDL3_DLL" "$RUNTIME/libc++.dll" "$RUNTIME/libunwind.dll"; do [ -f "$x" ] || { echo "manca $x"; exit 1; }; done
mkdir -p "$P"/{bin,data,LICENZE}
trap 'rm -rf "$L"' EXIT

# --- gli eseguibili, senza i simboli di debug, e il controllo che codice e dati siano gli stessi ---
sezioni() {
    for s in .text .rdata .data; do
        "$LLVM/bin/llvm-objcopy" --dump-section "$s=$L/sezione" "$1" "$L/scarto" && md5sum < "$L/sezione" | cut -c1-32
    done
    rm -f "$L/sezione" "$L/scarto"
}
for x in melchior688 serie_sandbox serie_ab; do
    "$T3-strip" --strip-debug -o "$P/bin/$x.exe" "$STRUMENTI/$x.exe"
    [ "$(sezioni "$STRUMENTI/$x.exe")" = "$(sezioni "$P/bin/$x.exe")" ] || { echo "il codice di $x.exe e' cambiato con lo strip"; exit 1; }
    echo "$x.exe: $(md5sum < "$STRUMENTI/$x.exe" | cut -c1-32), $(( $(stat -c %s "$STRUMENTI/$x.exe") / 1048576 )) MB -> $(( $(stat -c %s "$P/bin/$x.exe") / 1048576 )) MB, .text/.rdata/.data identici"
done
cp "$SDL3_DLL" "$RUNTIME/libc++.dll" "$RUNTIME/libunwind.dll" "$P/bin/"

# --- le DLL importate: solo quelle del pacchetto e quelle di Windows ---
# di Windows 10 e 11: il nucleo del sistema, msvcrt (la usa SDL3.dll, ufficiale MinGW), la UCRT (api-ms-win-crt-*, anche su Windows 7 e 8.1 con l'aggiornamento
# KB2999226) e quelle che SDL3 carica per la grafica, l'audio e l'ingresso
SISTEMA='^(kernel32|msvcrt|user32|gdi32|shell32|ole32|oleaut32|advapi32|imm32|winmm|version|setupapi|cfgmgr32|hid|uuid|comdlg32|winspool|ntdll|dwmapi|uxtheme|dinput8|xinput1_4|dxgi|d3d11|d3d12|dbghelp|bcrypt|shlwapi|ws2_32|api-ms-win-crt-[a-z0-9-]+|api-ms-win-core-[a-z0-9-]+)\.dll$'
importate() { "$OBJDUMP" -p "$1" | awk '/DLL Name:/ {print $3}'; }
: > "$L/dll.txt"
for f in "$P"/bin/*.exe "$P"/bin/*.dll; do
    for d in $(importate "$f"); do
        dl=$(echo "$d" | tr 'A-Z' 'a-z')
        if [ -f "$P/bin/$d" ] || ls "$P/bin" | tr 'A-Z' 'a-z' | grep -q -x -F "$dl"; then echo "$(basename "$f") -> $d (pacchetto)" >> "$L/dll.txt"
        elif echo "$dl" | grep -q -E "$SISTEMA"; then echo "$(basename "$f") -> $d (Windows)" >> "$L/dll.txt"
        else echo "$(basename "$f") chiede $d, che non e' ne' nel pacchetto ne' di Windows"; exit 1; fi
    done
done
echo "DLL: $(grep -c '(pacchetto)' "$L/dll.txt") importazioni dal pacchetto, $(grep -c '(Windows)' "$L/dll.txt") da Windows; fuori dal pacchetto: $(grep '(Windows)' "$L/dll.txt" | awk '{print $3}' | tr 'A-Z' 'a-z' | sed 's/api-ms-win-crt-.*/api-ms-win-crt-* (UCRT)/' | sort -u | tr '\n' ' ')"

# --- i dati: come pacchetto_linux.sh (i file dell'originale da crediti.toml, le prove non usate) ---
python3 -I - "$R" > "$L/originali.txt" <<'FINE'
import pathlib, sys, tomllib
R = pathlib.Path(sys.argv[1])
crediti = tomllib.loads((R / 'data/motore/crediti.toml').read_text(encoding='utf-8'))
originali = {d.rstrip('/') for a in crediti['asset'] if a.get('categoria') == 'originale' for d in a['derivati']}
for d in sorted(originali):
    if not (R / d).exists():
        sys.exit(f'derivato elencato ma assente: {d}')
    print(d)
FINE
python3 -I - "$R" > "$L/prove.txt" <<'FINE'
import pathlib, sys, tomllib
R = pathlib.Path(sys.argv[1])
prove = R / 'data/missioni/prove'
v = tomllib.loads((prove / 'vetrini.toml').read_text(encoding='utf-8'))
pronte = {x['missione'] for x in v['vetrino'] if x.get('pronto')}
for f in sorted(prove.iterdir()):
    if f.name != 'vetrini.toml' and f.stem not in pronte:
        print(f.relative_to(R))
FINE
if [ "$BASE" = si ]; then cat "$L/originali.txt" "$L/prove.txt" > "$L/esclusi.txt"; else cp "$L/prove.txt" "$L/esclusi.txt"; fi
tar -C "$R" -cf - --anchored --no-wildcards --exclude-from="$L/esclusi.txt" \
    data/motore data/suoni data/missioni | tar -C "$P" -xf -
# nessun collegamento simbolico: lo zip li perderebbe e Windows non li segue senza diritti
[ -z "$(find "$P/data" -type l | head -1)" ] || { echo "collegamenti simbolici in data/: $(find "$P/data" -type l | head -3)"; exit 1; }
echo "dati: $(du -sm "$P/data" | cut -f1) MB; $(wc -l < "$L/originali.txt") voci dell'originale $([ "$BASE" = si ] && echo fuori || echo dentro); fuori $(wc -l < "$L/prove.txt") prove non usate"

# --- il manuale e la musica MT-32 ---
MANUALE=$R/rilascio/manuale
mkdir -p "$P/manuale"
for v in 1_uso 2_riferimento 3_storia 4_tattiche; do cp "$MANUALE/manuale_$v.pdf" "$P/manuale/"; done
if ls "$MANUALE"/en/*.pdf > /dev/null 2>&1; then mkdir -p "$P/manuale/en"; cp "$MANUALE"/en/*.pdf "$P/manuale/en/"; fi
if [ "$BASE" != si ]; then
    mkdir -p "$P/data/mt32"
    cp "$MT32"/*.wav "$P/data/mt32/"
    echo "mt32: $(ls "$P/data/mt32" | wc -l) brani, $(du -sm "$P/data/mt32" | cut -f1) MB da $MT32"
fi

# --- licenze e crediti: licenze.py come per Linux, poi il runtime di llvm-mingw e di mingw-w64 ---
if [ "$BASE" = si ]; then
    "$R/tools/venv/bin/python" -I "$R/tools/pipeline/licenze.py" "$P/LICENZE" --base
else
    "$R/tools/venv/bin/python" -I "$R/tools/pipeline/licenze.py" "$P/LICENZE" --mt32 "$P/data/mt32"
fi
[ -s "$P/LICENZE/CREDITI.txt" ] || { echo "manca LICENZE/CREDITI.txt, a cui rimanda il colophon del manuale"; exit 1; }
rm -f "$P/LICENZE/sndio.txt"   # sndio serve solo al pacchetto Linux
cp "$LLVM/LICENSE.TXT" "$P/LICENZE/LLVM-libcxx-libunwind.txt"
cp "$LLVM/x86_64-w64-mingw32/share/mingw32/COPYING.MinGW-w64-runtime.txt" "$P/LICENZE/mingw-w64-runtime.txt"
cp "$R/engine/terzi/glibc_libm/COPYING.LIB" "$P/LICENZE/glibc-libm-LGPL-2.1.txt"   # sin, cos, atan2... di glibc 2.41
cat >> "$P/LICENZE/LEGGIMI.txt" <<'FINE'

WINDOWS / WINDOWS
- LLVM-libcxx-libunwind.txt: libc++.dll e libunwind.dll in bin\, e il runtime del compilatore negli eseguibili
  (LLVM, Apache-2.0 con le eccezioni LLVM; llvm-mingw 20261117) / libc++.dll and libunwind.dll in bin\, and the
  compiler runtime inside the executables (LLVM, Apache-2.0 with LLVM exceptions; llvm-mingw 20261117).
- mingw-w64-runtime.txt: il codice di avvio di mingw-w64 negli eseguibili / the mingw-w64 startup code in the
  executables.
- glibc-libm-LGPL-2.1.txt: le funzioni matematiche di glibc 2.41 (sin, cos, atan2, log10, pow...) dentro gli
  eseguibili, perche' le partite siano identiche a quelle Linux; licenza LGPL-2.1 o successiva, sorgenti in
  engine/terzi/glibc_libm del progetto / the GNU C Library 2.41 math functions inside the executables, so that games
  are identical to the Linux ones; LGPL-2.1 or later, sources in the project's engine/terzi/glibc_libm.
- sndio.txt non c'e': serve solo al pacchetto Linux / sndio.txt is not here: only the Linux package needs it.
FINE

# --- il lanciatore ---
cat > "$P/688.bat" <<'FINE'
@echo off
rem 688 Attack Sub, remake: starts the game (with no options, the menu). Same as bin\melchior688.exe, which finds
rem the data in this folder by itself; options given here go to the game (for example 688.bat --lingua en).
rem 688 Attack Sub, remake: avvia il gioco (senza opzioni, il menu). Equivale a bin\melchior688.exe, che trova da solo
rem i dati di questa cartella; le opzioni date qui vanno al gioco (per esempio 688.bat --missione SCENE1A).
start "" "%~dp0bin\melchior688.exe" %*
FINE

# --- LEGGIMI e README ---
{
[ "$BASE" = si ] || printf '%s\n\n' "Uso personale, non distribuire: contiene dati ricavati dal gioco originale (Electronic Arts, 1989)."
cat <<FINE
688 Attack Sub - remake (Melchior)    ANTEPRIMA del $DATA, Windows x86-64

E' un'anteprima: non e' la versione finale, puo' avere errori e cambiera'. La versione per Windows e' nuova:
e' compilata da Linux e provata sotto Wine; segnalate cio' che non va su un Windows vero.

REQUISITI
- Windows 10 (versione 1903 o successiva) o Windows 11, a 64 bit (x86-64).
- Una scheda grafica con driver aggiornati (Direct3D 11, o OpenGL). Niente da installare: SDL3 e il runtime C++
  (libc++, libunwind) sono in bin\\.

AVVIO
  688.bat      (oppure bin\\melchior688.exe, che fa lo stesso)
Si apre il menu. Tutto quello che serve e' in questa cartella: dati, musica, librerie. Lo zip va estratto tutto
(non si lancia da dentro lo zip). Se Windows SmartScreen avvisa che l'app non e' riconosciuta: "Ulteriori
informazioni", poi "Esegui comunque" (gli eseguibili non sono firmati).
Le opzioni date sulla riga di comando (cmd o PowerShell) vanno al gioco, e i messaggi escono nella stessa console.

LINGUA
Italiano (predefinito) o inglese: tasto L nel menu (Lingua / Language), o 688.bat --lingua en. La scelta resta in
%APPDATA%\\melchior688\\preferenze.toml. In inglese il Classico usa i testi originali del 1989.

SCHERMO INTERO
Alt+Invio, da ogni schermata, passa dalla finestra allo schermo intero e torna indietro; oppure 688.bat --schermo-intero
e 688.bat --finestra. La scelta resta; la risoluzione del desktop non cambia.

MUSICA
FM dal vivo (predefinita), MT-32 (i brani di data\\mt32) o i titoli del 1989: si sceglie col tasto M nel menu.
FINE
[ "$BASE" = si ] && cat <<'FINE'

FILE DEL GIOCO ORIGINALE
Questo pacchetto non contiene file di Electronic Arts. Per giocare serve la tua copia di 688 Attack Sub (DOS, 1989):
al primo avvio il gioco la cerca da solo (nella tua cartella utente, in C:\GOG Games, C:\Games, C:\DOSBox e negli
altri dischi) o te la fa scegliere, e ne ricava una volta per tutte font, palette, schermate, missioni e musica dei
titoli, in %APPDATA%\melchior688\originale\. Da riga di comando:
  bin\melchior688.exe --importa "CARTELLA_DEL_GIOCO"      (vale anche lo zip)
Servono GAME.EXE, CALLS.EXE, TITLE.PAK, TITLE.PAL, DISK1.MLB e DISK2.MLB. Quei file restano per uso personale.
Dettagli: manuale, volume 1, «Installazione e file del gioco originale».
FINE
cat <<'FINE'

MANUALE
In manuale\, quattro volumi in PDF: 1 uso, 2 riferimento tecnico, 3 storia e unita', 4 tattiche. Vanno tenuti
nella stessa cartella: i rimandi da un volume all'altro li cercano li'.

DOVE SCRIVE
Mai nella cartella del pacchetto (che puo' stare anche dove non si scrive, come C:\Program Files). Nella cartella
dell'utente:
  %APPDATA%\melchior688\        fascicoli, carriera, replay, missioni dell'editor, rapide e importate,
                                preferenze.toml e tasti.toml
  %LOCALAPPDATA%\melchior688\   la cache (brani MT-32 resi a parte)

LICENZE
In LICENZE\: le librerie e i crediti di foto, disegni e suoni.
FINE
[ "$BASE" = si ] || echo "In LICENZE\\PROPRIETARI.txt: i file ricavati dal gioco originale."
} > "$P/LEGGIMI.txt"

{
[ "$BASE" = si ] || printf '%s\n\n' "Personal use only, do not distribute: contains data derived from the original game (Electronic Arts, 1989)."
cat <<FINE
688 Attack Sub - remake (Melchior)    PREVIEW of $DATA, Windows x86-64

This is a preview: it is not the final version, it may have bugs and it will change. The Windows version is new:
it is built on Linux and tested under Wine; please report what does not work on a real Windows.

REQUIREMENTS
- Windows 10 (version 1903 or later) or Windows 11, 64-bit (x86-64).
- A graphics card with up-to-date drivers (Direct3D 11, or OpenGL). Nothing to install: SDL3 and the C++ runtime
  (libc++, libunwind) are in bin\\.

STARTING
  688.bat      (or bin\\melchior688.exe, which does the same)
The menu opens. Everything it needs is in this folder: data, music, libraries. Extract the whole zip first (do not
run it from inside the zip). If Windows SmartScreen says the app is not recognized: "More info", then "Run anyway"
(the executables are not signed).
Options given on the command line (cmd or PowerShell) go to the game, and messages appear in the same console.

LANGUAGE
Italian (default) or English: key L in the menu (Lingua / Language), or 688.bat --lingua en. The choice is kept in
%APPDATA%\\melchior688\\preferenze.toml. In English the Classic uses the original 1989 texts.

FULL SCREEN
Alt+Enter, from any screen, switches between the window and full screen; or 688.bat --schermo-intero (full screen)
and 688.bat --finestra (window). The choice is remembered; the desktop resolution does not change.

MUSIC
Live FM (default), MT-32 (the tracks in data\\mt32) or the 1989 title themes: choose with the M key in the menu.
FINE
[ "$BASE" = si ] && cat <<'FINE'

ORIGINAL GAME FILES
This package contains no Electronic Arts files. To play you need your own copy of 688 Attack Sub (DOS, 1989):
on first start the game looks for it by itself (in your user folder, in C:\GOG Games, C:\Games, C:\DOSBox and on
the other drives) or lets you pick it, and extracts once and for all the font, palettes, screens, missions and
title music into %APPDATA%\melchior688\originale\. From the command line:
  bin\melchior688.exe --importa "GAME_FOLDER"      (the zip works too)
It needs GAME.EXE, CALLS.EXE, TITLE.PAK, TITLE.PAL, DISK1.MLB and DISK2.MLB. Those files are for personal use.
Details: manual, volume 1, "Installation and the original game files".
FINE
cat <<'FINE'

MANUAL
In manuale\, four volumes in PDF (Italian; the English ones in manuale\en): 1 use, 2 technical reference,
3 history and units, 4 tactics. Keep them in the same folder: cross-references between volumes look for them there.

WHERE IT WRITES
Never in the package folder (which may also be read-only, like C:\Program Files). In the user's folders:
  %APPDATA%\melchior688\        service records, career, replays, editor missions, quick and imported missions,
                                preferenze.toml and tasti.toml
  %LOCALAPPDATA%\melchior688\   the cache (MT-32 tracks rendered separately)

LICENSES
In LICENZE\: the libraries and the credits for photos, drawings and sounds.
FINE
[ "$BASE" = si ] || echo "In LICENZE\\PROPRIETARI.txt: the files derived from the original game."
} > "$P/README.txt"

# gli a capo di Windows nei testi che si aprono col Blocco note
for f in "$P/LEGGIMI.txt" "$P/README.txt" "$P/688.bat" "$P"/LICENZE/*.txt; do sed -i 's/\r*$/\r/' "$f"; done

# --- lo zip: nomi in ordine, una sola cartella in cima ---
mkdir -p "$USCITA"
Z=$USCITA/$NOME.zip
t0=$SECONDS
python3 -I - "$L" "$NOME" "$Z.parziale" <<'FINE'
import os, sys, zipfile
radice, nome, uscita = sys.argv[1:]
with zipfile.ZipFile(uscita, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for cartella, sotto, file in os.walk(os.path.join(radice, nome)):
        sotto.sort()
        for f in sorted(file):
            p = os.path.join(cartella, f)
            z.write(p, os.path.relpath(p, radice))
FINE
mv "$Z.parziale" "$Z"
echo "zip: $Z, $(( $(stat -c %s "$Z") / 1048576 )) MB, compresso in $(( SECONDS - t0 )) s"
(cd "$(dirname "$Z")" && sha256sum "$(basename "$Z")") > "$Z.sha256"
