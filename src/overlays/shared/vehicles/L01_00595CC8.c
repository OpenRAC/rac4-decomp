#include "common.h"
/* Returns the word at +0x18 of the block at moby +0xAC when flag 0x20 is set, else 0; callers
   read a speed from it. */
s32 func_L01_00595CC8(void *moby) {
    void *block;

    if ((moby == NULL) || (block = (*(void **)((u8 *)(moby) + 0xAC)), (block == NULL)) || !((*(u16 *)((u8 *)(moby) + 0x34)) & 0x20)) {
        return 0;
    }
    return (*(s32 *)((u8 *)(block) + 0x18));
}
