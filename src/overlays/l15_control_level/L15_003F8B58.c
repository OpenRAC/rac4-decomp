#include "common.h"

/* Sets the word at pvars+0x68 of the object to 1. */
void func_L15_003F8B58(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0xAC) + 0x68) = 1;
}
