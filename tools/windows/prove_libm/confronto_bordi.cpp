// Funzioni matematiche ai bordi: argomenti enormi, minuscoli, subnormali, infiniti, NaN; Linux contro Windows
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <vector>
static std::uint64_t s = 1234567;
static double caso(double a, double b) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return a + (b - a) * (double)(s >> 11) * 0x1.0p-53; }
static std::uint64_t bit(double x) { std::uint64_t u; std::memcpy(&u, &x, 8); if (x != x) u = 0x7ff8000000000000ull; return u; }
int main() {
    std::vector<double> v = {0.0, -0.0, 1e-310, -1e-310, 1e-300, 1e-20, 1e-8, 0.5, 0.75, 1.0, -1.0, 2.0, 1e8, 1e15, 1e22, 1e300,
                             std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity(), std::nan("")};
    for (int i = 0; i < 4000; ++i) { const double m = caso(-1, 1); const int e = (int)caso(-1060, 1020); v.push_back(std::ldexp(m, e)); }
    { std::uint64_t h = 1469598103934665603ull; for (double x : v) { h ^= bit(x); h *= 1099511628211ull; } std::printf("entrate %016llx\n", (unsigned long long)h); }
    double (*f[])(double) = {[](double x) { return std::sin(x); }, [](double x) { return std::cos(x); }, [](double x) { return std::tan(x); },
                             [](double x) { return std::atan(x); }, [](double x) { return std::asin(x); }, [](double x) { return std::acos(x); },
                             [](double x) { return std::atanh(x); }, [](double x) { return std::log1p(x); }, [](double x) { return std::erf(x); },
                             [](double x) { return std::erfc(x); }, [](double x) { return std::exp(x); }, [](double x) { return std::expm1(x); },
                             [](double x) { return std::log(x); }, [](double x) { return std::log10(x); }, [](double x) { return std::log2(x); },
                             [](double x) { return std::exp2(x); }, [](double x) { return std::cbrt(x); }, [](double x) { return std::tanh(x); }};
    const char* n[] = {"sin", "cos", "tan", "atan", "asin", "acos", "atanh", "log1p", "erf", "erfc", "exp", "expm1", "log", "log10", "log2", "exp2", "cbrt", "tanh"};
    for (int k = 0; k < 18; ++k) {
        std::uint64_t h = 1469598103934665603ull;
        for (double x : v) { h ^= bit(f[k](x)); h *= 1099511628211ull; }
        std::printf("%s %016llx\n", n[k], (unsigned long long)h);
    }
    std::uint64_t h1 = 1469598103934665603ull, h2 = h1, h3 = h1;
    for (double x : v) for (int j = 0; j < 40; ++j) { const std::size_t iy = (std::size_t)caso(0, (double)v.size() - 1); double y = v[iy];
        h1 ^= bit(std::atan2(x, y)); h1 *= 1099511628211ull; h2 ^= bit(std::pow(std::fabs(x), y)); h2 *= 1099511628211ull; h3 ^= bit(std::hypot(x, y)); h3 *= 1099511628211ull; }
    std::printf("atan2 %016llx\npow %016llx\nhypot %016llx\n", (unsigned long long)h1, (unsigned long long)h2, (unsigned long long)h3);
}
