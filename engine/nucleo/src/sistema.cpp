#include "nucleo/sistema.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <system_error>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#else
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>   // _NSGetExecutablePath: macOS non ha /proc/self/exe (docs/33_macos.md)
#endif
#endif

namespace fs = std::filesystem;

namespace m688 {

#ifdef _WIN32

namespace {

std::wstring a_largo(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(static_cast<std::size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), w.data(), n);
    return w;
}

std::string a_utf8(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(static_cast<std::size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring variabile_larga(const wchar_t* nome) {
    const DWORD n = GetEnvironmentVariableW(nome, nullptr, 0);
    if (n == 0) return {};
    std::wstring w(n, L'\0');
    const DWORD letti = GetEnvironmentVariableW(nome, w.data(), n);
    w.resize(letti);
    return w;
}

// Un argomento per la riga di comando di Windows, come la spezza il CRT (CommandLineToArgvW): fra virgolette, con le
// barre rovesciate raddoppiate solo davanti a una virgoletta
std::wstring tra_virgolette(const std::wstring& a) {
    if (!a.empty() && a.find_first_of(L" \t\n\v\"") == std::wstring::npos) return a;
    std::wstring o = L"\"";
    std::size_t barre = 0;
    for (const wchar_t c : a) {
        if (c == L'\\') { ++barre; continue; }
        if (c == L'"') o.append(barre * 2 + 1, L'\\');
        else o.append(barre, L'\\');
        barre = 0;
        o += c;
    }
    o.append(barre * 2, L'\\');
    return o + L"\"";
}

}  // namespace

std::string variabile_ambiente(const char* nome) { return a_utf8(variabile_larga(a_largo(nome).c_str())); }

fs::path cartella_casa() {
    const std::wstring c = variabile_larga(L"USERPROFILE");
    return c.empty() ? fs::path{} : fs::path(c);
}

fs::path cartella_dati_utente_o_vuota() {
    if (const std::wstring x = variabile_larga(L"XDG_DATA_HOME"); !x.empty()) return fs::path(x) / "melchior688";
    if (const std::wstring a = variabile_larga(L"APPDATA"); !a.empty()) return fs::path(a) / "melchior688";
    return {};
}

fs::path cartella_dati_utente() {
    const fs::path d = cartella_dati_utente_o_vuota();
    return d.empty() ? fs::path(".") / "melchior688" : d;
}

fs::path cartella_config_utente() {
    if (const std::wstring a = variabile_larga(L"APPDATA"); !a.empty()) return fs::path(a) / "melchior688";
    return {};
}

fs::path cartella_cache_utente() {
    if (const std::wstring x = variabile_larga(L"XDG_CACHE_HOME"); !x.empty()) return fs::path(x) / "melchior688";
    if (const std::wstring a = variabile_larga(L"LOCALAPPDATA"); !a.empty()) return fs::path(a) / "melchior688";
    return {};
}

fs::path eseguibile_in_corso() {
    std::wstring w(MAX_PATH, L'\0');
    for (;;) {
        const DWORD n = GetModuleFileNameW(nullptr, w.data(), static_cast<DWORD>(w.size()));
        if (n == 0) return {};
        if (n < w.size()) { w.resize(n); return fs::path(w); }
        w.resize(w.size() * 2);
    }
}

unsigned long id_processo() { return GetCurrentProcessId(); }

double tempo_cpu_filo_s() {
    FILETIME creato, finito, nucleo, utente;
    if (!GetThreadTimes(GetCurrentThread(), &creato, &finito, &nucleo, &utente)) return 0.0;
    const auto cento_ns = [](const FILETIME& f) { return (static_cast<unsigned long long>(f.dwHighDateTime) << 32) | f.dwLowDateTime; };
    return static_cast<double>(cento_ns(nucleo) + cento_ns(utente)) * 1e-7;
}

int esegui(const std::vector<std::string>& argomenti, const fs::path& uscita) {
    if (argomenti.empty()) return -1;
    std::wstring riga;
    for (const auto& a : argomenti) riga += (riga.empty() ? L"" : L" ") + tra_virgolette(a_largo(a));
    STARTUPINFOW si{};
    si.cb = sizeof si;
    HANDLE file = INVALID_HANDLE_VALUE;
    if (!uscita.empty()) {
        SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};   // ereditabile: il figlio ci scrive
        file = CreateFileW(uscita.wstring().c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return -1;
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        si.hStdOutput = file;
        si.hStdError = file;
    }
    PROCESS_INFORMATION pi{};
    // CREATE_NO_WINDOW: dal gioco (sottosistema grafico) non si apre una console per ogni partita della serie
    const BOOL ok = CreateProcessW(a_largo(argomenti[0]).c_str(), riga.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr,
                                   nullptr, &si, &pi);
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    if (!ok) return -1;
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD codice = 1;
    GetExitCodeProcess(pi.hProcess, &codice);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return static_cast<int>(codice);
}

void prepara_console() {
    // sottosistema grafico lanciato da cmd o PowerShell: niente uscita propria, ci si aggancia alla console di chi lancia.
    // Con l'uscita gia' rediretta (file, tubo, Wine dal terminale) le maniglie ci sono e non si tocca niente
    const auto valida = [](DWORD quale) {
        const HANDLE h = GetStdHandle(quale);
        return h != nullptr && h != INVALID_HANDLE_VALUE;
    };
    if (!valida(STD_OUTPUT_HANDLE) && !valida(STD_ERROR_HANDLE) && AttachConsole(ATTACH_PARENT_PROCESS)) {
        FILE* f = nullptr;
        freopen_s(&f, "CONOUT$", "w", stdout);
        freopen_s(&f, "CONOUT$", "w", stderr);
    }
    if (GetConsoleWindow()) SetConsoleOutputCP(CP_UTF8);
    // a capo come su Linux ("\n", non "\r\n"): le uscite rediritte (casi di regressione, rilievo, serie) restano
    // identiche byte per byte a quelle Linux
    std::fflush(stdout);
    std::fflush(stderr);
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);
}

#else

std::string variabile_ambiente(const char* nome) {
    const char* v = std::getenv(nome);
    return v ? std::string(v) : std::string();
}

fs::path cartella_casa() {
    const char* h = std::getenv("HOME");
    return h && *h ? fs::path(h) : fs::path{};
}

#ifdef __APPLE__
// macOS (docs/33_macos.md): dati e preferenze in ~/Library/Application Support/melchior688, come %APPDATA% su Windows;
// la cache in ~/Library/Caches/melchior688. $XDG_DATA_HOME e $XDG_CACHE_HOME valgono ancora (le usano le prove)
fs::path cartella_dati_utente_o_vuota() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return fs::path(x) / "melchior688";
    if (const char* h = std::getenv("HOME"); h && *h) return fs::path(h) / "Library" / "Application Support" / "melchior688";
    return {};
}

