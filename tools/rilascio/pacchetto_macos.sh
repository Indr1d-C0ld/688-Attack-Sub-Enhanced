#!/bin/bash
# Pacchetto per macOS: un'app universale (Apple Silicon e Intel) in uno zip,
# rilascio/melchior688-anteprima-AAAA-MM-GG-macos-universal[-PRIVATO].zip, dai binari della build di rilascio
# (cmake -DM688_RILASCIO=ON -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"). Gemello di pacchetto_linux.sh: stessi dati,
# stesse esclusioni, stesso manuale, stesso licenze.py. Gira su macOS (strumenti di Xcode: lipo, otool, codesign).
# Uso: [BASE=si] [MT32=CARTELLA] [SDL3=libSDL3.0.dylib] pacchetto_macos.sh BUILD/melchior688 [AAAA-MM-GG]
# Vedi docs/33_macos.md.
#
# Melchior688.app/Contents:
# - MacOS/: melchior688, serie_sandbox e serie_ab (il gioco cerca gli strumenti accanto a se'), universali;
# - Frameworks/: libSDL3.0.dylib (universale, $SDL3, predefinita quella accanto a SDL3_DIR della build), trovata con
#   l'RPATH @executable_path/../Frameworks della build di rilascio. Il resto (libc++, Cocoa, Metal, CoreAudio) e' di macOS;
# - Resources/: data/, manuale/, LICENZE/, LEGGIMI.txt e README.txt. Il gioco li trova da Contents/MacOS
#   (app/percorsi_pacchetto.hpp, radice_pacchetto);
# - Info.plist. L'app e' firmata «ad hoc» (codesign -s -), non da uno sviluppatore Apple: al primo avvio Gatekeeper la
#   ferma (vedi LEGGIMI).
# Con BASE=si niente file dell'originale ne' MT-32: il pacchetto distribuibile, come per Linux e Windows.
# Il gioco scrive solo in ~/Library/Application Support/melchior688 e ~/Library/Caches/melchior688, mai nell'app.
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd)
B=${1:?uso: [BASE=si] [MT32=CARTELLA] [SDL3=libSDL3.0.dylib] pacchetto_macos.sh BUILD/melchior688 [AAAA-MM-GG]}
DATA=${2:-$(date +%F)}
BASE=${BASE:-no}
PYTHON=${PYTHON:-python3}
NOME=melchior688-anteprima-$DATA-macos-universal
[ "$BASE" = si ] || NOME=$NOME-PRIVATO
USCITA=${USCITA:-$R/rilascio}
L=$USCITA/.lavoro.$$
APP=$L/$NOME/Melchior688.app
C=$APP/Contents
[[ $DATA =~ ^[0-9]{4}-[0-9]{2}-[0-9]{2}$ ]] || { echo "data non valida (AAAA-MM-GG): $DATA"; exit 1; }
for x in lipo otool codesign install_name_tool ditto shasum "$PYTHON"; do command -v "$x" > /dev/null || { echo "manca $x"; exit 1; }; done
STRUMENTI=$(dirname "$B")
for x in melchior688 serie_sandbox serie_ab; do [ -x "$STRUMENTI/$x" ] || { echo "manca $STRUMENTI/$x (della stessa build)"; exit 1; }; done
MT32=${MT32:-$HOME/Library/Caches/melchior688/mt32}
[ "$BASE" = si ] || ls "$MT32"/*.wav > /dev/null 2>&1 || { echo "nessun brano MT-32 in $MT32"; exit 1; }
otool -l "$B" | grep -A2 LC_RPATH | grep -q '@executable_path/../Frameworks' \
    || { echo "$B non e' della build di rilascio (cmake -DM688_RILASCIO=ON)"; exit 1; }
SDL3=${SDL3:-}
[ -f "$SDL3" ] || { echo "SDL3=percorso di libSDL3.0.dylib (universale, quella della build): \"$SDL3\" non c'e'"; exit 1; }
mkdir -p "$C"/{MacOS,Frameworks,Resources/data,Resources/LICENZE}
trap 'rm -rf "$L"' EXIT

# --- i binari: universali, senza i simboli di debug ---
for x in melchior688 serie_sandbox serie_ab; do
    archi=$(lipo -archs "$STRUMENTI/$x")
    case " $archi " in *" arm64 "*) ;; *) echo "$x: manca arm64 ($archi)"; exit 1;; esac
    case " $archi " in *" x86_64 "*) ;; *) echo "$x: manca x86_64 ($archi)"; exit 1;; esac
    cp "$STRUMENTI/$x" "$C/MacOS/$x"
    strip -S "$C/MacOS/$x"
done
cp -L "$SDL3" "$C/Frameworks/libSDL3.0.dylib"
chmod 755 "$C/MacOS/"* "$C/Frameworks/"*
echo "binari: $(lipo -archs "$C/MacOS/melchior688"), SDL3 $(lipo -archs "$C/Frameworks/libSDL3.0.dylib")"

# --- le dipendenze: solo macOS e la SDL3 dell'app ---
for f in "$C/MacOS/"* "$C/Frameworks/libSDL3.0.dylib"; do
    # otool -L elenca anche il nome della libreria stessa (@rpath/libSDL3.0.dylib), che la regola fa passare
    estranee=$(otool -L "$f" | grep -v ':$' | awk '{print $1}' \
        | grep -v -E '^(/usr/lib/|/System/Library/|@rpath/libSDL3\.0\.dylib$)' || true)
    [ -z "$estranee" ] || { echo "$(basename "$f"): librerie fuori dall'app e da macOS: $estranee"; exit 1; }
done
# le funzioni matematiche: quelle di glibc dentro gli eseguibili (engine/terzi/glibc_libm), mai quelle di Apple,
# perche' le partite restino identiche a Linux (docs/33_macos.md); per tutte e due le architetture
for x in melchior688 serie_sandbox serie_ab; do
    for a in arm64 x86_64; do
        apple=$(nm -arch $a -u "$C/MacOS/$x" | grep -x -E '_(sin|cos|tan|atan|atan2|asin|acos|atanh|log1p|exp|exp2|expm1|log|log2|log10|pow|cbrt|tanh|erf|erfc|hypot|__sincos_stret|__exp10)' || true)
        if [ -n "$apple" ]; then
            echo "$x ($a) chiede a macOS le funzioni matematiche:" $apple
            [ "${LIBM_APPLE:-}" = avvisa ] || exit 1   # LIBM_APPLE=avvisa: solo un avviso (pacchetto di prova)
            libm_apple=si
        fi
    done
done
[ -n "${libm_apple:-}" ] || echo "funzioni matematiche: di glibc in tutti e tre, arm64 e x86_64"
echo "dipendenze: solo macOS e Frameworks/libSDL3.0.dylib"

# --- i dati: le stesse esclusioni di pacchetto_linux.sh (i file dell'originale con BASE=si, le prove non usate) ---
"$PYTHON" -I - "$R" "$C/Resources/data" "$BASE" <<'FINE'
import pathlib, shutil, sys, tomllib
R, D, base = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]), sys.argv[3] == 'si'
crediti = tomllib.loads((R / 'data/motore/crediti.toml').read_text(encoding='utf-8'))
originali = {d.rstrip('/') for a in crediti['asset'] if a.get('categoria') == 'originale' for d in a['derivati']}
for d in originali:
    if not (R / d).exists():
        sys.exit(f'derivato elencato ma assente: {d}')
prove = R / 'data/missioni/prove'
v = tomllib.loads((prove / 'vetrini.toml').read_text(encoding='utf-8'))
pronte = {x['missione'] for x in v['vetrino'] if x.get('pronto')}
esclusi = {str(f.relative_to(R)) for f in prove.iterdir() if f.name != 'vetrini.toml' and f.stem not in pronte}
if base:
    esclusi |= originali
def fuori(p):
    r = str(p.relative_to(R))
    return any(r == e or r.startswith(e + '/') for e in esclusi)
n = 0
for radice in ('data/motore', 'data/suoni', 'data/missioni'):
    for f in sorted((R / radice).rglob('*')):
        if f.is_symlink():
            sys.exit(f'collegamento simbolico in data/: {f}')
        if f.is_file() and not fuori(f):
            d = D / f.relative_to(R / 'data')
            d.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(f, d)
            n += 1
print(f'dati: {n} file; {len(originali)} voci dell\'originale {"fuori" if base else "dentro"}; fuori {len(esclusi - originali)} prove non usate')
FINE

# --- il manuale (se c'e': i PDF si fanno con tools/manuale) e la musica MT-32 ---
MANUALE=$R/rilascio/manuale
if ls "$MANUALE"/manuale_*.pdf > /dev/null 2>&1; then
    mkdir -p "$C/Resources/manuale"
    for v in 1_uso 2_riferimento 3_storia 4_tattiche; do cp "$MANUALE/manuale_$v.pdf" "$C/Resources/manuale/"; done
    if ls "$MANUALE"/en/*.pdf > /dev/null 2>&1; then mkdir -p "$C/Resources/manuale/en"; cp "$MANUALE"/en/*.pdf "$C/Resources/manuale/en/"; fi
else
    echo "manuale: nessun PDF in $MANUALE, l'app esce senza manuale"
fi
if [ "$BASE" != si ]; then
    mkdir -p "$C/Resources/data/mt32"
    cp "$MT32"/*.wav "$C/Resources/data/mt32/"
    echo "mt32: $(ls "$C/Resources/data/mt32" | wc -l | tr -d ' ') brani da $MT32"
fi

# --- licenze e crediti: licenze.py come per Linux, poi la LGPL di glibc ---
# un clone pubblico non ha tools/deps (i testi delle licenze di SDL3 e dei caratteri): li prende dalla LICENZE/ del repo
TESTI=()
[ -d "$R/tools/deps" ] || TESTI=(--testi "$R/LICENZE")
if [ "$BASE" = si ]; then
    "$PYTHON" -I "$R/tools/pipeline/licenze.py" "$C/Resources/LICENZE" --base ${TESTI[@]+"${TESTI[@]}"}
else
    "$PYTHON" -I "$R/tools/pipeline/licenze.py" "$C/Resources/LICENZE" --mt32 "$C/Resources/data/mt32" ${TESTI[@]+"${TESTI[@]}"}
fi
[ -s "$C/Resources/LICENZE/CREDITI.txt" ] || { echo "manca LICENZE/CREDITI.txt, a cui rimanda il colophon del manuale"; exit 1; }
rm -f "$C/Resources/LICENZE/sndio.txt"   # sndio serve solo al pacchetto Linux
# la cartella dei file importati su macOS (nucleo/sistema.cpp), al posto di quella Linux che licenze.py nomina
perl -pi -e 's|~/\.local/share/melchior688/|~/Library/Application Support/melchior688/|g' "$C/Resources/LICENZE/PROPRIETARI.txt" "$C/Resources/LICENZE/OWNERS.txt"
cp "$R/engine/terzi/glibc_libm/COPYING.LIB" "$C/Resources/LICENZE/glibc-libm-LGPL-2.1.txt"
cat >> "$C/Resources/LICENZE/LEGGIMI.txt" <<'FINE'

MACOS / MACOS
- glibc-libm-LGPL-2.1.txt: le funzioni matematiche di glibc 2.41 (sin, cos, atan2, log10, pow...) dentro gli
  eseguibili, perche' le partite siano identiche a quelle Linux; licenza LGPL-2.1 o successiva, sorgenti in
  engine/terzi/glibc_libm del progetto / the GNU C Library 2.41 math functions inside the executables, so that games
  are identical to the Linux ones; LGPL-2.1 or later, sources in the project's engine/terzi/glibc_libm.
- sndio.txt non c'e': serve solo al pacchetto Linux / sndio.txt is not here: only the Linux package needs it.
FINE

# --- Info.plist ---
cat > "$C/Info.plist" <<FINE
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleDevelopmentRegion</key><string>it</string>
  <key>CFBundleDisplayName</key><string>Melchior688</string>
  <key>CFBundleExecutable</key><string>melchior688</string>
  <key>CFBundleIdentifier</key><string>io.github.indr1d-c0ld.melchior688</string>
  <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
  <key>CFBundleName</key><string>Melchior688</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$DATA</string>
  <key>CFBundleVersion</key><string>${DATA//-/.}</string>
  <key>LSApplicationCategoryType</key><string>public.app-category.simulation-games</string>
  <key>LSMinimumSystemVersion</key><string>13.3</string>
  <key>NSHighResolutionCapable</key><true/>
</dict>
</plist>
FINE
plutil -lint "$C/Info.plist" > /dev/null

# --- LEGGIMI e README, accanto all'app nello zip e dentro Resources ---
{
[ "$BASE" = si ] || printf '%s\n\n' "Uso personale, non distribuire: contiene dati ricavati dal gioco originale (Electronic Arts, 1989)."
cat <<FINE
688 Attack Sub - remake (Melchior)    ANTEPRIMA del $DATA, macOS (Apple Silicon e Intel)

E' un'anteprima: non e' la versione finale, puo' avere errori e cambiera'.

REQUISITI
macOS 13.3 (Ventura) o successivo, su Apple Silicon o Intel: l'app e' universale. SDL3 e' dentro l'app.

AVVIO
Trascinare Melchior688.app dove si vuole (anche in Applicazioni) e aprirla. L'app non e' firmata da uno sviluppatore
Apple, quindi la prima volta macOS la ferma:
- macOS 15 e successivi: aprirla, chiudere l'avviso, poi Impostazioni di Sistema > Privacy e sicurezza > «Apri
  comunque»;
- macOS 13 e 14: clic destro (o Ctrl-clic) sull'app > Apri > Apri.
Da Terminale lo stesso, in una volta: xattr -dr com.apple.quarantine Melchior688.app
Le opzioni del gioco si danno da Terminale: Melchior688.app/Contents/MacOS/melchior688 --lingua en

LINGUA
Italiano (predefinito) o inglese: tasto L nel menu (Lingua / Language), o --lingua en.

MUSICA
FM dal vivo (predefinita), MT-32 o i titoli del 1989: si sceglie col tasto M nel menu.
FINE
[ "$BASE" = si ] && cat <<'FINE'

FILE DEL GIOCO ORIGINALE
Questa app non contiene file di Electronic Arts. Per giocare serve la tua copia di 688 Attack Sub (DOS, 1989): al
primo avvio il gioco la cerca da solo (nella tua cartella personale, in /Applications e nei dischi in /Volumes) o te la
fa scegliere, e ne ricava una volta per tutte font, palette, schermate, missioni e musica dei titoli, in
~/Library/Application Support/melchior688/originale/. Da Terminale:
  Melchior688.app/Contents/MacOS/melchior688 --importa "CARTELLA_DEL_GIOCO"      (vale anche lo zip)
FINE
cat <<'FINE'

MANUALE
In Melchior688.app/Contents/Resources/manuale (clic destro sull'app > Mostra contenuto pacchetto).

DOVE SCRIVE
Mai dentro l'app. Nella casa dell'utente:
  ~/Library/Application Support/melchior688/   fascicoli, carriera, replay, missioni, preferenze e tasti
  ~/Library/Caches/melchior688/                la cache

LICENZE
In Melchior688.app/Contents/Resources/LICENZE: le librerie e i crediti di foto, disegni e suoni.
FINE
} > "$C/Resources/LEGGIMI.txt"
{
[ "$BASE" = si ] || printf '%s\n\n' "Personal use only, do not distribute: contains data derived from the original game (Electronic Arts, 1989)."
cat <<FINE
688 Attack Sub - remake (Melchior)    PREVIEW of $DATA, macOS (Apple Silicon and Intel)

This is a preview: it is not the final version, it may have bugs and it will change.

REQUIREMENTS
macOS 13.3 (Ventura) or later, on Apple Silicon or Intel: the app is universal. SDL3 is inside the app.

STARTING
Drag Melchior688.app wherever you like (Applications too) and open it. The app is not signed by an Apple developer,
so the first time macOS stops it:
- macOS 15 and later: open it, dismiss the warning, then System Settings > Privacy & Security > "Open Anyway";
- macOS 13 and 14: right-click (or Control-click) the app > Open > Open.
The same from Terminal, in one step: xattr -dr com.apple.quarantine Melchior688.app
Game options are given from Terminal: Melchior688.app/Contents/MacOS/melchior688 --lingua en

LANGUAGE
Italian (default) or English: key L in the menu (Lingua / Language), or --lingua en.

MUSIC
Live FM (default), MT-32 or the 1989 title themes: choose with the M key in the menu.
FINE
[ "$BASE" = si ] && cat <<'FINE'

ORIGINAL GAME FILES
This app contains no Electronic Arts files. To play you need your own copy of 688 Attack Sub (DOS, 1989): on first
start the game looks for it by itself (in your home folder, in /Applications and on drives in /Volumes) or lets you
pick it, and extracts once and for all the font, palettes, screens, missions and title music into
~/Library/Application Support/melchior688/originale/. From Terminal:
  Melchior688.app/Contents/MacOS/melchior688 --importa "GAME_FOLDER"      (the zip works too)
FINE
cat <<'FINE'

MANUAL
In Melchior688.app/Contents/Resources/manuale (right-click the app > Show Package Contents).

WHERE IT WRITES
Never inside the app. In the user's home:
  ~/Library/Application Support/melchior688/   service records, career, replays, missions, preferences and keys
  ~/Library/Caches/melchior688/                the cache

LICENSES
In Melchior688.app/Contents/Resources/LICENZE: the libraries and the credits for photos, drawings and sounds.
FINE
} > "$C/Resources/README.txt"
cp "$C/Resources/LEGGIMI.txt" "$C/Resources/README.txt" "$L/$NOME/"

# --- la firma ad hoc: necessaria su Apple Silicon, rifatta dopo strip; prima le librerie, poi l'app ---
codesign --force --sign - "$C/Frameworks/libSDL3.0.dylib"
for x in serie_sandbox serie_ab; do codesign --force --sign - "$C/MacOS/$x"; done
codesign --force --sign - "$APP"
codesign --verify --strict --verbose=1 "$APP"

# --- lo zip ---
mkdir -p "$USCITA"
Z=$USCITA/$NOME.zip
rm -f "$Z"
ditto -c -k --sequesterRsrc --keepParent "$L/$NOME" "$Z"
echo "zip: $Z, $(( $(stat -f %z "$Z") / 1048576 )) MB"
(cd "$(dirname "$Z")" && shasum -a 256 "$(basename "$Z")") > "$Z.sha256"   # si controlla con shasum -a 256 -c
