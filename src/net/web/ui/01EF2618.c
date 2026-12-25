#include "common.h"

/* Returns whether the pair list is non-empty. */
s32 func_01EF2618(u8 *list) {
    return *(s32 *)(list + 0x400) > 0;
}
