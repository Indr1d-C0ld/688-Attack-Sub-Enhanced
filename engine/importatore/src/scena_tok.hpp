#pragma once
// Il bytecode degli scenari SCENE*.TOK: tabella degli opcode (nomi e argomenti di tools/re/tok_ops.py) e decodifica di
// un'istruzione (decode di tools/re/tok_disasm.py). Le descrizioni stanno in tok_ops.py e in data/missioni/API.md.

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace m688::importatore::scena {

struct Argomento {
    char tipo;   // b byte, w parola con segno, u parola, L etichetta, T tempo, H gestore, V variabile
    int valore;
};
struct Istruzione {
    int op = 0;
    const char* nome = "";
    std::vector<Argomento> arg;
    int prossima = 0;   // offset dell'istruzione dopo
    // i valori, nell'ordine (la `a` degli strumenti Python)
    std::vector<int> valori() const {
        std::vector<int> v;
        for (const auto& x : arg) v.push_back(x.valore);
        return v;
    }
};

struct Opcode { const char* nome; const char* spec; };
const Opcode* opcode(int op);   // nullptr se non c'e'

// L'istruzione all'offset `pos`; vuota se l'opcode non c'e' o gli argomenti escono dal file
std::optional<Istruzione> decodifica(const std::vector<std::uint8_t>& d, int pos);

inline bool termina(int op) { return op == 0x00 || op == 0x43; }   // TERMINA: END, GOTO

}  // namespace m688::importatore::scena
