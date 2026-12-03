#ifndef RAC4_PAL_L00_BIG_INTEGER_H
#define RAC4_PAL_L00_BIG_INTEGER_H

#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

#endif
