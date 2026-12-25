/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004C9E08 */

typedef struct {
    u8 pad0[8];
    s32 (*f8)(void *);
    u8 padC[4];
    s32 (*f10)(void *, s32);
    s32 (*f14)(void *, s32, s32, u8 *, s32, u8 *);
    u8 pad18[8];
    u8 f20[0x14];
    s32 f34;
    u8 f38[0x14];
    s32 f4C;
} Type1;

typedef struct {
    u8 pad0[0x54];
    Type1 *f54;
} Type2;

typedef struct {
    unsigned long f0;
    u8 pad8[0xF0];
    s32 fF8;
    s32 fFC;
    u8 pad100[0x28];
    u8 f128[4];
    u8 pad12C[0x30];
    s32 f15C;
    u8 pad160[0x28];
    s32 f188;
} Type3;

typedef struct {
    u8 pad0[0xAC];
    s32 fAC;
} Type4;

typedef struct {
    u8 pad0[0x7C];
    void (*f7C)(void *, s32, s32);
} Type5;

typedef struct {
    u8 pad0[8];
    Type2 *f8;
    u8 padC[0x24];
    s32 f30;
    u8 pad34[0x20];
    Type3 *f54;
    u8 pad58[0x58];
    Type4 *fB0;
    u8 padB4[0xC];
    void (*fC0)(void *, s32, s32);
    u8 padC4[0x18];
    Type5 *fDC;
} Type6;

/* Notifies the state callback, updates the connection state, and computes the handshake result. */
s32 func_L00_00505C08(void *arg)
{
    Type6 *ctx = arg;
    s32 saved = ctx->f30;
    s32 mode;
    s32 state;
    void (*callback)(void *, s32, s32);
    u8 *label;
    s32 length;

    if (saved & 0x2000) {
        mode = 0x21;
        state = 0x11A0;
    } else {
        mode = 0x11;
        state = 0x11C0;
    }
    callback = 0;
    if (ctx->fC0 != 0) {
        callback = ctx->fC0;
    } else if (ctx->fDC->f7C != 0) {
        callback = ctx->fDC->f7C;
    }
    if (callback != 0) {
        ctx->f30 = state;
        callback(ctx, 0x1001, 1);
        ctx->f30 = saved;
    }
    if (ctx->f54->f188 == 0) {
        ctx->fB0->fAC = ctx->f54->f15C;
        if (!ctx->f8->f54->f8(ctx)) {
            return 0;
        }
    }
    if (!ctx->f8->f54->f10(ctx, mode)) {
        return 0;
    }
    if ((ctx->f30 & 0x1000) || (ctx->f54->f0 & 0x10)) {
        label = ctx->f8->f54->f38;
        length = ctx->f8->f54->f4C;
    } else {
        label = ctx->f8->f54->f20;
        length = ctx->f8->f54->f34;
    }
    return ctx->f8->f54->f14(ctx, ctx->f54->fF8, ctx->f54->fFC, label, length, ctx->f54->f128) != 0;
}
