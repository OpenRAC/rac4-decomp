#include "common.h"
/* Sets the byte at pvars+0x1AC of the object to 1. */
void func_L15_004A0A10(void *moby) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x1AC)) = 1;
}
