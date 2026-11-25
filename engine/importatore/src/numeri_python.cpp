#include "numeri_python.hpp"

#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <system_error>

namespace m688::importatore::py {

std::string repr(double v) {
    if (std::isnan(v)) return "nan";
    if (std::isinf(v)) return v > 0 ? "inf" : "-inf";
    if (v == 0) return std::signbit(v) ? "-0.0" : "0.0";
    // le cifre piu' corte che tornano indietro, in notazione scientifica: d.ddddde[+-]x
    char b[64];
    const auto r = std::to_chars(b, b + sizeof b, v, std::chars_format::scientific);
    if (r.ec != std::errc{}) throw std::runtime_error("repr: to_chars");
    const std::string s(b, r.ptr);
    const auto e = s.find('e');
    std::string mant = s.substr(0, e);
    const int esp = std::atoi(s.c_str() + e + 1);
    const bool neg = mant[0] == '-';
    if (neg) mant.erase(0, 1);
    std::string cifre;
    for (char c : mant)
        if (c != '.') cifre += c;
    const int decpt = esp + 1;   // posizione del punto decimale rispetto alle cifre
    std::string o = neg ? "-" : "";
    if (decpt > -4 && decpt <= 16) {   // come float_repr_style 'short' di CPython (formato 'r')
        if (decpt <= 0) {
            o += "0." + std::string(static_cast<std::size_t>(-decpt), '0') + cifre;
        } else if (static_cast<std::size_t>(decpt) >= cifre.size()) {
            o += cifre + std::string(static_cast<std::size_t>(decpt) - cifre.size(), '0') + ".0";
        } else {
            o += cifre.substr(0, static_cast<std::size_t>(decpt)) + "." + cifre.substr(static_cast<std::size_t>(decpt));
        }
        return o;
    }
    o += cifre.substr(0, 1);
    if (cifre.size() > 1) o += "." + cifre.substr(1);
    char ex[16];
    std::snprintf(ex, sizeof ex, "e%c%02d", esp < 0 ? '-' : '+', std::abs(esp));
    return o + ex;
}

double round(double v, int cifre) {
    if (!std::isfinite(v)) return v;
    // printf di glibc arrotonda il valore binario esatto al pari sulle meta', come _Py_dg_dtoa (modo 3) in round()
    char b[512];
    std::snprintf(b, sizeof b, "%.*f", cifre, v);
    const double r = std::strtod(b, nullptr);
    return r == 0 ? std::copysign(0.0, v) : r;
}

long long round_intero(double v) {
    const double r = std::nearbyint(v);   // modo predefinito: al pari sulle meta', come round() di Python 3
    return static_cast<long long>(r);
}

double floordiv(double vx, double wx) {
    // float_floor_div di CPython (Objects/floatobject.c)
    double mod = std::fmod(vx, wx);
    double div = (vx - mod) / wx;
    if (mod != 0) {
        if ((wx < 0) != (mod < 0)) { mod += wx; div -= 1.0; }
    }
    double floordiv;
    if (div != 0) {
        floordiv = std::floor(div);
        if (div - floordiv > 0.5) floordiv += 1.0;
    } else {
        floordiv = std::copysign(0.0, vx / wx);
    }
    return floordiv;
}

std::string fmt(const char* formato, double v) {
    char b[128];
    std::snprintf(b, sizeof b, formato, v);
    return b;
}

}  // namespace m688::importatore::py
