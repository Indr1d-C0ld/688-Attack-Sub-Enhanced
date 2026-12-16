/* math-underflow.h di glibc: forza l'eccezione di underflow, non cambia i valori */
#ifndef M688_MATH_UNDERFLOW_H
#define M688_MATH_UNDERFLOW_H
#include <float.h>
#include <math.h>
#include "math-barriers.h"
#define math_check_force_underflow(x) do { __typeof (x) __f = (x); if (__builtin_fabs (__f) < DBL_MIN) { __typeof (x) __v = __f * __f; math_force_eval (__v); } } while (0)
#define math_check_force_underflow_nonneg(x) math_check_force_underflow (x)
#define math_check_force_underflow_complex(x) do { } while (0)
#endif
