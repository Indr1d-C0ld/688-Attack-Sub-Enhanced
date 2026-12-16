/* endian.h di glibc (include/endian.h) per la build Windows, x86-64 little endian: docs/32_windows.md. Come in glibc,
   solo LITTLE_ENDI e' definita: il codice IBM sceglie le tabelle con #ifdef BIG_ENDI / #ifdef LITTLE_ENDI */
#ifndef M688_ENDIAN_H
#define M688_ENDIAN_H
#define __LITTLE_ENDIAN 1234
#define __BIG_ENDIAN 4321
#define __BYTE_ORDER __LITTLE_ENDIAN
#define __FLOAT_WORD_ORDER __BYTE_ORDER
#define LITTLE_ENDI 1
#define HIGH_HALF 1
#define LOW_HALF 0
#endif
