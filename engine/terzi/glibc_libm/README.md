# Funzioni matematiche di glibc 2.41 per la build Windows

Solo per Windows e macOS (`engine/CMakeLists.txt`, `if(WIN32 OR APPLE)`), mai su Linux: docs/32_windows.md §5 e
docs/33_macos.md.

- Origine: `glibc-2.41.tar.xz` da ftp.gnu.org (15/12/2026, col permesso dell'utente; firma della chiave
  FD19E6D31B192EE4DC63EAD3DC2B16215ED5412A non verificabile senza la chiave, impronta controllata: MD5
  19862601af60f73ac69e067d3e9267d4 come il libro LFS 12.3, SHA-512 894a3e5a796b... come il Manifest di Gentoo,
  19 344 868 byte).
- `dbl-64/`: i file di `sysdeps/ieee754/dbl-64` **senza modifiche** (sin, cos, tan, atan, atan2, asin, acos, atanh,
  log1p, exp, exp2, expm1, log, log2, log10, pow, cbrt, tanh, erf, erfc, hypot e le loro tabelle).
- `shim/`: header scritti qui al posto di quelli interni di glibc (macro, barriere, endian); non cambiano i calcoli.
  `shim/math_private.h` riprende le macro di `sysdeps/generic/math_private.h`.
- `glibc_libm.c`: i nomi pubblici.
- Licenza: LGPL-2.1 o successiva (`COPYING.LIB`), compatibile col GPL-3.0 del progetto; nel pacchetto Windows in
  `LICENZE/glibc-libm-LGPL-2.1.txt`.

Si compilano come glibc su x86-64 senza FMA (le varianti `-avx` che glibc sceglie su questa macchina sono lo stesso
codice con la codifica VEX). Su un processore con FMA glibc sceglie varianti diverse: vedi docs/32_windows.md §5.
