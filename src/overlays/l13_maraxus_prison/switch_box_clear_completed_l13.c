#include "common.h"
#include "names/levels.h"

/* Clears the byte at +0x33 of the moby's pvars. */
void switch_box_clear_completed_l13(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x33) = 0;
}
