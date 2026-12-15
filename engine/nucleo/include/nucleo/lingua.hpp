#pragma once
// La lingua del gioco (docs/31_traduzione_inglese.md, convenzioni in docs/traduzione_en/convenzioni.md).
//
// Una sola lingua per processo: italiano (predefinito) o inglese. L'italiano e' la lingua di riferimento: i testi
// stanno nel codice e nei dati in italiano, e `tr` li cerca nel catalogo inglese (data/motore/lingua/en/*.tsv, chiave
// = il testo italiano esatto) solo se la lingua e' l'inglese. In italiano `tr` restituisce il testo com'e', senza
// cercarlo: il gioco in italiano resta identico. Dove l'inglese manca resta l'italiano (ricaduta).
//
// Catalogo: una riga per testo, `italiano<TAB>inglese[<TAB>contesto]`; `\n`, `\t` e `\\` nelle due colonne; `#` commento.

#include <concepts>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace m688 {

enum class Lingua : std::uint8_t { it, en };

Lingua lingua();
void imposta_lingua(Lingua l);
inline bool inglese() { return lingua() == Lingua::en; }
bool lingua_da_nome(std::string_view nome, Lingua& out);   // "it" o "en" (anche "italiano", "english")
const char* nome_lingua(Lingua l);                         // "it" o "en"

// Il catalogo inglese. carica_catalogo legge tutti i .tsv di una cartella (in ordine di nome; si puo' chiamare piu'
// volte: le voci successive non sostituiscono quelle con l'inglese gia' scritto). Restituisce le voci lette.
std::size_t carica_catalogo(const std::filesystem::path& cartella);
std::size_t carica_catalogo_testo(std::string_view testo);   // lo stesso formato da una stringa (prove)
void svuota_catalogo();
std::size_t voci_catalogo();
// Il testo inglese di una chiave, o nullptr se non c'e' o e' vuoto (con il contesto: prima la voce del contesto,
// poi quella senza)
const std::string* cerca_inglese(std::string_view italiano, std::string_view contesto = {});

// Segna un letterale da tradurre senza tradurlo (tabelle di const char*, constexpr): la traduzione si fa dove si usa,
// con tr(). Il catalogo (tools/lingua/catalogo.py) raccoglie anche questi
constexpr const char* N_(const char* italiano) { return italiano; }

// Il testo nella lingua scelta
const char* tr(const char* italiano);
std::string tr(const std::string& italiano);
std::string tr(std::string_view italiano);
const char* trc(const char* contesto, const char* italiano);
std::string trc(const char* contesto, const std::string& italiano);

// Le chiavi cercate in inglese e non trovate (per la diagnosi: M688_LINGUA_MANCANTI=1 le stampa all'uscita)
std::vector<std::string> chiavi_mancanti();

// Coppia gia' bilingue nei dati: l'inglese se la lingua e' l'inglese e c'e', altrimenti l'italiano
std::string bil(const std::string& it, const std::string& en);

// Sostituisce i segnaposto `{}` (in ordine) e `{0}`..`{9}` con gli argomenti; gli altri `{...}` (per esempio
// {COMANDANTE}) restano come sono
std::string componi(std::string_view modello, const std::vector<std::string>& argomenti);

namespace dettaglio {
inline std::string a_testo(const std::string& s) { return s; }
inline std::string a_testo(std::string_view s) { return std::string(s); }
inline std::string a_testo(const char* s) { return s ? s : ""; }
inline std::string a_testo(char c) { return std::string(1, c); }
template <std::integral T>
    requires(!std::same_as<T, char> && !std::same_as<T, bool>)
std::string a_testo(T v) { return std::to_string(v); }
}  // namespace dettaglio

// Testo con segnaposto: il modello si traduce con `tr`, poi si compone. Argomenti: stringhe o interi (i numeri con
// decimali si formattano prima, con `num`, perche' l'italiano resti identico)
template <typename... A>
std::string trf(const char* modello, const A&... a) {
    return componi(tr(modello), {dettaglio::a_testo(a)...});
}
template <typename... A>
std::string trcf(const char* contesto, const char* modello, const A&... a) {
    return componi(trc(contesto, modello), {dettaglio::a_testo(a)...});
}

// Un id dei dati (bqq5_sfera, sovietico_2gen) mostrato in maiuscolo: in inglese ogni parola fra i trattini bassi passa
// per trc(contesto, parola). `spazi`: i trattini bassi diventano spazi (se no restano, come prima nell'italiano)
std::string id_mostrato(std::string_view id, const char* contesto, bool spazi = true);

// Numero con `cifre` decimali: virgola in italiano, punto in inglese
std::string num(double v, int cifre);
// Un numero gia' scritto all'italiana (virgola decimale) nella lingua scelta: in inglese la virgola fra due cifre
// diventa punto; in italiano resta com'e'
std::string decimali(std::string s);

}  // namespace m688
