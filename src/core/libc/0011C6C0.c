/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"

extern void libc_stdio_std(void *, s32, s32, void *);
extern void libc_cleanup_r(void *);

// Registers the three sub-objects of one transfer object.
void func_0011C6C0(u8 *arg0) {
    u8 *p;

    p = arg0 + 0x1E4;
    *(s32 *)(arg0 + 0x3C) = (s32)libc_cleanup_r;
    *(s32 *)(arg0 + 0x38) = 1;
    libc_stdio_std(p, 4, 0, arg0);
    libc_stdio_std(arg0 + 0x23C, 9, 1, arg0);
    libc_stdio_std(arg0 + 0x294, 0xA, 2, arg0);
    *(s32 *)(arg0 + 0x1D8) = 0;
    *(s32 *)(arg0 + 0x1DC) = 3;
    *(u8 **)(arg0 + 0x1E0) = p;
}
