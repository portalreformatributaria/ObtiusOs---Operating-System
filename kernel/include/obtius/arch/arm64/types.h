#ifndef OBTIUS_ARCH_ARM64_TYPES_H
#define OBTIUS_ARCH_ARM64_TYPES_H

#include "obtius/types.h"

typedef obti_u64 obti_word_t;
typedef unsigned long obti_size_t;

_Static_assert(sizeof(obti_word_t) == 8, "ARM64 words must be 64 bits");

#endif
