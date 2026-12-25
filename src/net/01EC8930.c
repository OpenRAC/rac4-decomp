/* cflags: @ee32-040921 -O2 -G0 -mcheck-zero-division */
#include "common.h"

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    u8 padC[0x64];
    s32 f70;
    s32 f74;
    u8 pad78[0x24];
    s32 f9C;
    void *fA0;
    void (*fA4)(void *, s32, s32, s32, s32);
} Type1;

extern s8 D_00197B38[];
extern s32 func_01EA9850(u8 *, u16 *);
extern s32 func_01EC78E8(u32, u8, u8, s32);
extern s32 func_01EC51F8(u32);
extern s32 func_01EC78C8(s32);
extern s32 func_01EC52E0(s32);
extern s32 func_01EC5328(Type1 *);
extern void func_0011D6C8(void *);

/* Reads the answer to a request, its code and an optional second word, and takes the session to its next state. */
s32 func_01EC8930(Type1 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u16 word;
    u16 code;
    u32 base = 100;
    u32 used = 2;
    u8 *rest;
    u8 kind;
    u8 detail;
    s32 ret;

    func_01EA9850(arg2, &code);
    rest = arg2 + 2;
    kind = code / base;
    detail = code % 100;
    if ((u8)func_01EC78E8(arg0->f4, kind, detail, 0) == 0) {
        arg0->f8 = 0xB;
        if (arg0->fA4 != NULL) {
            s32 session = arg0->f0;

            arg0->fA4(arg0->fA0, 0, 0, 0, 3);
            if (func_01EC51F8(session) == 0) {
                ret = 0xCB23;
                goto out;
            }
        }
        goto ok;
    }
    arg0->f70 = kind * base + detail;
    if (used < arg3) {
        func_01EA9850(rest, &word);
        arg0->f74 = word;
    }
    if (func_01EC78C8(arg0->f0) != 0) {
        if (arg0->f74 == 1) {
            ret = func_01EC52E0(arg0->f9C);
            if (ret != 0) {
                goto out;
            }
            arg0->f8 = 3;
            goto ok;
        }
        func_0011D6C8(D_00197B38);
        ret = 0xCB33;
        goto out;
    }
    ret = func_01EC5328(arg0);
    if (ret != 0) {
        goto out;
    }
    arg0->f8 = 4;
ok:
    ret = 0;
out:
    return ret;
}
