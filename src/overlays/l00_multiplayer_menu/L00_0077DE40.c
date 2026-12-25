#include "common.h"
#include "names/core.h"

s32 libc_memset(s32 *, s32, s32);
extern s32 D_003B1720_[];
#define D_003B1720 (D_003B1720_[0])

/* Clears six words at D_003B1720 and five bytes at +0xDC of the given object. */
void func_L00_0077DE40(s32 object) {
    D_003B1720 = 0;
    libc_memset(&D_003B1720 + 1, 0, 0x14);
    libc_memset(object + 0xDC, 0, 5);
}
