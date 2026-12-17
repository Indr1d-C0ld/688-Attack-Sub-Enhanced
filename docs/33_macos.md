# 33. Versione per macOS

Un'app universale (Apple Silicon e Intel) per macOS 13.3 (Ventura) o successivo, compilata su un Mac vero dalle GitHub Actions
(`.github/workflows/macos.yml`). Il gioco su Linux e su Windows non cambia. Proposta come contributo esterno il
16/12/2026.

## 1. Compilare

Su un Mac con gli strumenti di Xcode (`xcode-select --install`), CMake e Ninja (Homebrew o il venv del progetto):

```bash
# SDL3 3.2.10 universale, una volta sola
git clone --depth 1 --branch release-3.2.10 https://github.com/libsdl-org/SDL.git /tmp/sdl3-src
cmake -S /tmp/sdl3-src -B /tmp/sdl3-build -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3 \
      -DCMAKE_INSTALL_PREFIX=$PWD/tools/deps/sdl3-macos -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TESTS=OFF
cmake --build /tmp/sdl3-build && cmake --install /tmp/sdl3-build
# sviluppo (dati del progetto, come engine/build)
cmake -S engine -B engine/build_mac -G Ninja -DCMAKE_PREFIX_PATH=$PWD/tools/deps/sdl3-macos
cmake --build engine/build_mac && ctest --test-dir engine/build_mac --output-on-failure
# rilascio universale e pacchetto
cmake -S engine -B engine/build_mac_rel -G Ninja -DCMAKE_BUILD_TYPE=Release -DM688_RILASCIO=ON \
      -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3 \
      -DCMAKE_PREFIX_PATH=$PWD/tools/deps/sdl3-macos
cmake --build engine/build_mac_rel --target melchior688 serie_sandbox serie_ab
BASE=si SDL3=$PWD/tools/deps/sdl3-macos/lib/libSDL3.0.dylib tools/rilascio/pacchetto_macos.sh engine/build_mac_rel/melchior688
```

Senza un Mac basta il workflow: a ogni push compila su `macos-15` (Apple Silicon, app universale) e su
`macos-15-intel`, lancia le prove e i casi, e carica lo zip dell'app come artefatto (`melchior688-macos-universal`).

## 2. Cosa cambia nel codice

Su Linux e Windows ogni funzione fa quello che faceva prima.

| Dove | macOS |
|---|---|
| `nucleo/src/sistema.cpp`, `eseguibile_in_corso()` | `_NSGetExecutablePath`, poi `weakly_canonical` (macOS non ha `/proc/self/exe`) |
| `cartella_dati_utente()`, `cartella_config_utente()` | `~/Library/Application Support/melchior688` (una cartella sola, come `%APPDATA%` su Windows); `$XDG_DATA_HOME` vale ancora |
| `cartella_cache_utente()` | `~/Library/Caches/melchior688`; `$XDG_CACHE_HOME` vale ancora |
| `app/percorsi_pacchetto.hpp`, `radice_pacchetto()` | se l'eseguibile sta in `Contents/MacOS`, i dati in `Contents/Resources`; altrimenti come prima (`bin/..`) |
| `importatore/src/copia_originale.cpp` | la copia del 1989 si cerca anche in `/Volumes` (dischi e immagini) e `/Applications`, al posto di `/media` |
| `engine/CMakeLists.txt` | `glibc_libm` anche con `APPLE`, con `-force_load`; `-ffp-contract=off`; RPATH `@executable_path/../Frameworks` senza le opzioni di GNU ld |
| `terzi/glibc_libm/shim/glibc_compat.h` | `#undef __FP_FAST_FMA` (§3) |
| `terzi/glibc_libm/shim/math-barriers.h` | le barriere di glibc per arm64 (registri `w`), oltre a quelle x86-64 (`x`) |
| `terzi/glibc_libm/glibc_libm.c` | `__sincos_stret` e `__exp10` (§3) |
| `tools/pipeline/licenze.py` | `--testi CARTELLA`: i testi delle licenze da `LICENZE/` quando manca `tools/deps` (§4) |

