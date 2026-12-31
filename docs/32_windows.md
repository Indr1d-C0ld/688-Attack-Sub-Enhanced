# 32. Versione per Windows

Avviata il 15/12/2026 su richiesta dell'utente: una versione Windows (x86-64) distribuibile, compilata da Linux.
Il gioco su Linux non cambia: stessi casi di regressione, stesso rilievo del Classico, stessa suite.

## 1. Strumenti

Tutto in `tools/windows/`, scaricato col permesso dell'utente, niente installato nel sistema:

| Cosa | Dove | Note |
|---|---|---|
| llvm-mingw 20261117 (clang 23, libc++, UCRT) | `tools/windows/llvm-mingw` | bersaglio `x86_64-w64-mingw32` |
| SDL3 3.2.10 per MinGW | `tools/windows/sdl3/x86_64-w64-mingw32` | `SDL3.dll` e il pacchetto CMake |
| Wine 10 | del sistema | solo per le prove |
| toolchain CMake | `tools/windows/toolchain-mingw.cmake` | compilatori, SDL3, Wine come emulatore di ctest |
| manifesto e risorse | `tools/windows/melchior688.manifest`, `melchior688.rc` | in ogni eseguibile |
| Wine con prefisso proprio | `tools/windows/wine_688.sh` | prefisso `tools/windows/wineprefix` su Data, non `~/.wine` |

## 2. Compilare

```bash
export PATH=$PWD/tools/venv/bin:$PATH
# sviluppo (dati del progetto, come engine/build)
cmake -S engine -B engine/build_win -G Ninja -DCMAKE_MAKE_PROGRAM=$PWD/tools/venv/bin/ninja \
      -DCMAKE_TOOLCHAIN_FILE=$PWD/tools/windows/toolchain-mingw.cmake
ninja -C engine/build_win -j6 melchior688 serie_sandbox serie_ab rilievo_missioni prove prove_lingua prove_importatore
# rilascio (i dati solo accanto all'eseguibile, in ..\data)
cmake -S engine -B engine/build_win_rel -G Ninja -DCMAKE_MAKE_PROGRAM=$PWD/tools/venv/bin/ninja \
      -DCMAKE_TOOLCHAIN_FILE=$PWD/tools/windows/toolchain-mingw.cmake -DCMAKE_BUILD_TYPE=Release -DM688_RILASCIO=ON
ninja -C engine/build_win_rel -j6 melchior688 serie_sandbox serie_ab
```

La build di sviluppo sotto Wine trova i dati del progetto col percorso Linux compilato (`/media/.../data/motore`),
che Wine legge come `\media\...` sul disco corrente: va lanciata da una cartella del disco `Z:` (la radice Linux),
come fanno gli script qui sotto.

## 3. Cosa cambia nel codice

Su Linux ogni funzione fa quello che faceva prima (stessi percorsi, stesso comando di shell). Le parti dipendenti dal
sistema stanno in un modulo nuovo, `engine/nucleo/{include/nucleo/sistema.hpp, src/sistema.cpp}`:

| Funzione | Linux (come prima) | Windows |
|---|---|---|
| `cartella_dati_utente()` | `$XDG_DATA_HOME/melchior688` o `~/.local/share/melchior688` | `%APPDATA%\melchior688` (o `$XDG_DATA_HOME\melchior688`, che usano le prove) |
| `cartella_config_utente()` | `~/.config/melchior688` | `%APPDATA%\melchior688` (stessa cartella dei dati) |
| `cartella_cache_utente()` | `$XDG_CACHE_HOME/melchior688` o `~/.cache/melchior688` | `%LOCALAPPDATA%\melchior688` |
| `cartella_casa()` | `$HOME` | `%USERPROFILE%` |
| `eseguibile_in_corso()` | `/proc/self/exe` | `GetModuleFileNameW` |
| `esegui(argomenti, uscita)` | `std::system` con gli argomenti fra apici e `> file 2>&1` | `CreateProcessW` senza console (`CREATE_NO_WINDOW`), argomenti con le regole del CRT, uscita su file |
| `id_processo()` | `getpid` | `GetCurrentProcessId` |
| `prepara_console()` | niente | si aggancia alla console di chi lancia; stdout e stderr in binario (a capo `\n` come su Linux) |
| `ESTENSIONE_ESEGUIBILE` | `""` | `".exe"` |

Chi li usa:

