/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004E2A98. */
#include "common.h"

extern s32 func_L00_00537F68(void *);
extern void func_0011A518(void *, s32, s32);
extern s32 func_L00_005386D0(void *, u8 *);

typedef struct S {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u8 p[0x28];
    u8 pub[0x14];
} S;

typedef struct C {
    u8 pad0[8];
    S *dh;
} C;

s32 func_L00_0051ED98(C *ctx, s32 cmd, u8 *buf, s32 *outlen) {
    S *dh;
    s32 len;
    s32 pad;
    s32 size;

    if (cmd != 8) {
        return 2;
    }
    dh = ctx->dh;
    if (!(dh->flags & 2)) {
        return 3;
    }
    size = (func_L00_00537F68(dh->p) + 7) / 8;
    len = (func_L00_00537F68(dh->pub) + 7) / 8;
    pad = size - len;
    if (buf != 0) {
        if (pad != 0) {
            func_0011A518(buf, 0, pad);
        }
        *outlen = func_L00_005386D0(dh->pub, buf + pad) + pad;
    } else {
        *outlen = len + pad;
    }
    return 0;
}
