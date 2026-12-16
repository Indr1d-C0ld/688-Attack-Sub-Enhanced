#include <cmath>
#include <cstdio>
#include <limits>
int main() {
    const double v[] = {0.0, -0.0, 1e-310, 1e-300, 1e-20, 0.5, 1.0, 2.0, 1e8, 1e15, 1e22, 1e300, std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity()};
    for (double x : v) std::printf("%a sin=%a exp=%a log=%a cbrt=%a erf=%a\n", x, std::sin(x), std::exp(x), std::log(x), std::cbrt(x), std::erf(x));
}
