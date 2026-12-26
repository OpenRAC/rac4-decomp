#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct { s32 v[5]; } Arr5;
extern Arr5 bit_index_masks[];
extern Arr5 bit_index_shifts[];

/* Returns the position of a set bit in the mask, probably the highest, by testing it against
   five masks and adding the matching shifts. */
s32 bit_index_of_mask(s32 mask) {
    Arr5 a = bit_index_masks[0];
    Arr5 b = bit_index_shifts[0];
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
