#pragma once
// Razionali esatti per le probabilita' delle varianti degli scenari (fractions.Fraction in tools/re/tok_schede.py). Le
// probabilita' delle 22 scene hanno denominatori fino a 2^40: bastano interi a 128 bit, con il controllo dei traboccamenti
// (std::overflow_error: la scena si scarta, il Classico non cambia in silenzio).

#include <cstdint>
#include <stdexcept>
#include <string>

namespace m688::importatore {

class Razionale {
public:
    __extension__ typedef __int128 I;
    Razionale(long long n = 0, long long d = 1) : n_(n), d_(d) { normalizza(); }

    Razionale operator*(const Razionale& o) const { return Razionale(mul(n_, o.n_), mul(d_, o.d_), true); }
    Razionale operator+(const Razionale& o) const { return Razionale(add(mul(n_, o.d_), mul(o.n_, d_)), mul(d_, o.d_), true); }
    Razionale operator-(const Razionale& o) const { return Razionale(add(mul(n_, o.d_), -mul(o.n_, d_)), mul(d_, o.d_), true); }
    Razionale operator/(const Razionale& o) const {
        if (o.n_ == 0) throw std::domain_error("razionale: divisione per zero");
        return Razionale(mul(n_, o.d_), mul(d_, o.n_), true);
    }
    bool operator<(const Razionale& o) const { return mul(n_, o.d_) < mul(o.n_, d_); }
    bool operator>(const Razionale& o) const { return o < *this; }
    bool operator==(const Razionale& o) const { return n_ == o.n_ && d_ == o.d_; }
    bool positivo() const { return n_ > 0; }
    bool zero() const { return n_ == 0; }

    // float(Fraction): correttamente arrotondato quando numeratore e denominatore stanno in 53 bit (sempre, nelle 22 scene)
    double in_double() const {
        constexpr I lim = I{1} << 53;
        if (n_ >= lim || n_ <= -lim || d_ >= lim) throw std::overflow_error("razionale: troppo grande per la conversione esatta");
        return static_cast<double>(static_cast<long long>(n_)) / static_cast<double>(static_cast<long long>(d_));
    }
    // str(Fraction): "n/d", o "n" se il denominatore e' 1
    std::string str() const { return d_ == 1 ? scrivi(n_) : scrivi(n_) + "/" + scrivi(d_); }

private:
    Razionale(I n, I d, bool) : n_(n), d_(d) { normalizza(); }
    static I mul(I a, I b) {
        I r;
        if (__builtin_mul_overflow(a, b, &r)) throw std::overflow_error("razionale: traboccamento");
        return r;
    }
    static I add(I a, I b) {
        I r;
        if (__builtin_add_overflow(a, b, &r)) throw std::overflow_error("razionale: traboccamento");
        return r;
    }
    static I mcd(I a, I b) {
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while (b) { const I t = a % b; a = b; b = t; }
        return a;
    }
    void normalizza() {
        if (d_ == 0) throw std::domain_error("razionale: denominatore zero");
        if (d_ < 0) n_ = -n_, d_ = -d_;
        const I g = mcd(n_, d_);
        if (g > 1) n_ /= g, d_ /= g;
        if (n_ == 0) d_ = 1;
    }
    static std::string scrivi(I v) {
        if (v == 0) return "0";
        const bool neg = v < 0;
        std::string s;
        while (v) { const int c = static_cast<int>(v % 10); s.insert(s.begin(), static_cast<char>('0' + (c < 0 ? -c : c))); v /= 10; }
        return neg ? "-" + s : s;
    }
    I n_, d_;
};

}  // namespace m688::importatore