- `nucleo/src/fascicolo.cpp` (`cartella_fascicoli`, da cui discendono albo, replay, missioni dell'editor, rapide,
  importate ed esportate, ascolti, quaderno del sonar, musica), `importatore/src/importatore.cpp` (la cartella
  `originale`), `app/main.cpp` (tasti e preferenze), `app/regia_audio.cpp` (cache MT-32),
  `app/schermata_importazione.cpp` (la casa per la finestra di scelta e il percorso a mano);
- i quattro lanci di programmi: `app/main.cpp` (serie S), `app/esperimento_ab.cpp` (serie A),
  `strumenti/serie_sandbox.cpp` (le partite), `strumenti/serie_ab.cpp` (le due serie); i nomi con `.exe`;
- `app/percorsi_pacchetto.hpp`: `eseguibile_in_corso()` viene da `sistema.hpp`;
- `app/registro_tempi.hpp`: il tempo di CPU del filo con `GetThreadTimes` (`clock_gettime` vorrebbe
  `libwinpthread-1.dll`);
- `importatore/src/copia_originale.cpp`: la ricerca delle copie del 1989 su Windows guarda la casa (anche
  `Desktop`), `C:\GOG Games`, `C:\Games`, `C:\DOSBox`, `C:\DOSGAMES`, `C:\688` e i dischi da `D:` a `Z:` (fissi e
  rimovibili) al posto di `/media` e `/run/media`;
- `importatore/src/vista.cpp`: la «vista» (docs/30) su Linux resta fatta di collegamenti simbolici; su Windows, dove
  servono i diritti d'amministratore, le cartelle si rifanno vere e i file sono **hard link** (stesso disco) o copie
  (altro disco, circa 220 MB una volta). Il numero del processo con `id_processo()`; l'orario del file in `long long`
  (su Windows `time_since_epoch().count()` e' a 128 bit);
- `fprintf("%s", path.c_str())`: su Windows `c_str()` e' `wchar_t*` e stampava solo la prima lettera (il rilievo
  scriveva «S» per ogni scena): ora `.string().c_str()` in `app/main.cpp`, `app/esperimento_ab.cpp`,
  `app/avvio_originale.hpp`, `strumenti/rilievo_missioni.cpp`, `strumenti/serie_sandbox.cpp`, `strumenti/serie_ab.cpp`;
- `engine/CMakeLists.txt`, solo con `WIN32`: Lua senza `LUA_USE_POSIX`; `_USE_MATH_DEFINES` (M_PI con
  `-std=c++20`); niente RPATH; `melchior688.exe` nel sottosistema grafico (niente console dietro la finestra); il
  manifesto in ogni eseguibile; `test/posix_windows.hpp` incluso a forza nelle prove (`setenv`, `unsetenv`);
- `test/prove_lingua.cpp` (`#include <algorithm>`), `test/prove_importatore.cpp` (la vista: su Windows file
  collegati e cartelle vere invece dei collegamenti simbolici), `test/prove_editor_missione.cpp` e
  `test/prove_pacchetto_missione.cpp` (chiudono i file prima di cancellare la cartella: §7);
- `engine/CMakeLists.txt`, solo con `WIN32`: la libreria `glibc_libm` (`engine/terzi/glibc_libm`) legata al nucleo (§5a);
- l'ordine delle estrazioni casuali reso esplicito in `missione_rapida.cpp`, `missili.cpp`, `artiglieria.cpp`,
  `effetti.cpp` (§5b): su Linux lo stesso ordine di prima.

**UTF-8.** Il manifesto mette la code page del processo a UTF-8 (`activeCodePage`, Windows 10 1903 o successivo):
`argv`, `fopen`, `std::filesystem::path` da `std::string` e i messaggi parlano UTF-8 come su Linux, anche con una
cartella utente accentata («C:\Users\Niccolò»). Provato sotto Wine: importazione da `Niccolò è qui\688 attack sub.zip`
verso una casa `casa àèìòù`, istantanea `c1 è.bmp`, nomi giusti su disco. Le variabili d'ambiente si leggono larghe
(`GetEnvironmentVariableW`) e si convertono a UTF-8.

## 4. Prove sotto Wine

