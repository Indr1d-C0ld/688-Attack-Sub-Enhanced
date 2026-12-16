// Confronto delle funzioni matematiche fra glibc e la UCRT (Wine o Windows): stesse entrate, stampa le uscite in esadecimale
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
static std::uint64_t s = 88172645463325252ull;
static double caso(double a, double b) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return a + (b - a) * (double)(s >> 11) * 0x1.0p-53; }
static std::uint64_t bit(double x) { std::uint64_t u; std::memcpy(&u, &x, 8); return u; }
int main() {
    const int N = 20000;
    struct F { const char* n; double (*f)(double); double a, b; } f1[] = {
        {"sin", [](double x) { return std::sin(x); }, -10, 10}, {"cos", [](double x) { return std::cos(x); }, -10, 10},
        {"tan", [](double x) { return std::tan(x); }, -1.5, 1.5}, {"atan", [](double x) { return std::atan(x); }, -10, 10},
        {"asin", [](double x) { return std::asin(x); }, -1, 1}, {"acos", [](double x) { return std::acos(x); }, -1, 1},
        {"exp", [](double x) { return std::exp(x); }, -20, 20}, {"log", [](double x) { return std::log(x); }, 1e-3, 1e4},
        {"log10", [](double x) { return std::log10(x); }, 1e-3, 1e6}, {"log2", [](double x) { return std::log2(x); }, 1e-3, 1e4},
        {"exp2", [](double x) { return std::exp2(x); }, -20, 20}, {"expm1", [](double x) { return std::expm1(x); }, -2, 2},
        {"cbrt", [](double x) { return std::cbrt(x); }, -1e3, 1e3}, {"tanh", [](double x) { return std::tanh(x); }, -5, 5},
        {"erfc", [](double x) { return std::erfc(x); }, -3, 6}, {"sqrt", [](double x) { return std::sqrt(x); }, 0, 1e6}};
    for (auto& f : f1) {
        std::uint64_t h = 1469598103934665603ull;
        for (int i = 0; i < N; ++i) { h ^= bit(f.f(caso(f.a, f.b))); h *= 1099511628211ull; }
        std::printf("%-6s %016llx\n", f.n, (unsigned long long)h);
    }
    struct G { const char* n; double (*f)(double, double); } f2[] = {
        {"atan2", [](double x, double y) { return std::atan2(x, y); }}, {"pow", [](double x, double y) { return std::pow(std::fabs(x), y); }},
        {"hypot", [](double x, double y) { return std::hypot(x, y); }}, {"fmod", [](double x, double y) { return std::fmod(x, y); }}};
    for (auto& f : f2) {
        std::uint64_t h = 1469598103934665603ull;
        for (int i = 0; i < N; ++i) { double x = caso(-100, 100), y = caso(-5, 5); h ^= bit(f.f(x, y)); h *= 1099511628211ull; }
        std::printf("%-6s %016llx\n", f.n, (unsigned long long)h);
    }
}
