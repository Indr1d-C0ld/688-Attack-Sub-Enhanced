/* I nomi pubblici delle funzioni matematiche di glibc 2.41 nella build Windows del 688 (docs/32_windows.md).
   Collegate prima della UCRT, sostituiscono le sue sin, cos, atan2... cosi' una partita da' gli stessi numeri su
   Linux (glibc) e su Windows. Le funzioni stanno in dbl-64/, copiate senza modifiche da glibc 2.41
   (sysdeps/ieee754/dbl-64); shim/ fa le veci degli header interni di glibc. Licenza: LGPL-2.1 o successiva
   (COPYING.LIB). In glibc questi nomi li fanno gli alias e gli involucri w_*.c, che aggiungono solo errno. */
double __sin(double), __cos(double), __tan(double), __atan(double), __atan2(double, double), __asin(double), __acos(double);
double __atanh(double), __log1p(double), __exp(double), __exp2(double), __expm1(double), __log(double), __log2(double);
double __log10(double), __pow(double, double), __cbrt(double), __tanh(double), __erf(double), __erfc(double);
double __hypot(double, double);
double __scalbn(double, int);

/* math/s_ldexp_template.c di glibc 2.41, per uso interno (cbrt); errno a parte */
double __ldexp(double value, int e) {
    if (!__builtin_isfinite(value) || value == 0) return value + value;
    return __scalbn(value, e);
}

double sin(double x) { return __sin(x); }
double cos(double x) { return __cos(x); }
double tan(double x) { return __tan(x); }
double atan(double x) { return __atan(x); }
double atan2(double y, double x) { return __atan2(y, x); }
double asin(double x) { return __asin(x); }
double acos(double x) { return __acos(x); }
double atanh(double x) { return __atanh(x); }
double log1p(double x) { return __log1p(x); }
double exp(double x) { return __exp(x); }
double exp2(double x) { return __exp2(x); }
double expm1(double x) { return __expm1(x); }
double log(double x) { return __log(x); }
double log2(double x) { return __log2(x); }
double log10(double x) { return __log10(x); }
double pow(double x, double y) { return __pow(x, y); }
double cbrt(double x) { return __cbrt(x); }
double tanh(double x) { return __tanh(x); }
double erf(double x) { return __erf(x); }
double erfc(double x) { return __erfc(x); }
double hypot(double x, double y) { return __hypot(x, y); }

#ifdef __APPLE__
/* macOS (docs/33_macos.md): clang su Darwin riscrive due chiamate in funzioni di Apple che non sono qui sopra, e che
   darebbero i numeri della libm di Apple. sin(x) e cos(x) dello stesso x diventano una __sincos_stret(x), che rende i
   due valori in una struttura; pow(10, x) diventa __exp10(x). Qui fanno quello che il sorgente chiedeva, con glibc */
struct m688_seno_coseno { double seno, coseno; };   /* come struct __double2 di <math.h> di Apple */
struct m688_seno_coseno __sincos_stret(double x) {
    struct m688_seno_coseno r = {__sin(x), __cos(x)};
    return r;
}
double __exp10(double x) { return __pow(10.0, x); }
#endif
