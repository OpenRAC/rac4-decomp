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

/* Input handler of the list widget: shoulder-style buttons step through its items, direction
   buttons move the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 func_01EF76A4(Type3 *widget, s32 page) {
    s32 (*accepts_input)(void *, s32);
    u8 *input;

    accepts_input = widget->fB0->f20;
    input = widget->f80->f4;
    if (accepts_input(widget, page) != 0) {
        if (func_01EED8A4((s32)input, 0x11, 0xD) != 0) {
            func_01EF7CA8(widget, D_0016E580);
            return 0;
        }
        if (func_01EED8A4((s32)input, 0x11, 0xC) != 0) {
            func_01EF7CA8(widget, D_0016E584);
            return 0;
        }
        if (func_01EED8A4((s32)input, 0x11, 0xE) != 0) {
            if (widget->fD4 != 0) {
                func_01EF7B14(widget, D_0016E584);
                return 0;
            }
            return 1;
        }
        if (func_01EED8A4((s32)input, 0x11, 0xF) != 0) {
            if (widget->fD4 != 0) {
                func_01EF7B14(widget, D_0016E580);
                return 0;
            }
            return 1;
        }
        if (func_01EED8A4((s32)input, 0x11, 0) != 0 ||
            func_01EED8A4((s32)input, 0x11, 1) != 0 ||
            func_01EED8A4((s32)input, 0x11, 2) != 0 ||
            func_01EED8A4((s32)input, 0x11, 3) != 0) {
            return func_01EF4188(widget, input, widget->f80->f0, widget->f0, page) == 0;
        }
    }
    return 1;
}
