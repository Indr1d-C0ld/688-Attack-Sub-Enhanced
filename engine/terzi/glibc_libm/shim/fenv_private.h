/* fenv_private.h di glibc: il gioco calcola sempre arrotondando al piu' vicino, il modo predefinito; glibc qui salva e
   rimette il modo di arrotondamento, che resta quello */
#ifndef M688_FENV_PRIVATE_H
#define M688_FENV_PRIVATE_H
#define SET_RESTORE_ROUND(r) do { } while (0)
#define SET_RESTORE_ROUND_53BIT(r) do { } while (0)
#define SET_RESTORE_ROUND_NOEX(r) do { } while (0)
#define libc_feholdsetround_53bit(r) do { } while (0)
#endif
