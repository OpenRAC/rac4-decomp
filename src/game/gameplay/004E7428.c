#include "common.h"

// Returns nonzero when the byte at D_20FF20 indexed by id is nonzero.
extern u8 D_20FF20[];

/* Returns 1 if the byte for the id in the table at D_20FF20 is set, else 0. */
s32 func_004E7428(s32 id) {
    return D_20FF20[id] != 0;
}
