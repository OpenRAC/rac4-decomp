/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern s32 libc_printf(s32);
extern s32 D_001A0010[];
extern s32 D_001A0020[];

// Calls a helper on the first global, and on the second when the argument is set; returns 0.
s32 func_001480B0(s32 arg0) {
    s32 pad[4];
    libc_printf((s32)D_001A0010);
    if (arg0 != 0) {
        libc_printf((s32)D_001A0020);
    }
    return 0;
}
