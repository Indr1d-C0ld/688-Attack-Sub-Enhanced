/* Strato minimo per compilare fuori da glibc, nelle build Windows e macOS del 688, le funzioni matematiche di glibc 2.41
   (sysdeps/ieee754/dbl-64): docs/32_windows.md, docs/33_macos.md. Incluso a forza in ogni file di ../dbl-64. Sostituisce
   le macro interne di glibc con le stesse definizioni (x86-64, FLT_EVAL_METHOD 0, niente FMA), senza toccare i calcoli. */
#ifndef M688_GLIBC_COMPAT_H
#define M688_GLIBC_COMPAT_H
/* niente FMA anche su arm64: clang vi definisce __FP_FAST_FMA, e log, log2, pow, hypot e dla.h (sin, cos, tan, atan,
   atan2, asin) prenderebbero la via con __builtin_fma, che dà altri numeri nell'ultima cifra rispetto a x86-64 */
#undef __FP_FAST_FMA
#include <errno.h>
#include <stdint.h>
#define attribute_hidden
#define attribute_tls_model_ie
#define __glibc_likely(c) __builtin_expect((c), 1)
#define __glibc_unlikely(c) __builtin_expect((c), 0)
#define __set_errno(e) (errno = (e))
#ifndef __always_inline
#define __always_inline __inline __attribute__((__always_inline__))
#endif
#ifndef __attribute_noinline__
#define __attribute_noinline__ __attribute__((__noinline__))
#endif
#define libm_hidden_proto(name)
#define libm_hidden_def(name)
#define hidden_proto(name)
#define hidden_def(name)
#define strong_alias(a, b)
#define weak_alias(a, b)
#define libm_alias_double(from, to)
#define libm_alias_finite(from, to)
#define declare_mgen_alias(from, to)
#define SECTION
#define NOINLINE __attribute__((__noinline__))
/* i nomi interni di glibc: le funzioni restano con il loro nome, quelle chiamate fra loro con il __ieee754 */
#define __ieee754_exp __exp
#define __ieee754_log __log
#define __ieee754_log2 __log2
#define __ieee754_log10 __log10
#define __ieee754_pow __pow
#define __ieee754_exp2 __exp2
#define __ieee754_atan2 __atan2
#define __ieee754_asin __asin
#define __ieee754_acos __acos
#define __ieee754_atanh __atanh
#define __ieee754_hypot __hypot
double __sin(double), __cos(double), __tan(double), __atan(double), __atan2(double, double), __asin(double), __acos(double);
double __atanh(double), __log1p(double), __exp(double), __exp2(double), __expm1(double), __log(double), __log2(double);
double __log10(double), __pow(double, double), __cbrt(double), __tanh(double), __erf(double), __erfc(double);
double __hypot(double, double);
/* frexp e ldexp anche da glibc (s_frexp.c, s_scalbn.c, __ldexp in glibc_libm.c): quelle della UCRT ai bordi
   (subnormali, infiniti) non fanno lo stesso, e cbrt le usa */
double __frexp(double, int*), __ldexp(double, int), __scalbn(double, int);
#define __fabs __builtin_fabs
#define __copysign __builtin_copysign
#define __sqrt __builtin_sqrt
#endif