fs::path cartella_dati_utente() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return fs::path(x) / "melchior688";
    const char* casa = std::getenv("HOME");
    return fs::path(casa ? casa : ".") / "Library" / "Application Support" / "melchior688";
}

fs::path cartella_config_utente() {
    const char* casa = std::getenv("HOME");
    return casa ? fs::path(casa) / "Library" / "Application Support" / "melchior688" : fs::path{};
}
#else
fs::path cartella_dati_utente_o_vuota() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return fs::path(x) / "melchior688";
    if (const char* h = std::getenv("HOME"); h && *h) return fs::path(h) / ".local" / "share" / "melchior688";
    return {};
}

fs::path cartella_dati_utente() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return fs::path(x) / "melchior688";
    const char* casa = std::getenv("HOME");
    return fs::path(casa ? casa : ".") / ".local" / "share" / "melchior688";
}

fs::path cartella_config_utente() {
    const char* casa = std::getenv("HOME");
    return casa ? fs::path(casa) / ".config" / "melchior688" : fs::path{};
}
#endif

fs::path cartella_cache_utente() {
    if (const char* x = std::getenv("XDG_CACHE_HOME"); x && *x) return fs::path(x) / "melchior688";
#ifdef __APPLE__
    if (const char* h = std::getenv("HOME"); h && *h) return fs::path(h) / "Library" / "Caches" / "melchior688";
#else
    if (const char* h = std::getenv("HOME"); h && *h) return fs::path(h) / ".cache" / "melchior688";
#endif
    return {};
}

fs::path eseguibile_in_corso() {
    std::error_code ec;
#ifdef __APPLE__
    uint32_t n = 0;
    _NSGetExecutablePath(nullptr, &n);   // la lunghezza, poi il percorso (puo' contenere collegamenti e "..")
    std::string b(n, '\0');
    if (_NSGetExecutablePath(b.data(), &n) != 0) return {};
    b.resize(std::char_traits<char>::length(b.c_str()));
    const auto p = fs::weakly_canonical(fs::path(b), ec);   // come /proc/self/exe: il file vero, senza collegamenti
    return ec ? fs::path{} : p;
#else
    const auto p = fs::read_symlink("/proc/self/exe", ec);
    return ec ? fs::path{} : p;
#endif
}

unsigned long id_processo() { return static_cast<unsigned long>(::getpid()); }

namespace {
std::string tra_apici(const std::string& s) {   // un argomento per la shell, tra apici
    std::string o = "'";
    for (const char c : s) o += c == '\'' ? std::string("'\\''") : std::string(1, c);
    return o + "'";
}
}  // namespace

int esegui(const std::vector<std::string>& argomenti, const fs::path& uscita) {
    if (argomenti.empty()) return -1;
    std::string cmd;
    for (const auto& a : argomenti) cmd += (cmd.empty() ? "" : " ") + tra_apici(a);
    if (!uscita.empty()) cmd += " > " + tra_apici(uscita.string()) + " 2>&1";
    return std::system(cmd.c_str());
}

void prepara_console() {}

#endif

}  // namespace m688
