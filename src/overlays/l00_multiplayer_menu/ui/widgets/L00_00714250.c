#include "common.h"

/* Returns the number of visible rows. */
s32 func_L00_00714250(u8 *list) {
    return *(s32 *)(list + 0x10E70);
}
