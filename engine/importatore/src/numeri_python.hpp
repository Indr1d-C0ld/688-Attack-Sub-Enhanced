#pragma once
// Numeri scritti come li scrive Python: il convertitore degli scenari (tools/re/missioni_lua.py) e' in Python e i file
// rifatti devono uscire identici byte per byte. repr dei float (cifre piu' corte che tornano indietro), round con le
// cifre decimali (arrotondamento esatto, pari sulle meta'), divisione intera dei float, formati printf.

#include <cmath>
#include <cstdint>
#include <string>

namespace m688::importatore::py {

std::string repr(double v);                       // repr(float): '0.25', '37.0', '1e-05', '-0.0'
double round(double v, int cifre);                // round(v, cifre)
long long round_intero(double v);                 // round(v) -> int (pari sulle meta')
double floordiv(double a, double b);              // a // b fra float
std::string fmt(const char* formato, double v);   // f'{v:.4f}' e simili, con la sintassi di printf ("%.4f", "%.12g")

// str(int)
inline std::string str(long long v) { return std::to_string(v); }

// numero() di missioni_lua.py: arrotondato a 4 cifre, intero se lo e'
inline std::string numero(double v) {
    v = round(v, 4);
    if (v == std::trunc(v) && std::fabs(v) < 9e15) return str(static_cast<long long>(v));
    return repr(v);
}

}  // namespace m688::importatore::py
