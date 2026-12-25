#include "common.h"
/* Returns the byte at +0x1F2 of the moby's private data. */
u8 func_L05_004651F8(void *moby) {
    return (*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x1F2));
}
