#include "common.h"

typedef struct { s32 v[5]; } Arr5;
extern Arr5 D_003B16C0[];
extern Arr5 D_003B16D8[];

/* Returns the position of a set bit in the mask, probably the highest, by testing it against
   five masks and adding the matching shifts. */
s32 func_L15_004D7108(s32 mask) {
    Arr5 a = D_003B16C0[0];
    Arr5 b = D_003B16D8[0];
    s32 index = 0;
    s32 t;

    if (mask & a.v[4]) {
        t = b.v[4];
        mask >>= t;
        index = t;
    }
    if (mask & a.v[3]) {
        t = b.v[3];
        mask >>= t;
        index |= t;
    }
    if (mask & a.v[2]) {
        t = b.v[2];
        mask >>= t;
        index |= t;
    }
    if (mask & a.v[1]) {
        t = b.v[1];
        mask >>= t;
        index |= t;
    }
    if (mask & a.v[0]) {
        index |= b.v[0];
    }
    return index;
}
