#include "common.h"
#include "names/core.h"

s32 libc_memset(s32, s32, s32);
extern s32 D_23ABC4_[];
#define D_23ABC4 (D_23ABC4_[0])

/* Fills the 0x40000 bytes at the pointer in D_0023ABC4 with the byte 0xEF, the low byte of
   0xDEADBEEF. */
void func_004965E8(void) {
    libc_memset(D_23ABC4, 0xDEADBEEF, 0x40000);
}
