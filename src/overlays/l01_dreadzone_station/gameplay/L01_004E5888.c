#include "common.h"

/* Returns whether the byte at +5 of the moby's variables is set; probably the active flag of the
   hero size effect. */
s32 func_L01_004E5888(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 5) != 0;
}
