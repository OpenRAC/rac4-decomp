#include "common.h"

/* Returns whether the first shown line is 0. */
s32 func_L00_007159E0(void *box) {
    return *(u32*)((u8*)box + 0xB70) == 0;
}