```bash
# i casi della principale (riferimento.txt)
CARTELLA=$PWD/engine/build_win/casi bash tools/regressione/casi.sh $PWD/engine/build_win/m688_wine
# il rilievo del Classico (0 su 110)
CARTELLA=$PWD/engine/build_win/rilievo bash tools/regressione/rilievo_classico.sh $PWD/engine/build_win/rilievo_wine
# la suite
WINE_SENZA_X=1 tools/windows/wine_688.sh engine/build_win/prove.exe
```

Tutto insieme, diviso in parti che girano in parallelo (dal 23/12/2026): `tools/windows/verifica_wine_parallela.sh
[--riprendi] [6]`. Ogni quota della suite ha la sua cartella temporanea: Wine ignora `TMP` dell'ambiente Linux, quindi lo
script lo imposta con `cmd /c "set TMP=..."`. I pacchetti estratti si provano con
`tools/rilascio/verifica_pacchetto_windows.sh ZIP CARTELLA`; le tre build si rifanno con `tools/rilascio/compila_rilascio.sh`.

`m688_wine` e `rilievo_wine` sono due righe che chiamano `tools/windows/wine_688.sh` con l'eseguibile della build.
`WINE_SENZA_X=1` toglie `DISPLAY`: niente finestre sul desktop. Attenzione: `wineserver -k` chiude **tutti** i
programmi del prefisso, anche una suite che gira (successo il 15/12/2026); per fermare una partita in finestra basta
`timeout`.

Risultati finali del 15/12/2026, sera (build rifatte da zero dopo un riavvio forzato; `tools/windows/verifica_linux.sh`
e `verifica_wine.sh`, registri in `engine/build_linux_win/verifica.txt` e `engine/build_win/verifica.txt`):

| Prova | Linux (build_linux_win) | Windows sotto Wine |
|---|---|---|
| casi c1-c2, e1-e5, p1 | identici a `riferimento.txt` | identici a `riferimento.txt`, impronte e istantanee |
| casi in inglese | impronte come l'italiano | identici a Linux, impronte e istantanee |
| rilievo del Classico | 0 su 110 (it e en) | 0 su 110 (it e en) |
| `prove` | 1386 su 1386 | 1385 su 1386: rossa solo `acint` (§7) |
| `prove_lingua` | 5 su 5 | 5 su 5 |
| `prove_importatore` | 8 su 10 | 8 su 10 |
| serie S, 2 partite da 1800 s | | tracce `.m688tr` identiche byte per byte a Linux |

`prove_importatore` 8 su 10 su tutti e due: durante la suite la principale ha aggiunto la ricetta del Classico inglese
(`classico_en.ricetta.tsv`), cosi' i file importati sono 43 e il binario compilato prima ne aspettava 42. Non riguarda
Windows.

Pacchetti estratti sotto Wine (solo le DLL del pacchetto, `WINEPATH` vuota):

| Prova | Esito |
|---|---|
| base: importazione dalla copia del 1989 | 42 su 42 in `%APPDATA%\melchior688\originale`, vista con hard link |
| base: casi | identici a `riferimento.txt` |
| privato: casi in italiano e in inglese | identici a Linux |
| menu con la musica FM (driver audio `disk`) | 22 s, picco 0,16 |
| partita in finestra (driver video `offscreen`) | 40 s di Enhanced, audio presente |
| serie S (`serie_sandbox`) e A (`serie_ab`) | tracce, riassunti e pagine scritti, nessuna console aperta |
| nomi accentati (cartella `Niccolò è qui`, casa `casa àèìòù`) | giusti su disco |

Verifica del 23/12/2026 (v0.5.1, build rifatte da zero): casi identici a Linux in italiano e in inglese, rilievo 0 su
110 nelle due lingue, suite 1394 su 1394 con gli stessi 3.200.332 controlli di Linux, `prove_importatore` 10 su 10. I due
pacchetti estratti: casi, schermate, musica, serie S (tracce identiche byte per byte a Linux) e A, importazione 43 su 43.

Verifica del 25/12/2026 (v0.6.0, build rifatte da zero): casi identici a Linux in italiano e in inglese, rilievo 0 su
110 nelle due lingue, suite 1458 su 1458 con gli stessi 3.373.358 controlli di Linux, `prove_importatore` 10 su 10. I due
pacchetti estratti: casi, schermate, musica, serie S (tracce identiche byte per byte a Linux) e A, importazione 43 su 43.

