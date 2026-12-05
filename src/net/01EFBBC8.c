/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EEE12C(void);
extern void func_01EEF6A8(void *, void *);
extern s32 func_01EF4188(void *, void *, s32, s32, s32);
extern void func_01F0C090(char *, s32);
extern char D_0019D4A0[];

/* Checks the object's state, runs its per-frame hooks and returns 1 unless the stage check fails. */
s32 func_01EFBBC8(s32 *arg0, s32 arg1) {
    s32 *temp_s1;
    s32 *temp_v0;
    s32 temp_s2;

    temp_s1 = (s32 *)((s32 *)arg0[0x20])[1];
    if (arg0[0] == 0) {
        func_01F0C090(D_0019D4A0, 0xE2);
    }
    if (temp_s1 == NULL) {
        func_01F0C090(D_0019D4A0, 0xE3);
    }
    if (arg1 == 0) {
        func_01F0C090(D_0019D4A0, 0xE4);
    }
    if (((s32 (*)(void *))((s32 *)arg0[0x2C])[8])(arg0) == 0) {
        return 1;
    }
    temp_v0 = (s32 *)func_01EEE12C();
    if (temp_v0[9] == 0) {
        if (func_01EED8A4((s32)temp_s1, 0x11, 0) != 0 || func_01EED8A4((s32)temp_s1, 0x11, 1) != 0 ||
            func_01EED8A4((s32)temp_s1, 0x11, 2) != 0 || func_01EED8A4((s32)temp_s1, 0x11, 3) != 0) {
            temp_s2 = ((s32 *)arg0[0x20])[0];
            if (temp_s2 == 0) {
                func_01F0C090(D_0019D4A0, 0xF2);
            }
            return func_01EF4188(arg0, temp_s1, temp_s2, arg0[0], arg1) == 0;
        }
        if (func_01EED8A4((s32)temp_s1, 0x11, 0x12) != 0) {
            if (((s32 (*)(void *))((s32 *)arg0[0x2C])[0xB])(arg0) != 0) {
                func_01EEF6A8(temp_v0, arg0);
            }
        }
        if (((s32 (*)(void *))((s32 *)arg0[0x2C])[0xB])(arg0) != 0) {
            ((void (*)(void *, void *))((s32 *)arg0[0x2C])[0x1A])(arg0, temp_s1);
            return 1;
        }
    } else if (((s32 (*)(void *))((s32 *)arg0[0x2C])[0xB])(arg0) != 0) {
        ((void (*)(void *, void *))((s32 *)temp_s1[0x36])[0xC])(temp_s1, arg0);
    }
    return 1;
}
