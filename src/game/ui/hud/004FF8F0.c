#include "common.h"

/* Stores the root element slot (+0x2678) that layouts loaded by event are placed in. */
void func_004FF8F0(u8 **page, s32 slot) {
    *(s32 *)(*page + 0x2678) = slot;
}
