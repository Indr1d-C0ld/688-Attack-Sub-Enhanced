/* le barriere di glibc per x86-64 (sysdeps/x86/fpu/math-barriers.h): impediscono al compilatore di spostare o
   togliere un calcolo, non lo cambiano */
#ifndef M688_MATH_BARRIERS_H
#define M688_MATH_BARRIERS_H
#define math_opt_barrier(x) ({ __typeof (x) __x = (x); __asm__ ("" : "+x" (__x)); __x; })
#define math_force_eval(x) ({ __typeof (x) __x = (x); __asm__ __volatile__ ("" : : "x" (__x)); })
#endif
