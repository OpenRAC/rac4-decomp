/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
typedef struct { s32 value[5]; } WordTable;
extern WordTable bit_index_masks;
extern WordTable bit_index_shifts;
/* Returns the position of a set bit in the mask, probably the highest, by testing it against
   five masks and adding the matching shifts. */
s32 bit_index_of_mask(s32 input)
{
    WordTable masks = bit_index_masks;
    WordTable shifts = bit_index_shifts;
    s32 result = 0;
    if (input & masks.value[4]) {
        input >>= shifts.value[4];
        result = shifts.value[4];
    }
    if (input & masks.value[3]) {
        input >>= shifts.value[3];
        result |= shifts.value[3];
    }
    if (input & masks.value[2]) {
        input >>= shifts.value[2];
        result |= shifts.value[2];
    }
    if (input & masks.value[1]) {
        input >>= shifts.value[1];
        result |= shifts.value[1];
    }
    if (input & masks.value[0]) {
        result |= shifts.value[0];
    }
    return result;
}
