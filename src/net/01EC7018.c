/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern s32 func_01EA71F0(void *arg0, s32 *arg1);
s32 func_01EA6D70(void *arg0, s32 arg1);
s32 func_01EA70F8(void *arg0, s32 arg1, s32 arg2);
s32 func_01EA72C8(void *arg0, s32 *arg1);
s32 func_01EA73A8(void *arg0, s32 *arg1);
extern s32 func_01EAB270(void *);
s32 func_01EC77C0(void *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 D_0016954C[];

/* Retries the list at +0x6C until the helpers report nothing left to do; returns the first error */
s32 func_01EC7018(void *arg0) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    u8 *s0;
    s32 t6;
    s32 r;
    s32 e;
    s32 v;
    s32 res;

    s0 = (u8 *)arg0 + 0x6C;
    sp8 = 0;
    sp0 = 0;
    spC = 0;
    func_01EA71F0(s0, &sp0);
    if (sp0 == 0) {
        goto zero;
    }
    t6 = *(s32 *)arg0;
    if (t6 == 1) {
        sp4 = t6;
        func_01EA73A8(s0, &sp4);
        if (sp4 != 0) {
            r = func_01EA70F8(s0, 1, D_0016954C[0]);
            if (r != 0) {
                res = r;
                goto out;
            }
            func_01EA71F0(s0, &sp0);
        }
    }
    do {
        v = func_01EA72C8(s0, &sp8);
        if (v != 0) {
            goto fail;
        }
        spC = 0;
        e = func_01EC77C0(arg0, sp8, sp0, &spC);
        if (e != 0) {
            res = e;
            goto out;
        }
        if (spC != 0) {
            func_01EAB270((u8 *)arg0 + 0x20);
        }
        v = func_01EA6D70(s0, spC);
        if (v != 0) {
            goto fail;
        }
        func_01EA71F0(s0, &sp0);
    } while (sp0 != 0 && spC != 0);
zero:
    res = 0;
out:
    return res;
fail:
    res = v;
    goto out;
}
