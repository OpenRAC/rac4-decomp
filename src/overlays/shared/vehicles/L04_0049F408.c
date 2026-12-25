#include "common.h"
/* Stores a byte at +0x2D4 of the moby's private data. */
void func_L04_0049F408(void *moby, s8 value) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x2D4)) = value;
}
