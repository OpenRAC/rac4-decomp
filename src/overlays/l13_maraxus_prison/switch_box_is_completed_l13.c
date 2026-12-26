#include "common.h"
#include "names/levels.h"

/* Returns 1 when the byte at +0x33 of the moby's pvars is not 0, else 0. */
s32 switch_box_is_completed_l13(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 51) != 0;
}
