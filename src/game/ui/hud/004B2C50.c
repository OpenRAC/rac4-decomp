#include "common.h"
#include "names/core.h"

s32 libc_sprintf(void *, void *, s32, s32);
extern s32 D_0021F7C0_[];
extern s32 D_3096D0_[];
#define D_0021F7C0 (D_0021F7C0_[0])
#define D_3096D0 (D_3096D0_[0])

/* Formats a stat row's value together with the word in D_003096D0 into its text buffer. */
void func_004B2C50(u8 *row) {
    libc_sprintf(row + 8, &D_0021F7C0, *(s32 *)row, D_3096D0);
}
