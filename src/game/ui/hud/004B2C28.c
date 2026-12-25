#include "common.h"
#include "names/core.h"

extern char D_0021F7B8[];
extern void libc_sprintf(void *dst, void *fmt, s32 v);

/* Formats a stat row's value as a number into its text buffer. */
void func_004B2C28(u8 *row) {
    libc_sprintf(row + 8, D_0021F7B8, *(s32 *)row);
}
