/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

extern s32 func_L00_00764420(s32);
extern void func_L00_0072EDC0(u8 *, s32);
extern s32 func_L00_007644A8(s32);

#define VT(o, off) (*(u8 **)((o) + 0x58) + (off))
#define GET(off) (*(s32 (**)(u8 *))VT(*(u8 **)(arg0 + (off)), 0xA8))(*(u8 **)(arg0 + (off)))
#define SET(off, n) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0xA4))(*(u8 **)(arg0 + (off)), n)
#define SHOW(off, n) (*(s32 (**)(u8 *, s32, s32))VT(*(u8 **)(arg0 + (off)), 0x20))(*(u8 **)(arg0 + (off)), n, 0)

void func_L00_0072EC88(u8 *arg0) {
    s32 s0;

    func_L00_0072EDC0(arg0, func_L00_00764420(GET(0xC0)));
    s0 = GET(0xC0);
    if (s0 == func_L00_007644A8(0x29) || (s0 = GET(0xC0), s0 == func_L00_007644A8(0x30))) {
        SET(0xD0, 0);
        SHOW(0xD0, 3);
        SHOW(0x140, 3);
    } else {
        SHOW(0xD0, 0);
        SET(0xD0, arg0[0x74C] != 0);
        SHOW(0x140, arg0[0x74C] ? 0 : 3);
    }
}
