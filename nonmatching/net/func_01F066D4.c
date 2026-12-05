/* Not matching yet: SIZE ours 252 / retail 264 (tools/try_func.py func_01F066D4 --diff). Not part of the build. */
/* cflags: -fno-gcse -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EEE12C(void);
extern void func_01EF382C(void *);
extern s32 func_01EF3E04(s32 arg0);
extern s32 func_01F0C090(char *arg0, s32 arg1);

extern u8 D_00170DE8[];
extern u8 D_0019E2D0[];
extern u8 D_0019E2E0[];
extern u8 D_0019E2F0[];

void func_01F066D4(u8 *arg0, s32 arg1) {
    s32 *base;
    s32 *s0;
    s32 v;
    s32 i;

    i = 0;
    func_01EF382C(arg0);
    *(u8 **)(arg0 + 0xB0) = D_00170DE8;
    func_01EEDCD0(arg0 + 0x38, D_0019E2D0, 0x40);
    base = *(s32 **)(*(u8 **)(func_01EEE12C() + 0xA4) + 0x635C);
    s0 = (s32 *)((u8 *)base + 8);
    v = *s0;
    if (v != 0) {
        s0++;
loop:
        if (v != (s32)arg0) {
            if (func_0011A8A0((char *)func_01EF3E04(v), (char *)D_0019E2D0) == 0) {
                func_01F0C090((char *)D_0019E2E0, 0x24);
            }
        }
        i++;
        if (i < 0x100) {
            v = *s0;
            if (v != 0) {
                s0++;
                goto loop;
            }
        }
    }
    v = func_01EE3A18((void *)arg1, D_0019E2F0);
    *(s32 *)(arg0 + 0x34) = v;
    if (v == 0) {
        func_01F0C090((char *)D_0019E2E0, 0x2A);
    }
}
