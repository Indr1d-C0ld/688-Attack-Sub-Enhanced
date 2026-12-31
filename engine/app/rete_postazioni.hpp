#pragma once
// Le postazioni in rete (docs/33): un tablet mostra una stazione del 688 e ci si lavora col dito. Il gioco disegna, qui si
// manda l'immagine e si ricevono i tocchi, su un filo a parte: il gioco non aspetta mai la rete.
//
// Protocollo 1, TCP, numeri col byte alto davanti. Ogni messaggio: lunghezza u32 (tipo compreso), tipo u8, contenuto.
//   dal dispositivo  'H' "M688" versione u8, codice u32, nome (ASCII, fino a 32)      il primo, una volta sola
//                    'T' fase u8 (0 giu', 1 si muove, 2 su), x u16, y u16, numero u32
//                    'S' stazione u8
//                    'A' numero u32                                                   l'immagine e' stata mostrata
//                    'V'                                                              ci sono ancora
//   dal gioco        'B' versione u8, larghezza u16, altezza u16                      benvenuto
//                    'N' motivo u8 (1 codice sbagliato, 2 troppi tentativi, 3 versione)   e chiude
//                    'F' numero u32, ultimo tocco servito u32, stazione u8, segni u8, [768 byte di palette], blocco LZ4
//                        segni: 1 immagine intera (se no la differenza, XOR con la precedente), 2 c'e' la palette
//                    'Z' motivo u8 (1 nessuna missione, 2 stazione che non si puo' mostrare)
//                    'V'                                                              ci sono ancora
//
// Si accettano solo indirizzi privati. Il codice di sei cifre cambia a ogni partenza e dopo cinque sbagli; dopo gli sbagli
// si aspetta. Un dispositivo che entra prende il posto di quello di prima.
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace m688 {

class Palette;
class Tela;

struct Tocco {
    enum class Fase : std::uint8_t { giu, muove, su };
    Fase fase = Fase::giu;
    int x = 0, y = 0;
    std::uint32_t numero = 0;
};

class RetePostazioni {
public:
    static constexpr int PORTA = 6880, LARGO = 960, ALTO = 540, VERSIONE = 1, TENTATIVI = 5;
    enum class Vuoto : std::uint8_t { nessuna_missione = 1, stazione_assente = 2 };

    // Apre la porta (0: una libera, per le prove) e il filo. Lancia std::runtime_error se non si puo'
    explicit RetePostazioni(int porta = PORTA, double attesa_sbagli_s = 30.0);
    ~RetePostazioni();
    RetePostazioni(const RetePostazioni&) = delete;
    RetePostazioni& operator=(const RetePostazioni&) = delete;

    int porta() const;
    std::string codice() const;       // sei cifre
    std::string dispositivo() const;  // il nome di chi e' collegato; vuoto: nessuno
    static std::string indirizzo();   // quello del PC nella rete di casa; vuoto se non c'e'
    static bool privato(std::uint32_t ipv4);

    // Dal giro del gioco
    int stazione() const;                       // quella chiesta dal dispositivo
    std::vector<Tocco> tocchi();                // quelli arrivati, una volta; i vecchi di oltre un secondo si buttano
    bool vuole_immagine() const;                // c'e' qualcuno, e la precedente e' partita (al piu' 30 al secondo, ma a un tocco si risponde subito)
    void immagine(const Tela& t, const Palette& p, int stazione);
    void niente(Vuoto perche);                  // al posto dell'immagine

private:
    struct Dentro;
    std::unique_ptr<Dentro> d_;
};

}  // namespace m688