Verifica del 31/12/2026 (v0.7.0, build rifatte da zero): casi identici a Linux in italiano e in inglese, rilievo 0 su
110 nelle due lingue, suite 1512 su 1512 con 3.382.463 controlli, `prove_importatore` 10 su 10. Su Linux i casi sono 1514:
i due in piu' (`prove_rete_postazioni.cpp`, il collegamento col tablet) su Windows non si compilano ancora. I due pacchetti
estratti: casi, schermate, musica, serie S (tracce identiche byte per byte a Linux) e A, importazione 43 su 43. Tutta la
catena, dalla compilazione alle prove, si lancia con `tools/rilascio/prepara_tutto.sh AAAA-MM-GG`.

## 5. Partite identiche a Linux: la libreria matematica e l'ordine degli argomenti

Le prime prove sotto Wine davano impronte diverse in c2, e1, e2, e4, e5, due partite del rilievo (SCENE8A semi 4 e 5)
e missioni rapide diverse a parita' di codice (altre posizioni, perfino un'altra classe di nave). Le cause erano due.

### 5a. Le funzioni matematiche

Confronto funzione per funzione (`tools/windows/prove_libm/confronto_libm.cpp`, 20 000 argomenti ciascuna, e
`confronto_bordi.cpp`: argomenti enormi, minuscoli, subnormali, infiniti, NaN), Linux contro Wine:

- uguali: `exp`, `log`, `log2`, `exp2`, `pow` (glibc e il CRT di Wine usano lo stesso codice di ARM) e le funzioni
  esatte per IEEE 754 (`sqrt`, `fmod`, `floor`, `ceil`, `round`, `lround`, `trunc`, `remainder`);
- diverse nell'ultima cifra: `sin`, `cos`, `tan`, `atan`, `atan2`, `asin`, `acos`, `log10`, `expm1`, `cbrt`, `tanh`,
  `erfc`, `hypot` (glibc usa il codice IBM e il suo, Wine quello di musl). Su un Windows vero la UCRT di Microsoft ha
  implementazioni ancora diverse, che su alcuni processori scelgono da sole le varianti FMA.

