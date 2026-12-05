/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct { u8 f0; u8 f1; u16 f2; s32 _p4[3]; } Hdr;
extern s32 func_01EA6D70(void *arg0, s32 arg1);
extern s32 func_01EA70F8(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01EA71F0(void *arg0, s32 *arg1);
extern s32 func_01EA72C8(void *arg0, s32 *arg1);
extern s32 func_01EA73A8(u32 *arg0, s32 *arg1);
extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EC5A10(void *, void *, u8, u8 *, u16);
extern s32 D_0016954C[];

// Walks the records behind arg1 + 0x54 for the object arg0 and returns 0, or the first nonzero status.
s32 func_01EC5888(s32 *arg0, u8 *arg1) {
    Hdr h;
    s32 sp10;
    u32 sp14;
    u8 *sp18;
    s32 r;
    s32 a;
    s32 b;
    s32 c;
    u32 s0;
    s32 s4;
    s32 mask;
    u8 *s3;

    sp14 = 0;
    sp18 = 0;
    if (arg0[0] != *(s32 *)(arg1 + 8)) {
        return 2;
    }
    s3 = arg1 + 0x54;
    func_01EA73A8((u32 *)s3, &sp10);
    if (sp10 != 0) {
        r = func_01EA70F8((s32)s3, 1, D_0016954C[0]);
        if (r != 0) {
            return r;
        }
    }
    func_01EA71F0(s3, (s32 *)&sp14);
    if (sp14 < 3) {
        return 0;
    }
    s4 = arg0[2];
    mask = -0x80;
    do {
        a = func_01EA72C8(s3, (s32 *)&sp18);
        if (a != 0) {
            return a;
        }
        h.f0 = *sp18;
        func_01EA9850(sp18 + 1, &h.f2);
        s0 = h.f2 + 3;
        if (h.f2 != 0) {
            if (h.f0 & mask) {
                s0 = h.f2 + 7;
            }
        }
        if (sp14 < s0) {
            goto zero;
        }
        sp18 = sp18 + 3;
        b = func_01EC5A10(arg0, arg1, h.f0, sp18, h.f2);
        if (b != 0) {
            return b;
        }
        c = func_01EA6D70(s3, (s32)s0);
        if (c != 0) {
            return c;
        }
        func_01EA71F0(s3, (s32 *)&sp14);
        if (sp14 < 3) {
            return 0;
        }
    } while (s4 == arg0[2]);
zero:
    return 0;
}
