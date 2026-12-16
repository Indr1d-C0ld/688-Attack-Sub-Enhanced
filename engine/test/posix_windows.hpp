#pragma once
// Le prove che cambiano l'ambiente (XDG_DATA_HOME, XDG_CACHE_HOME) usano setenv/unsetenv di POSIX. Su Windows non ci
// sono: questo header, incluso a forza solo nella build Windows (engine/CMakeLists.txt, docs/32_windows.md), li fa con
// _putenv_s, che aggiorna anche l'ambiente del processo letto da GetEnvironmentVariableW (nucleo/sistema.cpp)
#ifdef _WIN32
#include <cstdlib>

inline int setenv(const char* nome, const char* valore, int) { return _putenv_s(nome, valore); }
inline int unsetenv(const char* nome) { return _putenv_s(nome, ""); }
// le prove passano spesso un std::filesystem::path(...).c_str(), che su Windows e' wchar_t*
inline int setenv(const char* nome, const wchar_t* valore, int) {
    wchar_t largo[256] = {};
    for (int i = 0; nome[i] && i < 255; ++i) largo[i] = static_cast<wchar_t>(nome[i]);   // i nomi sono ASCII
    return _wputenv_s(largo, valore);
}
#endif
