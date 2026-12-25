#include "common.h"

/* Sets bit 0x10000 of the flags word at +0xC of the object and returns 0. */
s32 func_L00_006A5F48(void *object) {
    *(u32*)((u8*)object + 0xc) |= 0x10000; return 0;
}
