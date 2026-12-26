#include "common.h"
#include "names/levels.h"
/* Sets the byte at +0x33 of the moby's pvars to 1. */
void switch_box_set_completed_l13(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 51) = 1;
}
