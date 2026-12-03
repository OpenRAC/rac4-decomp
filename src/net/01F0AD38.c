/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern u32 func_01EED8A4(s32 arg0, s32 arg1, s32 arg2);
extern void func_01EF0C54(void *arg0);
extern s32 func_01EF0CB4(void *arg0);
extern s32 func_01EF4188(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_01F0C090(const char *arg0, s32 arg1);
extern s32 D_0019E698[];

/* Checks the object's state and its connection, then either adjusts the link through the handler table or sends the setup message; returns 0 or 1. */
s32 func_01F0AD38(u8 *arg0, s32 arg1)
{
    u8 *s2;
    s32 s0;
    s32 v;
    s32 neg;

    s2 = *(u8 **)(*(u8 **)(arg0 + 0x80) + 4);
    if (*(s32 *)arg0 == 0) {
        func_01F0C090(D_0019E698, 0x7B);
    }
    if (s2 == 0) {
        func_01F0C090(D_0019E698, 0x7C);
    }
    if (arg1 == 0) {
        func_01F0C090(D_0019E698, 0x7D);
    }
    if (((s32 (*)(u8 *))(*(s32 *)(*(u8 **)(arg0 + 0xB0) + 0x20)))(arg0) == 0) {
        return 1;
    }
    s0 = ((s32 (*)(u8 *, s32))(*(s32 *)(*(u8 **)(s2 + 0xD8) + 0x1C)))(s2, 0x11);
    if (s0 != 0) {
        if (func_01EF0CB4(*(u8 **)(arg0 + 0xD8)) >= 0xFB) {
            neg = s0 < 0;
            v = s0;
            if (neg) {
                v = -s0;
            }
            if (v >= 0x2E) {
                func_01EF0C54(*(u8 **)(arg0 + 0xD8));
                if (s0 < 0) {
                    ((void (*)(u8 *, s32))(*(s32 *)(*(u8 **)(arg0 + 0xB0) + 0x7C)))(arg0, -1);
                } else {
                    ((void (*)(u8 *, s32))(*(s32 *)(*(u8 **)(arg0 + 0xB0) + 0x7C)))(arg0, 1);
                }
                return 0;
            }
        }
    }
    if (func_01EED8A4(s2, 0x11, 0) != 0 || func_01EED8A4(s2, 0x11, 1) != 0 ||
        func_01EED8A4(s2, 0x11, 2) != 0 || func_01EED8A4(s2, 0x11, 3) != 0) {
        s0 = *(s32 *)*(u8 **)(arg0 + 0x80);
        if (s0 == 0) {
            func_01F0C090(D_0019E698, 0x9B);
        }
        return func_01EF4188(arg0, s2, s0, *(s32 *)arg0, arg1) == 0;
    }
    return 1;
}
