#include "common.h"

/* Writes 0x7FFF to the halfword at +0x74 of the moby. */
void func_L01_00506DC8(void *moby) {
    *(u16*)((u8*)moby + 0x74) = 0x7fff;
}
