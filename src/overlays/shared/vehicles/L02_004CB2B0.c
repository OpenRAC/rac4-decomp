#include "common.h"
/* Sets the byte at +0x20F of the moby's pvars. */
void func_L02_004CB2B0(void *moby, s8 value) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x20F)) = value;
}
