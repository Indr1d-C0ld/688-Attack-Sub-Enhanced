/* math.h per i file di glibc nella build Windows (docs/32_windows.md): quello di mingw-w64, ma con le costanti di
   fpclassify di glibc (FP_NAN 0, FP_INFINITE 1, FP_ZERO 2, FP_SUBNORMAL 3, FP_NORMAL 4). Il codice di glibc ne usa
   l'ordine (s_cbrt.c: fpclassify (x) <= FP_ZERO), che con le costanti di mingw (FP_NORMAL 0x400 < FP_ZERO 0x4000)
   sarebbe sbagliato */
#include_next <math.h>
#undef FP_NAN
#undef FP_INFINITE
#undef FP_ZERO
#undef FP_SUBNORMAL
#undef FP_NORMAL
#undef fpclassify
#define FP_NAN 0
#define FP_INFINITE 1
#define FP_ZERO 2
#define FP_SUBNORMAL 3
#define FP_NORMAL 4
#define fpclassify(x) __builtin_fpclassify (FP_NAN, FP_INFINITE, FP_NORMAL, FP_SUBNORMAL, FP_ZERO, x)
