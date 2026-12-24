#include "common.h"

/* Clears bit 1 of the halfword at 0x34. */
void func_L15_003E40E0(void *p) {
    *(u16*)((u8*)p + 0x34) &= 0xfffd;
}
