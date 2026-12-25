#include "common.h"

extern u8 D_0030DD68[];

/* Writes 2 to the word at +0x40 of record `index` in D_0030DD68 (0x50 bytes each). */
void func_L00_0062D088(s32 index) {
    u8 *ptr;
    ptr = D_0030DD68 + (index * 0x50);
    *(s32 *)(ptr + 0x40) = 2;
}
