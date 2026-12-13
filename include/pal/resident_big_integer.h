#ifndef RAC4_PAL_RESIDENT_BIG_INTEGER_H
#define RAC4_PAL_RESIDENT_BIG_INTEGER_H

#include "common.h"

/* The resident arithmetic library keeps a signed count and 64-bit digits. */
typedef struct {
    s32 capacity;
    s32 count;
    u64 *digits;
} ResidentBigInt;

void func_00410468(s32 *);
void func_00410478(ResidentBigInt *);
s32 func_0040EA70(ResidentBigInt *, ResidentBigInt *);
s32 func_0040EAE0(ResidentBigInt *, ResidentBigInt *);

#endif
