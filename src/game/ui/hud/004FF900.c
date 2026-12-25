#include "common.h"

/* Returns the root element slot (+0x2678) that layouts loaded by event are placed in. */
s32 func_004FF900(u8 **page) {
    return *(s32 *)(*page + 0x2678);
}