**macOS 13.3 o successivo.** `importatore/src/numeri_python.cpp` usa `std::to_chars` dei `double` (le cifre piu' corte
come `repr` di Python, che le impronte dell'importazione devono riprodurre), e la libc++ di Apple lo ha solo da macOS
13.3. `engine/CMakeLists.txt` mette `CMAKE_OSX_DEPLOYMENT_TARGET` a 13.3. Per scendere a macOS 11 servirebbe un'altra
via per quelle cifre (per esempio Ryu, o `snprintf` con un controllo di andata e ritorno), che dia esattamente le stesse
di Python anche nei casi limite.

Lua resta con `LUA_USE_POSIX`, come su Linux. `serie_sandbox` e `serie_ab` stanno accanto al gioco in
`Contents/MacOS`, dove `main.cpp` li cerca gia'.

## 3. Partite identiche a Linux

Come su Windows (docs/32_windows.md §5) la libm del sistema, qui quella di Apple, da' altri numeri nell'ultima cifra.
Le stesse funzioni di glibc 2.41 (`engine/terzi/glibc_libm`) entrano negli eseguibili. Su macOS ci sono cinque trappole in
piu':

- **FMA.** clang fonde `a*b+c` in una sola istruzione FMA dove il processore la ha (`-ffp-contract=on` di
  predefinito), e la FMA arrotonda una volta sola. Tutti gli Apple Silicon hanno la FMA; GCC su x86-64 e llvm-mingw
  non la usano senza `-march`. `-ffp-contract=off` su tutto il progetto, solo con `APPLE`.
- **FMA dentro glibc.** Su arm64 clang definisce `__FP_FAST_FMA`, e `log`, `log2`, `pow`, `hypot` e le funzioni di
  `dla.h` (`sin`, `cos`, `tan`, `atan`, `atan2`, `asin`) prendono la via scritta con `__builtin_fma`, che
  `-ffp-contract=off` non tocca. `shim/glibc_compat.h` toglie la macro: ogni architettura fa i conti di glibc per
  x86-64. Senza, il caso e5 dava un'altra impronta solo su arm64.
- **ld64 e l'archivio.** ld64 trova `sin`, `cos`, `pow`... in libSystem (che arriva anche col `-lm` di Lua) e non
  prende gli oggetti di `libglibc_libm.a`. `-force_load` li mette in ogni eseguibile.
- **`__sincos_stret`.** clang su Darwin unisce `sin(x)` e `cos(x)` dello stesso `x` in una chiamata a
  `__sincos_stret`, della libm di Apple. `glibc_libm.c` la definisce con `__sin` e `__cos` di glibc.
- **`__exp10`.** clang su Darwin riscrive `pow(10, x)` in `__exp10(x)`. `glibc_libm.c` la definisce come
  `__pow(10.0, x)`, cioe' quello che il sorgente chiedeva.

Le barriere di glibc (`math_opt_barrier`, `math_force_eval`) erano scritte per x86-64 (`"x"`, i registri SSE) e su arm64
non compilavano: ora c'e' anche la variante di glibc per aarch64 (`"w"`). Non cambiano i calcoli.

`pacchetto_macos.sh` controlla con `nm -u`, per arm64 e per x86_64, che nessun eseguibile chieda a macOS una di quelle
funzioni. L'ordine degli argomenti (§5b del 32) era gia' reso esplicito per clang: macOS usa lo stesso libc++ di
llvm-mingw.

## 4. Il pacchetto

`tools/rilascio/pacchetto_macos.sh`, gemello di `pacchetto_linux.sh` (stessi dati, stesse esclusioni, stesso
`licenze.py`):

```
melchior688-anteprima-AAAA-MM-GG-macos-universal.zip
  melchior688-anteprima-.../LEGGIMI.txt, README.txt
  melchior688-anteprima-.../Melchior688.app/Contents/
    Info.plist
    MacOS/       melchior688, serie_sandbox, serie_ab (universali)
    Frameworks/  libSDL3.0.dylib (universale)
    Resources/   data/, manuale/ (se rilascio/manuale ha i PDF), LICENZE/, LEGGIMI.txt, README.txt
```

Controlli: ogni binario ha arm64 e x86_64 (`lipo`); le dipendenze sono solo di macOS o `@rpath/libSDL3.0.dylib`
(`otool -L`); le funzioni matematiche vengono da glibc (§3). Con `BASE=si` (il pacchetto del workflow) niente file
dell'originale ne' MT-32; senza, come per Linux, servono i WAV MT-32 (`MT32=`, predefinita
`~/Library/Caches/melchior688/mt32`) e lo zip prende «-PRIVATO».

Un clone pubblico non ha `tools/deps` (i sorgenti e il sysroot da cui `licenze.py` copia i testi delle licenze): lo
script passa allora `--testi LICENZE`, e `licenze.py` prende i testi dalla cartella `LICENZE/` del progetto, gli
stessi file.

L'app e' firmata «ad hoc» (`codesign -s -`), che basta perche' giri su Apple Silicon, ma non e' firmata da uno
sviluppatore Apple ne' autenticata («notarized»): Gatekeeper la ferma al primo avvio. Il LEGGIMI spiega come aprirla
(«Apri comunque» in Privacy e sicurezza, o `xattr -dr com.apple.quarantine`). Per toglierlo servirebbe un account
Apple Developer (99 USD l'anno), `codesign` con un certificato Developer ID e `notarytool`.

## 5. Prove

Il workflow, a ogni push:

| Prova | macos-15 (Apple Silicon) | macos-15-intel |
|---|---|---|
| compilazione | universale (arm64 e x86_64) | x86_64 |
| `ctest` (prove, prove_lingua, prove_importatore, prove_museo, prove_frecce, prove_menu) | arm64 | x86_64 |
| casi c1-c2, e1-e5, p1 contro `tools/regressione/riferimento.txt` | arm64 e x86_64 (Rosetta) | x86_64 |
| pacchetto base | zip caricato come artefatto | |

I casi girano con l'eseguibile della build di rilascio in una cartella fatta come il pacchetto (`bin/`,
`Frameworks/`, `data/` collegata al progetto): il gioco trova i dati da se'. Le prove con la finestra scelgono da se' il
driver `dummy` di SDL.

Tre prove corrette, tutte per lo stesso errore: tenevano un puntatore dentro un valore temporaneo, distrutto a fine
istruzione, e lo usavano nell'istruzione dopo. Su Linux la memoria liberata restava intatta e le prove passavano; su
macOS (libc++ e l'allocatore di Apple) leggevano zeri. Ora il valore sta in una variabile:

- `test/prove_cerimonia.cpp`, «cartolina dell'affondamento»: `nave_in_foto(mondo_scena(...), 7)`;
- `test/prove_libreria_missioni.cpp`, S01 «Vestfjord»: `obiettivo(m.esito_dettagliato(), "classificato")`;
- `test/prove_rilevatore_righe.cpp`, due prove: `vicina(ril.confermate(), ...)`.

Gli altri usi di quelle funzioni coi temporanei finiscono nella stessa istruzione, e vanno bene. E' lo stesso genere di
errore della prova `acint` del 32 §7.

## 6. Da provare su un Mac vero, a mano

- Doppio clic sull'app scaricata: Gatekeeper, poi «Apri comunque»; si apre il menu.
- Grafica (Metal di SDL3), schermo intero e finestra, schermi Retina.
- Audio: musica FM, MT-32 e titoli del 1989; i suoni del Classico e dell'Enhanced.
- Tastiera italiana e statunitense dei Mac: `[` `]`, i tasti numerici (molti portatili non li hanno), i tasti L e M.
- Pacchetto base: ricerca della copia del 1989 (casa, `/Applications`, `/Volumes`), la finestra di scelta,
  l'importazione in `~/Library/Application Support/melchior688/originale`.
- Le serie S e A dalle regolazioni della sandbox.
- L'app in `/Applications` (sola lettura per l'utente): il gioco deve scrivere solo in `~/Library`.
