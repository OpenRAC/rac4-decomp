#include "common.h"

#include "common.h"
#include "names/core.h"

extern s32 libc_printf(const char *, ...);
extern s32 D_00220920[];

// Calls `libc_printf` with a fixed global pointer and arg1's second word, then returns 1.
s32 func_004F2048(s32 arg0, s32 *arg1) {
    libc_printf((const char *)D_00220920, (const char *)arg1[1]);
    return 1;
}
