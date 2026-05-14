/**
 * @file tools.h
 * @brief Interface du fichier tools.c.
 * *Peut être édité si besoin*.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <stdbool.h>
#include <limits.h>
#include <stdio.h>

// n bits -> ceil(n*ln(2)/ln(10)) ~ ceil(n * 0.30103) < 28/93 decimal digits.
// (+ 2 for the sign and the rounding).
#define MAX_DECIMAL_SIZE(x)  ((size_t)(CHAR_BIT * sizeof(x) * 28 / 93) + 2)

short max(short a, short b);

short min(short a, short b);

// C2x typeof supported by clang and gcc but not by ccls.
#define SWAP(a, b)  \
  do {              \
    typeof(a) temp; \
    temp = a;       \
    a    = b;       \
    b    = temp;    \
  } while (0)

#endif // TOOLS_H_
