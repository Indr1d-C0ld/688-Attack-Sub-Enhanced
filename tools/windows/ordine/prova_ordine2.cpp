#include <cstdio>
#include <string>
static std::string traccia;
struct V { double x, y; };
static V va() { traccia += 'a'; return {1, 1}; }
static V vb() { traccia += 'b'; return {2, 2}; }
static double a() { traccia += 'a'; return 1.0; }
static double b() { traccia += 'b'; return 2.0; }
V operator+(V p, V q) { return {p.x + q.x, p.y + q.y}; }
V operator*(V p, double k) { return {p.x * k, p.y * k}; }
V operator*(double k, V p) { return {p.x * k, p.y * k}; }
struct M { double s = 0; M& add(double x, double y) { s += x + y; return *this; } };
int main() {
    volatile double r;
    traccia.clear(); { V v = va() + vb(); r = v.x; } std::printf("V+V: %s\n", traccia.c_str());
    traccia.clear(); { V v = V{0, 0} * a() + V{1, 1} * b(); r = v.x; } std::printf("V*a+V*b: %s\n", traccia.c_str());
    traccia.clear(); { V v = a() * V{0, 0} + b() * V{1, 1}; r = v.x; } std::printf("a*V+b*V: %s\n", traccia.c_str());
    traccia.clear(); { M m; m.add(a(), b()); r = m.s; } std::printf("m.add(a,b): %s\n", traccia.c_str());
    traccia.clear(); { std::string s = std::to_string(a()) + std::to_string(b()); r = s.size(); } std::printf("str+str: %s\n", traccia.c_str());
    (void)r;
}
