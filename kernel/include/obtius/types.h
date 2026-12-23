#ifndef OBTIUS_TYPES_H
#define OBTIUS_TYPES_H

#include <limits.h>

#if CHAR_BIT != 8
#error "ObtiKernel requires 8-bit bytes"
#endif

typedef unsigned char obti_u8;
typedef unsigned short obti_u16;
typedef unsigned int obti_u32;
typedef unsigned long long obti_u64;
typedef signed char obti_i8;
typedef signed short obti_i16;
typedef signed int obti_i32;
typedef signed long long obti_i64;

_Static_assert(sizeof(obti_u8) == 1, "obti_u8 must be 8 bits");
_Static_assert(sizeof(obti_u16) == 2, "obti_u16 must be 16 bits");
_Static_assert(sizeof(obti_u32) == 4, "obti_u32 must be 32 bits");
_Static_assert(sizeof(obti_u64) == 8, "obti_u64 must be 64 bits");

typedef enum {
    OBTI_STATUS_OK = 0,
    OBTI_STATUS_NOT_IMPLEMENTED = 1,
    OBTI_STATUS_INVALID_ARGUMENT = 2
} obti_status_t;

#endif
