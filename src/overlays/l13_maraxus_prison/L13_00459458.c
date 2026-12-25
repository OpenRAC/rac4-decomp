#include "common.h"

/* Returns 1 when the byte at +0x33 of the moby's pvars is not 0, else 0. */
s32 func_L13_00459458(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 51) != 0;
}
