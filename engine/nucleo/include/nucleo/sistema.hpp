#pragma once
// Le poche cose che dipendono dal sistema operativo (docs/32_windows.md): le cartelle dell'utente, l'eseguibile in
// corso, il lancio di un altro programma (le serie della sandbox), il numero del processo e la console.
// Su Linux fanno esattamente quello che il codice faceva prima, sparso nei vari file:
//   dati    $XDG_DATA_HOME/melchior688, se no ~/.local/share/melchior688
//   config  ~/.config/melchior688 (preferenze.toml e tasti.toml)
//   cache   $XDG_CACHE_HOME/melchior688, se no ~/.cache/melchior688
// Su Windows:
//   dati    %APPDATA%\melchior688 (o $XDG_DATA_HOME\melchior688, se c'e': le prove la usano per non toccare la casa)
//   config  %APPDATA%\melchior688, la stessa cartella dei dati (i nomi dei file non si sovrappongono)
//   cache   %LOCALAPPDATA%\melchior688 (o $XDG_CACHE_HOME\melchior688)
// I percorsi sono in UTF-8 anche su Windows: il manifesto dell'eseguibile (tools/windows/melchior688.manifest) mette
// la code page del processo a UTF-8, cosi' std::string, std::filesystem::path, fopen e argv parlano la stessa lingua.

#include <filesystem>
#include <string>
#include <vector>

namespace m688 {

#ifdef _WIN32
inline constexpr const char* ESTENSIONE_ESEGUIBILE = ".exe";
#else
inline constexpr const char* ESTENSIONE_ESEGUIBILE = "";
#endif

// Una variabile d'ambiente in UTF-8; vuota se manca o e' vuota
std::string variabile_ambiente(const char* nome);

// La casa dell'utente: $HOME (Linux), %USERPROFILE% (Windows); vuota se manca
std::filesystem::path cartella_casa();

// $XDG_DATA_HOME/melchior688 o ~/.local/share/melchior688 (Windows: %APPDATA%\melchior688). Senza casa: ./.local/share/melchior688
std::filesystem::path cartella_dati_utente();
// Come cartella_dati_utente, ma vuota senza casa (l'importatore ha un suo ripiego)
std::filesystem::path cartella_dati_utente_o_vuota();
// ~/.config/melchior688 (Windows: %APPDATA%\melchior688); vuota senza casa
std::filesystem::path cartella_config_utente();
// $XDG_CACHE_HOME/melchior688 o ~/.cache/melchior688 (Windows: %LOCALAPPDATA%\melchior688); vuota senza casa
std::filesystem::path cartella_cache_utente();

// L'eseguibile in corso (/proc/self/exe, GetModuleFileNameW); vuoto se non si legge
std::filesystem::path eseguibile_in_corso();

// Il numero del processo (getpid, GetCurrentProcessId)
unsigned long id_processo();

// Lancia un programma e ne aspetta la fine. argomenti[0] e' il programma (percorso completo), gli altri i suoi argomenti,
// passati cosi' come sono. Se `uscita` non e' vuoto, l'uscita e gli errori del programma vanno in quel file.
// Restituisce 0 se il programma e' finito bene. Su Linux e' std::system con gli argomenti fra apici (come prima); su
// Windows CreateProcessW senza finestra di console, con gli argomenti fra virgolette secondo le regole del CRT
int esegui(const std::vector<std::string>& argomenti, const std::filesystem::path& uscita = {});

#ifdef _WIN32
// Il tempo di CPU del filo in corso, in secondi (GetThreadTimes); su Linux il registro dei tempi usa clock_gettime
double tempo_cpu_filo_s();
#endif

// Su Windows: se il programma e' stato lanciato da una console senza uscita propria (sottosistema grafico), si aggancia
// a quella console; mette la console in UTF-8 e stdout e stderr in modo binario (a capo "\n" come su Linux). Su Linux
// non fa niente
void prepara_console();

}  // namespace m688
