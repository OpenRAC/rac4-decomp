/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EF4188(void *arg0, u8 *arg1, void **arg2, s32 arg3, s32 arg4);
extern void func_01EF7B14(void *p, u32 delta);
extern s32 func_01EF7CA8(void *p, u32 delta);
extern u32 D_0016E580;
extern u32 D_0016E584;

typedef struct {
    u8 pad0[0x20];
    s32 (*f20)(void *, s32);
} Type1;

typedef struct {
    void **f0;
    u8 *f4;
} Type2;

typedef struct {
    s32 f0;
    u8 pad4[0x7C];
    Type2 *f80;
    u8 pad84[0x2C];
    Type1 *fB0;
    u8 padB4[0x20];
    s32 fD4;
} Type3;

// Handles directional input for a UI widget, delegating scroll/step actions or fallback input handling.
s32 func_01EF76A4(Type3 *arg0, s32 arg1) {
    s32 (*fn)(void *, s32);
    u8 *s0;

    fn = arg0->fB0->f20;
    s0 = arg0->f80->f4;
    if (fn(arg0, arg1) != 0) {
        if (func_01EED8A4((s32)s0, 0x11, 0xD) != 0) {
            func_01EF7CA8(arg0, D_0016E580);
            return 0;
        }
        if (func_01EED8A4((s32)s0, 0x11, 0xC) != 0) {
            func_01EF7CA8(arg0, D_0016E584);
            return 0;
        }
        if (func_01EED8A4((s32)s0, 0x11, 0xE) != 0) {
            if (arg0->fD4 != 0) {
                func_01EF7B14(arg0, D_0016E584);
                return 0;
            }
            return 1;
        }
        if (func_01EED8A4((s32)s0, 0x11, 0xF) != 0) {
            if (arg0->fD4 != 0) {
                func_01EF7B14(arg0, D_0016E580);
                return 0;
            }
            return 1;
        }
        if (func_01EED8A4((s32)s0, 0x11, 0) != 0 ||
            func_01EED8A4((s32)s0, 0x11, 1) != 0 ||
            func_01EED8A4((s32)s0, 0x11, 2) != 0 ||
            func_01EED8A4((s32)s0, 0x11, 3) != 0) {
            return func_01EF4188(arg0, s0, arg0->f80->f0, arg0->f0, arg1) == 0;
        }
    }
    return 1;
}
