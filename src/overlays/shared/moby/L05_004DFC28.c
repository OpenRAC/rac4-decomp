#include "common.h"
/* Clears the word at +0x254 of the moby's vars, the turret's pitch speed. */
void func_L05_004DFC28(void *moby) {
    (*(s32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x254)) = 0;
}
