#!/bin/bash
# Lancia un eseguibile della build Windows del 688 sotto Wine, in un prefisso tutto suo su Data (non ~/.wine), con le
# DLL di SDL3 e di llvm-mingw (libc++, libunwind) trovate per WINEPATH (WINEPATH= vuota: solo quelle accanto all'exe,
# per provare un pacchetto). Uso: wine_688.sh PROGRAMMA.exe [ARGOMENTI...]
# Scritto il 15/12/2026 (docs/32_windows.md). Senza DISPLAY (o con WINE_SENZA_X=1) gira senza finestre.
W=$(cd "$(dirname "$0")" && pwd)
export WINEPREFIX=${WINEPREFIX:-$W/wineprefix}
export WINEDEBUG=${WINEDEBUG:--all}
export WINEDLLOVERRIDES=${WINEDLLOVERRIDES:-mscoree,mshtml=}
export WINEPATH="${WINEPATH-Z:${W//\//\\}\\sdl3\\x86_64-w64-mingw32\\bin;Z:${W//\//\\}\\llvm-mingw\\x86_64-w64-mingw32\\bin}"
[ "${WINE_SENZA_X:-}" = 1 ] && unset DISPLAY WAYLAND_DISPLAY
if [ ! -d "$WINEPREFIX" ]; then wineboot -i > /dev/null 2>&1; fi
exec wine "$@"
