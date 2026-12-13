/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

extern s32 func_01EA42D8(s32);
extern s32 D_00167F2C[];
extern s32 D_00167F3C[];

// Calls a callback on the record's sub-object and returns a status code.
s32 func_01EA3B10(u8 *a0, s32 mode) {
    s32 r;

    if (a0 == 0) {
        return 0x17;
    }
    if (*(s32 *)(a0 + 0x468) != 2) {
        r = ((s32 (*)(s32))*(s32 *)((u8 *)D_00167F2C[0] + 0x40))(*(s32 *)(a0 + 0x470));
        r = func_01EA42D8(r);
        if (r != 0) {
            return r;
        }
    } else {
        if (((s32 (*)(s32))*(s32 *)((u8 *)D_00167F3C[0] + 0x4C))(*(s32 *)(a0 + 0x474)) != 0) {
            return 0x25;
        }
    }
    return 0;
}
