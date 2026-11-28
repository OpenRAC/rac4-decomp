/* Not matching yet: BYTES 153/336 (tools/try_func.py func_L00_00709AC8 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x1B - 0xC];
    u8 unk1B;
} Arg;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x60 - 0x38];
    s32 unk60;
    s32 pad64;
    s32 unk68;
} Glob;

extern s32 D_002233A4;
s32 D_00220A08 = 0;

extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern void *func_L00_00709A50(u32 arg0);
extern s32 func_L00_00709AB8(u8 *arg0);
extern s32 func_L00_007771D8(s32 a0, s32 a1);
extern s32 func_L00_0077CD30(s32 unused, s32 arg0, s32 arg1, u8 *arg2, s32 arg4);

s32 func_L00_00709AC8(u8 *arg0raw) {
    Arg *arg0 = (Arg *)arg0raw;
    Glob *g;
    s32 s4;
    s32 s3;
    s32 s0 = 0;
    s32 g68;
    s32 t0;
    u8 *p;
    u8 *q;
    u8 *r;
    u8 buf[0x1D0];

    g = (Glob *)D_002233A4;
    s3 = (s32)func_L00_00709A50(arg0->unk0);
    s4 = g->unk60;
    if (s3 == 0) {
        goto done;
    }
    if (arg0->unk4 == 0 && arg0->unk0 == D_00220A08) {
        p = buf + 1;
        buf[0] = func_L00_00709AB8((u8 *)s3);
        func_0011AFC8((char *)p, (char *)&arg0->unk1B, 0x3F);
        p[0x3E] = 0;
        s0 = func_L00_007771D8(s4, buf);
    } else {
        g68 = g->unk68;
        p = buf + 0x40;
        func_0011AFC8((char *)p, (char *)(g->unk34 + 4), 0xE);
        p[0xE] = 0;
        buf[0x4F] = func_L00_00709AB8((u8 *)s3);
        q = buf + 0x50;
        func_0011AFC8((char *)q, (char *)&arg0->unk1B, 0x17F);
        q[0x17F] = 0;
        t0 = func_0011AB04(q) + 0x11;
        r = buf + 0x40;
        if (arg0->unk4 == 1) {
            s0 = func_L00_0077CD30(g68, 1, arg0->unk8, r, t0);
        } else if (arg0->unk4 == 0) {
            s0 = func_L00_0077CD30(g68, 0, arg0->unk8, r, t0);
        } else {
            s0 = 0;
        }
    }
done:
    return s0;
}
