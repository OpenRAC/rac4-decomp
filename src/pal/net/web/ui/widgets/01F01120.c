/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Obj Obj;

typedef struct {
    s32 f0;
    s32 f4;
} Inner;

typedef struct {
    u8 pad0[0x20];
    s32 (*f20)(Obj *);
} Ops;

struct Obj {
    s32 f0;
    u8 pad4[0x7C];
    Inner *f80;
    u8 pad84[0x2C];
    Ops *fB0;
    u8 padB4[0x8];
    s32 fBC;
    u8 padC0[0xB8];
    s32 f178;
    u8 pad17C[0x4];
    void *f180;
};

extern u32 func_01EED8A4__pal(s32, s32, s32);
extern void func_01EF0C54(void *);
extern s32 timer_elapsed(void *);
extern s32 func_01F00D68();
extern void func_01F00E54(void *, s32);
extern s32 func_01F00F78(Obj *, s32);
extern void func_01F02AE0(void *, s32, s32);
extern void func_01F02C18(void *, s32);
extern void assert_fail(char *, s32);
extern char D_0019DC20[];

/* Checks the object, runs its fB0->f20 callback, then polls input codes and dispatches to the matching handler. */
s32 func_01F01120__pal(Obj *arg0, s32 arg1) {
    s32 s2;
    s32 s0;

    s2 = arg0->f80->f4;
    if (arg0->f0 == 0) {
        assert_fail(D_0019DC20, 0x1F4);
    }
    if (s2 == 0) {
        assert_fail(D_0019DC20, 0x1F5);
    }
    if (arg1 == 0) {
        assert_fail(D_0019DC20, 0x1F6);
    }
    if (arg0->fB0->f20(arg0) == 0) {
        return 1;
    }
    if (arg0->f178 != 0) {
        return func_01F00F78(arg0, arg1);
    }
    if (func_01F00D68(arg0, arg1) != 0) {
        return 0;
    }
    if (arg0->fBC <= 0) {
        return 1;
    }
    s0 = func_01EED8A4__pal(s2, 0x11, 0xA);
    if (s0 != 0 || (s0 = func_01EED8A4__pal(s2, 0x11, 0xB)) != 0) {
        if (timer_elapsed(arg0->f180) > 0xFA && (s0 < 0 ? -s0 : s0) > 0x2D) {
            func_01EF0C54(arg0->f180);
            if (s0 > 0) {
                func_01F02C18(arg0, 2);
            } else {
                func_01F02C18(arg0, -2);
            }
            return 0;
        }
    }
    s0 = func_01EED8A4__pal(s2, 0x11, 8);
    if (s0 != 0 || (s0 = func_01EED8A4__pal(s2, 0x11, 9)) != 0) {
        if (timer_elapsed(arg0->f180) > 0xFA && (s0 < 0 ? -s0 : s0) > 0x2D) {
            func_01EF0C54(arg0->f180);
            if (s0 < 0) {
                func_01F02C18(arg0, -1);
            } else {
                func_01F02C18(arg0, 1);
            }
            return 0;
        }
    }
    if (func_01EED8A4__pal(s2, 0x11, 0x10) != 0) {
        func_01F00E54(arg0, arg1);
        return 0;
    }
    if (func_01EED8A4__pal(s2, 0x11, 5) != 0) {
        func_01F02AE0(arg0, 1, 1);
        return 0;
    }
    if (func_01EED8A4__pal(s2, 0x11, 4) != 0) {
        func_01F02AE0(arg0, -1, 1);
        return 0;
    }
    return 1;
}
