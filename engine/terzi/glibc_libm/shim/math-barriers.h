/* le barriere di glibc per x86-64 (sysdeps/x86/fpu/math-barriers.h) e per arm64 (sysdeps/aarch64/fpu/math-barriers.h,
   l'app per macOS su Apple Silicon: docs/33_macos.md): impediscono al compilatore di spostare o togliere un calcolo, non
   lo cambiano. Differiscono solo nella classe del registro: "x" (SSE) su x86-64, "w" (SIMD e virgola mobile) su arm64 */
#ifndef M688_MATH_BARRIERS_H
#define M688_MATH_BARRIERS_H
#if defined(__aarch64__)
#define math_opt_barrier(x) ({ __typeof (x) __x = (x); __asm__ ("" : "+w" (__x)); __x; })
#define math_force_eval(x) ({ __typeof (x) __x = (x); __asm__ __volatile__ ("" : : "w" (__x)); })
#else
#define math_opt_barrier(x) ({ __typeof (x) __x = (x); __asm__ ("" : "+x" (__x)); __x; })
#define math_force_eval(x) ({ __typeof (x) __x = (x); __asm__ __volatile__ ("" : : "x" (__x)); })
#endif
#endif
