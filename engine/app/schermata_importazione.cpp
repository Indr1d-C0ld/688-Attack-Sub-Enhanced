#include "schermata_importazione.hpp"

#include <SDL3/SDL_dialog.h>

#include <cstdlib>

#include "grafica/lamiera.hpp"
#include "importatore/vista.hpp"
#include "grafica/tema_stazioni.hpp"
#include "nucleo/lingua.hpp"
#include "nucleo/sistema.hpp"

namespace m688 {

namespace fs = std::filesystem;
namespace imp = importatore;

namespace {

constexpr int PIEDE_Y = 392;
constexpr Rettangolo PANNELLO{16, 62, 608, 318};

std::string maiuscolo(std::string s) {
    for (char& c : s)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return s;
}

// il percorso accorciato da sinistra per stare in w pixel
std::string accorcia(const Font& f, std::string s, int w) {
    if (f.larghezza(s, 1) <= w) return s;
    while (s.size() > 4 && f.larghezza("..." + s, 1) > w) s.erase(0, 1);
    return "..." + s;
}

}  // namespace

SchermataImportazione::SchermataImportazione(fs::path ricette, fs::path destinazione, bool primo_avvio)
    : ricette_(std::move(ricette)), destinazione_(std::move(destinazione)), primo_avvio_(primo_avvio) {}

SchermataImportazione::~SchermataImportazione() {
    if (filo_.joinable()) filo_.join();
}

Palette SchermataImportazione::palette() {
    static constexpr std::uint8_t EGA[16][3] = {{0, 0, 0},       {0, 0, 170},    {0, 170, 0},    {0, 170, 170},
                                                {170, 0, 0},     {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                                {85, 85, 85},    {85, 85, 255},  {85, 255, 85},  {85, 255, 255},
                                                {255, 85, 85},   {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    Palette p;
    for (int i = 0; i < 16; ++i) p.imposta(i, EGA[i][0], EGA[i][1], EGA[i][2]);
    p.imposta(255, 255, 255, 255);
    applica_tema(p, TemaStazione{});
    return p;
}

void SchermataImportazione::cerca() {
    if (cercate_) return;
    copie_ = imp::cerca_copie(imp::radici_di_ricerca());
    cercate_ = true;
}

namespace {
struct Richiesta { std::shared_ptr<void> custode; std::mutex* m; std::optional<std::string>* uscita; std::atomic<bool>* aperta; };
void SDLCALL risposta_cartella(void* dati, const char* const* elenco, int) {
    std::unique_ptr<Richiesta> r(static_cast<Richiesta*>(dati));
    std::lock_guard<std::mutex> l(*r->m);
    if (elenco && elenco[0]) *r->uscita = std::string(elenco[0]);
    else if (!elenco) *r->uscita = std::string();   // finestra non disponibile: si passa al percorso scritto
    r->aperta->store(false);
}
}  // namespace

void SchermataImportazione::scegli_cartella() {
    if (lavoro_->finestra_aperta.exchange(true)) return;
    auto* r = new Richiesta{lavoro_, &lavoro_->m, &lavoro_->dalla_finestra, &lavoro_->finestra_aperta};
    const std::string casa = cartella_casa().string();   // nucleo/sistema.hpp
    SDL_ShowOpenFolderDialog(risposta_cartella, r, nullptr, casa.empty() ? nullptr : casa.c_str(), false);
}

void SchermataImportazione::importa_da(const fs::path& origine) {
    if (filo_.joinable()) filo_.join();
    lavoro_ = std::make_shared<Lavoro>();
    stato_ = Stato::in_corso;
    auto l = lavoro_;
    const fs::path ricette = ricette_, dest = destinazione_;
    filo_ = std::thread([l, origine, ricette, dest] {
        try {
            const auto copia = imp::apri_copia(origine);
            if (!copia) throw std::runtime_error(std::string(tr("NESSUNA COPIA DI 688 ATTACK SUB (GAME.EXE) IN ")) + origine.string());
            const auto r = imp::carica_ricette(ricette);
            auto rap = imp::importa(*copia, r, dest, [l](int k, int n, const std::string& passo) {
                std::lock_guard<std::mutex> g(l->m);
                l->fatti = k; l->totale = n > 0 ? n : 1; l->passo = passo;
            });
            std::lock_guard<std::mutex> g(l->m);
            l->rapporto = std::move(rap);
        } catch (const std::exception& e) {
            std::lock_guard<std::mutex> g(l->m);
            l->errore = e.what();
        }
        l->finito = true;
    });
}

void SchermataImportazione::attendi() {
    if (filo_.joinable()) filo_.join();
    std::lock_guard<std::mutex> g(lavoro_->m);
    if (lavoro_->rapporto) stato_ = Stato::fatto;
    else if (!lavoro_->errore.empty()) { errore_ = lavoro_->errore; stato_ = Stato::errore; }
}

SchermataImportazione::Fine SchermataImportazione::comandi(const Comandi& c) {
    cerca();
    if (c.esci) return Fine::esci;
    {   // la risposta della finestra di sistema
        std::lock_guard<std::mutex> g(lavoro_->m);
        if (lavoro_->dalla_finestra) {
            const std::string p = *lavoro_->dalla_finestra;
            lavoro_->dalla_finestra.reset();
            if (p.empty()) stato_ = Stato::percorso;   // senza finestra di sistema: il percorso a mano
            else percorso_ = p;                        // si importa qui sotto, fuori dal lucchetto
        }
    }
    if (stato_ == Stato::scelta && !percorso_.empty()) {
        const std::string p = percorso_;
        percorso_.clear();
        importa_da(p);
        return Fine::nessuna;
    }
    switch (stato_) {
        case Stato::scelta: {
            if (c.esc) return Fine::esci;
            const int n = static_cast<int>(copie_.size());
            if (const int d = passi_freccia(c.su_giu, c.passi_su_giu, prec_su_giu_); d && n) scelta_ = (scelta_ - d + n) % n;
            for (const int k : c.cifre)
                if (k >= 1 && k <= n) { scelta_ = k - 1; importa_da(copie_[static_cast<std::size_t>(scelta_)]); return Fine::nessuna; }
            for (const char l : c.lettere) {
                if (l == 'C') scegli_cartella();
                if (l == 'P') {   // si parte dalla casa
                    stato_ = Stato::percorso;
                    const std::string h = cartella_casa().string();
                    percorso_ = h.empty() ? std::string() : h + static_cast<char>(std::filesystem::path::preferred_separator);
                }
                if (l == 'R') { cercate_ = false; cerca(); scelta_ = 0; }
            }
            if (c.invio && n) importa_da(copie_[static_cast<std::size_t>(scelta_)]);
            break;
        }
        case Stato::percorso:
            percorso_ += c.testo;
            if (c.cancella && !percorso_.empty()) percorso_.pop_back();
            if (c.esc) { stato_ = Stato::scelta; percorso_.clear(); }
            else if (c.invio && !percorso_.empty()) {
                std::string p = percorso_;
                percorso_.clear();
                if (p[0] == '~')
                    if (const std::string h = cartella_casa().string(); !h.empty()) p = h + p.substr(1);
                importa_da(p);
            }
            break;
        case Stato::in_corso:
            if (lavoro_->finito) attendi();
            break;
        case Stato::fatto: {
            const bool giocabile = imp::stato_originale(ricette_.parent_path().parent_path(), destinazione_).giocabile();
            if (c.invio && giocabile) return Fine::importato;
            if (c.esc) stato_ = Stato::scelta;
            break;
        }
        case Stato::errore:
            if (c.esc || c.invio) stato_ = Stato::scelta;
            break;
    }
    return Fine::nessuna;
}

void SchermataImportazione::disegna(Tela& t, const Font& f) const {
    namespace la = lamiera;
    la::lamiera(t, {0, 0, LARGHEZZA_TELA, ALTEZZA_TELA}, 7);
    la::targa(t, f, LARGHEZZA_TELA / 2, 6, "688 ATTACK SUB");
    const std::string titolo = tr("FILE DEL GIOCO ORIGINALE");
    la::principale(t, f, LARGHEZZA_TELA / 2 - f.larghezza(titolo, 1) / 2, 38, titolo);
    la::pannello(t, PANNELLO, 8);
    const Rettangolo v{PANNELLO.x + 6, PANNELLO.y + 6, PANNELLO.w - 12, PANNELLO.h - 12};
    la::vetro(t, v);
    int y = v.y + 10;
    const int x = v.x + 12, w = v.w - 24;
    auto paragrafo = [&](const std::string& s, std::uint8_t col) {
        for (const auto& r : la::a_capo(f, s, w)) { f.scrivi(t, x, y, r, col, 1); y += f.righe() + 3; }
        y += 6;
    };
    std::vector<la::Tasto> tasti;
    std::string aiuto;
    switch (stato_) {
        case Stato::scelta: {
            if (primo_avvio_)
                paragrafo(tr("PER GIOCARE SERVONO ALCUNI FILE DEL 688 ATTACK SUB ORIGINALE (ELECTRONIC ARTS, 1989): FONT, COLORI, "
                             "SCHERMATE, MISSIONI, MUSICA. IL GIOCO LI RICAVA DALLA TUA COPIA, UNA VOLTA SOLA, E LI TIENE NELLA TUA CASA."),
                          colori::BIANCO);
            else
                paragrafo(tr("SI RIFANNO DALLA TUA COPIA DEL 1989 I FILE DELL'ORIGINALE. QUELLI GIA' IMPORTATI E UGUALI RESTANO COME SONO."),
                          colori::BIANCO);
            paragrafo(tr("SERVONO GAME.EXE, CALLS.EXE, TITLE.PAK, TITLE.PAL, DISK1.MLB E DISK2.MLB: LA CARTELLA DEL GIOCO, "
                         "ANCHE DENTRO UN'ALTRA, O LO ZIP."), colori::GRIGIO);
            if (copie_.empty()) {
                paragrafo(tr("NESSUNA COPIA TROVATA NELLA TUA CASA (ANCHE IN GAMES, DOSBOX E NEI DOWNLOAD) NE' NEI DISCHI COLLEGATI."), colori::GIALLO);
            } else {
                f.scrivi(t, x, y, tr("COPIE TROVATE:"), colori::GIALLO, 1);
                y += f.righe() + 6;
                for (std::size_t i = 0; i < copie_.size() && i < 9; ++i) {
                    const bool s = static_cast<int>(i) == scelta_;
                    la::spia_voce(t, {x, y, 8, 8}, ColoreLampada::ambra, s);
                    f.scrivi(t, x + 14, y, std::to_string(i + 1) + "  " + accorcia(f, copie_[i].string(), w - 40), s ? colori::GIALLO : colori::BIANCO, 1);
                    y += f.righe() + 5;
                }
            }
            aiuto = tr("C SCEGLI LA CARTELLA, P SCRIVI IL PERCORSO, R CERCA DI NUOVO.");
            tasti = {{tr("ESC  ESCI"), ColoreLampada::rossa}};
            if (!copie_.empty()) tasti.push_back({tr("INVIO  IMPORTA"), ColoreLampada::verde});
            break;
        }
        case Stato::percorso:
            paragrafo(tr("SCRIVI IL PERCORSO DELLA CARTELLA DEL GIOCO O DELLO ZIP:"), colori::BIANCO);
            f.scrivi(t, x, y, accorcia(f, percorso_ + "_", w), colori::GIALLO, 1);
            aiuto = tr("INVIO IMPORTA DA QUESTO PERCORSO.");
            tasti = {{tr("ESC  INDIETRO"), ColoreLampada::rossa}, {tr("INVIO  IMPORTA"), ColoreLampada::verde}};
            break;
        case Stato::in_corso: {
            int fatti, totale;
            std::string passo;
            {
                std::lock_guard<std::mutex> g(lavoro_->m);
                fatti = lavoro_->fatti; totale = lavoro_->totale; passo = lavoro_->passo;
            }
            paragrafo(tr("IMPORTAZIONE IN CORSO..."), colori::BIANCO);
            paragrafo(maiuscolo(passo), colori::GIALLO);
            t.rettangolo_pieno(x, y, w, 10, colori::GRIGIO_SCURO);
            t.rettangolo_pieno(x, y, w * fatti / totale, 10, colori::VERDE_CHIARO);
            aiuto = tr("QUALCHE SECONDO: LA MUSICA E' LA PARTE PIU' LUNGA.");
            break;
        }
        case Stato::fatto: {
            std::lock_guard<std::mutex> g(lavoro_->m);
            const auto& r = *lavoro_->rapporto;
            const int ok = r.quanti(imp::Esito::installato) + r.quanti(imp::Esito::gia_presente);
            paragrafo(r.completo() ? tr("IMPORTAZIONE COMPLETA.") : tr("IMPORTAZIONE PARZIALE."), r.completo() ? colori::VERDE_CHIARO : colori::GIALLO);
            paragrafo(trf("FILE PRONTI: {} SU {}.  VERSIONE: {}.", ok, r.voci.size(),
                          r.versione.empty() ? std::string(tr("NON RICONOSCIUTA")) : maiuscolo(r.versione)),
                      colori::BIANCO);
            int righe = 0;
            for (const auto& vv : r.voci) {
                if (vv.esito == imp::Esito::installato || vv.esito == imp::Esito::gia_presente) continue;
                if (++righe > 8) { paragrafo("...", colori::GRIGIO); break; }
                f.scrivi(t, x, y, accorcia(f, maiuscolo(vv.percorso + ": " + vv.nota), w), colori::ROSSO, 1);
                y += f.righe() + 3;
            }
            paragrafo(trf("I FILE STANNO IN {}. SONO SOLO PER TE: NON DISTRIBUIRLI.", maiuscolo(r.destinazione.string())), colori::GRIGIO);
            aiuto = r.completo() ? "" : tr("LE PARTI MANCANTI SI SALTANO: IL RESTO DEL GIOCO FUNZIONA.");
            tasti = {{tr("ESC  RIPROVA"), ColoreLampada::ambra}};
            if (imp::stato_originale(ricette_.parent_path().parent_path(), destinazione_).giocabile())
                tasti.push_back({tr("INVIO  GIOCA"), ColoreLampada::verde});
            else
                aiuto = tr("MANCANO FILE INDISPENSABILI: PROVA CON UN'ALTRA COPIA DEL GIOCO.");
            break;
        }
        case Stato::errore:
            paragrafo(tr("IMPORTAZIONE NON RIUSCITA:"), colori::GIALLO);
            paragrafo(maiuscolo(errore_), colori::ROSSO);
            tasti = {{tr("INVIO  INDIETRO"), ColoreLampada::ambra}};
            break;
    }
    la::piede(t, f, PIEDE_Y, aiuto, tasti, static_cast<int>(tasti.size()) - 1);
}

}  // namespace m688