Soluzione, solo nella build Windows: le funzioni di **glibc 2.41** compilate nel gioco (`engine/terzi/glibc_libm`,
LGPL-2.1 o successiva, README li'), collegate prima della UCRT: sin, cos, tan, atan, atan2, asin, acos, atanh, log1p,
exp, exp2, expm1, log, log2, log10, pow, cbrt, tanh, erf, erfc, hypot, e per uso interno frexp e ldexp. I file di
`sysdeps/ieee754/dbl-64` sono copiati senza modifiche; `shim/` sostituisce gli header interni di glibc. Due trappole
trovate: il codice IBM sceglie le tabelle con `#ifdef BIG_ENDI` (va definita solo `LITTLE_ENDI`), e `cbrt` confronta
`fpclassify(x) <= FP_ZERO`, che vale solo con le costanti di glibc (in mingw `FP_NORMAL` e' minore di `FP_ZERO`): lo
shim ha un `math.h` con le costanti di glibc. Dopo: tutte le funzioni identiche bit per bit a Linux, anche ai bordi; gli
eseguibili chiedono alla UCRT solo funzioni esatte (`llvm-objdump -p`).

Sorgenti: `glibc-2.41.tar.xz` da ftp.gnu.org (15/12/2026, col permesso dell'utente). La firma e' della chiave
FD19E6D31B192EE4DC63EAD3DC2B16215ED5412A, che qui non c'e' (scaricarla sarebbe un altro download); l'impronta coincide
con due fonti indipendenti: MD5 `19862601af60f73ac69e067d3e9267d4` del libro LFS 12.3 e SHA-512 `894a3e5a796b...` del
Manifest di Gentoo (19 344 868 byte). Estratto in `tools/windows/glibc-2.41-src` (solo libm e header).

glibc su x86-64 sceglie con `ifunc` la variante per il processore. Questa macchina (Xeon E5-2696 v2, AVX senza FMA)
usa le varianti `-avx`, che sono lo stesso C con la codifica VEX: identiche alle generiche, quelle compilate per
Windows. **Su un Linux con FMA** (quasi tutti i processori dal 2013) glibc sceglie le varianti `-fma` di sin, cos, tan,
atan, atan2, asin, exp, log, pow, che possono dare un altro ultimo bit: le impronte Linux potrebbero cambiare da un
processore all'altro, mentre quelle Windows no. Da verificare su una macchina con FMA, se serve.

### 5b. L'ordine di valutazione degli argomenti

C++ non fissa l'ordine in cui si valutano gli argomenti di una chiamata. GCC su x86-64 li valuta da destra a sinistra,
clang da sinistra a destra (`tools/windows/ordine/prova_ordine.cpp`, `prova_ordine2.cpp`). Vale anche per i costruttori
con le tonde, per le chiamate di metodo e per gli **operatori sovraccaricati** (`Vec2 + Vec2`, concatenazioni di
`std::string`); non per gli operatori su `double`, `&&`, `||`, `?:`, le liste fra graffe e i dichiaratori separati da
virgola, che vanno da sinistra in tutti e due. Se due argomenti estraggono dallo stesso generatore, Linux e Windows
prendono i numeri in ordine diverso.

`tools/windows/ordine/cerca_ordine.py` elenca le istruzioni con due o piu' estrazioni (`uniforme`, `prossimo`, gli aiuti
come `gauss` e `normale`, e ogni chiamata che riceve un `Casuale`); rivisti a mano i 205 candidati, quelli davvero
dipendenti dall'ordine erano 14, ora scritti con l'ordine di GCC reso esplicito (una variabile locale prima della
chiamata), cosi' Linux resta identico e clang fa lo stesso:

- `missioni/src/missione_rapida.cpp`: `trova`, `partenza`, i sottomarini della caccia (`polare(c, uniforme, raggio *
  sqrt(uniforme))` e simili, 5 punti) e i due `aggiungi(..., trova(...), ..., r_.uniforme(...))`, dove `trova` estrae
  anche lei;
- `nucleo/src/missili.cpp`: il punto di caduta di un missile che sorvola la terra;
- `nucleo/src/artiglieria.cpp`: la dispersione dei colpi (2 punti);
- `grafica/src/effetti.cpp`: i pennacchi delle esplosioni subacquee (4 punti, solo grafica).

Resta un rischio che lo scanner non vede: due argomenti che cambiano lo stesso stato senza passare dal generatore (per
esempio due chiamate che aggiungono unita'). Le prove qui sotto non ne hanno trovati.

## 6. Il pacchetto

```bash
tools/rilascio/pacchetto_windows.sh engine/build_win_rel/melchior688.exe            # privato
BASE=si tools/rilascio/pacchetto_windows.sh engine/build_win_rel/melchior688.exe    # distribuibile, senza file EA
```

Gemello di `pacchetto_linux.sh` (stessi dati, stesse esclusioni, stesso manuale con `manuale/en`, stesso `licenze.py`):

- `bin\`: `melchior688.exe`, `serie_sandbox.exe`, `serie_ab.exe`, `SDL3.dll`, `libc++.dll`, `libunwind.dll`. Lo
  script controlla con `llvm-objdump -p` ogni eseguibile e DLL del pacchetto: le importazioni sono solo fra di loro o
  di Windows (`KERNEL32`, `USER32`, `GDI32`, `SHELL32`, `ADVAPI32`, `OLE32`, `OLEAUT32`, `IMM32`, `SETUPAPI`,
  `VERSION`, `WINMM`, `msvcrt` per `SDL3.dll`, la UCRT `api-ms-win-crt-*`); se no si ferma;
- `data\`, `manuale\`, `LICENZE\` (in piu': `LLVM-libcxx-libunwind.txt`, `mingw-w64-runtime.txt`; senza `sndio.txt`),
  `LEGGIMI.txt`, `README.txt`, `688.bat`; i testi con gli a capo di Windows;
- lo zip ha una sola cartella in cima, i nomi in ordine; accanto il `.sha256`.

Dimensioni del 15/12/2026: base 233 MB (il tar.xz Linux 218 MB), privato 288 MB (Linux 261 MB), in `rilascio/` col
`.sha256`. Contro la versione del pomeriggio in piu' `LICENZE/glibc-libm-LGPL-2.1.txt`. Lo zip comprime meno di xz, ma si apre su Windows
senza programmi in piu'.

Il pacchetto base sotto Wine, isolato nel prefisso: importazione 42 su 42 in
`C:\users\<utente>\AppData\Roaming\melchior688\originale`, poi i casi come la build di sviluppo. In inglese il
Classico del pacchetto base mostrava le scritte della traduzione («BACK ... MAX») invece di quelle del 1989
(«REV ... FLANK»), uguale col pacchetto base Linux: non e' di Windows. La principale lo corregge con una ricetta nuova
dell'importatore (sera del 15/12): **i pacchetti base Linux e Windows vanno rifatti dopo la sua correzione**.

## 7. La suite sotto Wine

La prima suite sotto Wine (prima di glibc e dell'ordine degli argomenti) aveva cinque rosse:

- `editor: missione nuova...` e `pacchetto: esportato e importato...`: le prove cancellavano la cartella con dentro
  un file ancora aperto da un `std::ifstream`; su Windows (vero o Wine) un file aperto non si cancella
  («violazione di condivisione»). Corretto nelle prove, chiudendo i flussi prima di `remove_all`;
- le due prove dello scenario delle missioni rapide: funzioni matematiche e ordine degli argomenti (§5), corrette;
- `acint: il DEMON...`, qui sotto. E' l'unica rimasta (1385 su 1386).

Una prova rossa trovata, che non e' di Windows: `acint: il DEMON con le pale della classe porta a PROBSUB`
(`test/prove_acint.cpp`) scorre `voce_libreria(...)->righe` di un `std::optional` temporaneo, gia' distrutto quando il
ciclo parte. Su Linux la memoria liberata resta quasi intatta (la prima riga letta e' spazzatura) e la prova passa;
sotto Windows le righe lette sono zero e fallisce. Con i dati giusti (la voce in una variabile) fallisce anche su
Linux: esce POSSUB, non PROBSUB, perche' la seconda voce retta (la Slava) non e' un sottomarino. La prova e' rimasta
com'era; la correzione (prova o logica) e' di chi cura l'ACINT (segnalato alla principale).

## 8. Da provare su un Windows vero

- Avvio con doppio clic su `688.bat` e su `bin\melchior688.exe`: si apre il menu, nessuna console dietro; SmartScreen
  (eseguibili non firmati).
- Grafica (Direct3D 11 / OpenGL di SDL3), schermo intero e finestra, scala HiDPI (125 %, 150 %).
- Audio: musica FM, MT-32 e titoli del 1989; i suoni del Classico e dell'Enhanced.
- Tastiera italiana: AltGr, `[` `]`, i tasti numerici; il tasto L (lingua) e M (musica).
- Pacchetto base: ricerca automatica della copia del 1989 (casa, `C:\GOG Games`, altri dischi), la finestra di
  scelta della cartella (`C`), il percorso a mano (`P`), l'importazione e la vista con gli hard link (e la copia se il
  pacchetto sta su un altro disco rispetto a `%APPDATA%`).
- Cartella utente con lettere accentate e pacchetto in un percorso con spazi e accenti.
- Le serie S e A dalle regolazioni della sandbox: nessuna finestra di console che lampeggia, l'avanzamento sale.
- Da `cmd` o PowerShell: `bin\melchior688.exe --lingua en --missione SCENE1A --secondi 60 --istantanea prova.bmp`
  stampa nella stessa console.
- Le impronte dei casi (`--istantanea`) confrontate con `tools/regressione/riferimento.txt`: dicono se la UCRT di
  Microsoft cambia le partite (§5).
- Il pacchetto in `C:\Program Files` (sola lettura): il gioco deve scrivere solo in `%APPDATA%`.

## 9. Per il README

Testo e immagini da portare nel README del repo (la fonte, `tools/rilascio/repo/README.md`, la aggiorna la
principale). Le immagini sono in `docs/immagini_windows/`; vanno copiate in `tools/rilascio/repo/immagini/`, che
`esporta_repo.sh` mette in `docs/immagini_readme/`.

**Immagini** (640x480, prodotte da `melchior688.exe` del pacchetto sotto Wine con `--istantanea`; il gioco disegna da
se' ogni pixel, quindi sono identiche a quelle Linux):

- `scelta_missione_windows.png`: la scelta della missione, in inglese (`--lingua en --schermata scelta`);
- `sonar_enhanced_windows.png`: la stazione sonar dell'Enhanced, cascata e LOFAR (caso e1, in inglese);
- `sonar_gibilterra_windows.png`: il sonar a Gibilterra col traffico civile (caso e5, in inglese).

**Novita'** (una riga per l'elenco delle novita'): versione per Windows 10 e 11 a 64 bit, compilata da Linux con
llvm-mingw; le partite sono identiche a quelle Linux numero per numero (stesso seme, stesso codice, stessi replay),
perche' il gioco porta con se' le funzioni matematiche di glibc e fissa l'ordine delle estrazioni casuali.

**Scaricare e avviare su Windows**

- Scaricare `melchior688-anteprima-AAAA-MM-GG-windows-x86_64.zip` dalle release ed estrarlo tutto, dove si vuole
  (anche in una cartella con spazi o lettere accentate). Niente installazione.
- Avviare `688.bat`, o `bin\melchior688.exe` con un doppio clic: si apre il menu. Gli eseguibili non sono firmati: la
  prima volta SmartScreen puo' chiedere «Ulteriori informazioni», poi «Esegui comunque».
- Il pacchetto distribuibile non contiene file di Electronic Arts: al primo avvio il gioco cerca la copia DOS di
  *688 Attack Sub* (cartella utente, `C:\GOG Games`, `C:\Games`, `C:\DOSBox`, gli altri dischi) o la fa scegliere, e ne
  ricava font, palette, missioni e musica in `%APPDATA%\melchior688\originale\`. Da riga di comando:
  `bin\melchior688.exe --importa "C:\Giochi\688 attack sub"` (anche lo zip).
- Lingua: tasto L nel menu, o `688.bat --lingua en`. Da `cmd` o PowerShell le opzioni vanno al gioco e i messaggi
  escono nella stessa console.
- Il gioco scrive solo in `%APPDATA%\melchior688\` (partite, carriera, replay, preferenze, tasti) e
  `%LOCALAPPDATA%\melchior688\` (cache), mai nella cartella del pacchetto.

**Requisiti (Windows)**: Windows 10 versione 1903 o successiva, o Windows 11, a 64 bit; scheda grafica con driver
aggiornati (Direct3D 11 o OpenGL). SDL3 e il runtime C++ (`libc++.dll`, `libunwind.dll`) sono nel pacchetto; il resto
(la UCRT) e' gia' in Windows.

**Compilare per Windows (da Linux)**

La toolchain non sta nel repo (oltre 1 GB): si scarica in `tools/windows/`.

```bash
# llvm-mingw 20261117 (UCRT, host Linux x86-64): github.com/mstorsjo/llvm-mingw/releases
tar -xf llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64.tar.xz -C tools/windows && mv tools/windows/llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64 tools/windows/llvm-mingw
# SDL3 3.2.10 per MinGW: github.com/libsdl-org/SDL/releases (SDL3-devel-3.2.10-mingw.tar.gz)
mkdir -p tools/windows/sdl3 && tar -xzf SDL3-devel-3.2.10-mingw.tar.gz -C tools/windows/sdl3 --strip-components=1
# build di rilascio e pacchetto
cmake -S engine -B engine/build_win_rel -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/tools/windows/toolchain-mingw.cmake \
      -DCMAKE_BUILD_TYPE=Release -DM688_RILASCIO=ON
ninja -C engine/build_win_rel melchior688 serie_sandbox serie_ab
BASE=si tools/rilascio/pacchetto_windows.sh engine/build_win_rel/melchior688.exe
```

Le prove girano sotto Wine (`tools/windows/wine_688.sh`, `tools/windows/verifica_wine.sh`); dettagli in
`docs/32_windows.md`. Le funzioni matematiche di glibc 2.41 che la build Windows compila sono gia' nel repo
(`engine/terzi/glibc_libm`, LGPL-2.1 o successiva).

**Struttura del repository** (righe nuove):

```
engine/terzi/glibc_libm/   funzioni matematiche di glibc 2.41 per la build Windows (LGPL-2.1+)
tools/windows/             toolchain CMake per llvm-mingw, manifesto, script di build e di prova sotto Wine
docs/32_windows.md         la versione Windows: come si compila, cosa cambia, cosa resta da provare
```

`tools/rilascio/esporta_repo.sh` porta di `tools/windows/` solo questi file nostri (`*.cmake`, `*.sh`, `*.rc`,
`*.manifest`, `ordine/` e `prove_libm/` coi sorgenti), non llvm-mingw, SDL3, i download e il prefisso di Wine.

**Licenze** (righe nuove per la sezione delle licenze): glibc 2.41, funzioni matematiche (LGPL-2.1 o successiva);
LLVM libc++ e libunwind (Apache-2.0 con le eccezioni LLVM), nel pacchetto Windows; runtime di mingw-w64.
