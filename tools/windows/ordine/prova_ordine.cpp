// L'ordine di valutazione di GCC e clang nei casi che compaiono nel motore (docs/32_windows.md §5b)
#include <cmath>
#include <cstdio>
#include <string>
static std::string traccia;
static double a() { traccia += 'a'; return 1.0; }
static double b() { traccia += 'b'; return 2.0; }
struct V { double x, y; V(double x_, double y_) : x(x_), y(y_) {} };
struct W { double x, y; };
static double f2(double x, double y) { return x + y; }
static V piu(V p, V q) { return V(p.x + q.x, p.y + q.y); }
static V per(V p, double k) { return V(p.x * k, p.y * k); }
int main() {
    volatile double r;
    traccia.clear(); r = f2(a(), b()); std::printf("f(a,b): %s\n", traccia.c_str());
    traccia.clear(); r = a() * b(); std::printf("a*b: %s\n", traccia.c_str());
    traccia.clear(); r = a() * (b() < 0.5 ? -1.0 : 1.0); std::printf("a*(b<..?): %s\n", traccia.c_str());
    traccia.clear(); r = a() + b(); std::printf("a+b: %s\n", traccia.c_str());
    traccia.clear(); r = a() < b(); std::printf("a<b: %s\n", traccia.c_str());
    traccia.clear(); r = std::sqrt(-2.0 * std::log(1.0 - a())) * std::cos(2.0 * b()); std::printf("sqrt(a)*cos(b): %s\n", traccia.c_str());
    traccia.clear(); { V v(a(), b()); r = v.x; } std::printf("V(a,b): %s\n", traccia.c_str());
    traccia.clear(); { V v{a(), b()}; r = v.x; } std::printf("V{a,b}: %s\n", traccia.c_str());
    traccia.clear(); { W w{a(), b()}; r = w.x; } std::printf("W{a,b}: %s\n", traccia.c_str());
    traccia.clear(); { V v = piu(per(V(0, 0), a()), per(V(0, 0), b())); r = v.x; } std::printf("piu(per(a),per(b)): %s\n", traccia.c_str());
    traccia.clear(); r = a() * 2.0 + b() * 3.0; std::printf("a*2+b*3: %s\n", traccia.c_str());
    traccia.clear(); r = 3.0 + 5.0 * a() + b(); std::printf("3+5a+b: %s\n", traccia.c_str());
    (void)r;
}
