#include "common.h"
#include "names/core.h"

s32 libc_memset(void *, s32, s32);
extern s32 D_00172638_[];
#define D_00172638 (D_00172638_[0])

/* Zeroes the 0x100 bytes at D_00172638. */
void func_0015B7E0(void) {
    libc_memset(&D_00172638, 0, 0x100);
}
