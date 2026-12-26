/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C3F68 (src/levels/39_multiplayer_menu/L39_004C3E28.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

typedef struct S_004C3E28 S_004C3E28;

typedef struct {
    char _p0[0x30];
    s64 (*f30)(S_004C3E28 *, s32, s64, s32);
} V_004C3E28;

struct S_004C3E28 {
    char _p0[0x8];
    V_004C3E28 *f8;
    char _pC[0x58 - 0xC];
    s32 f58;
    char _p5C[0xE0 - 0x5C];
    s32 fE0;
    char _pE4[0xFC - 0xE4];
    s32 fFC;
    s64 f100;
    char _p108[0x110 - 0x108];
    s32 f110;
    s32 f114;
    s64 f118;
    s64 f120;
};

/* OpenSSL's SSL_CTX_ctrl; its sibling SSL_ctrl is func_L39_004C3E28 above */
typedef struct S_004C3F68 S_004C3F68;
typedef struct {
    char _p0[0x34];
    s64 (*ctx_ctrl)(S_004C3F68 *, s32, s64, s32);
} V_004C3F68;
typedef struct {
    char _p0[0x30];
    s64 f30;
} H_004C3F68;
struct S_004C3F68 {
    V_004C3F68 *method;
    char _p4[0x8 - 0x4];
    s64 options;
    char _p10[0x1C - 0x10];
    H_004C3F68 *f1C;
    s64 f20;
    char _p28[0x30 - 0x28];
    s32 f30;
    char _p34[0x4C - 0x34];
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    char _p7C[0xA4 - 0x7C];
    s32 read_ahead;
    char _pA8[0xE8 - 0xA8];
    s64 fE8;
    s64 fF0;
    char _pF8[0x114 - 0xF8];
    s32 f114;
    s32 f118;
};

/* Handles context control commands: read-ahead, options, limits, session cache size and mode,
   and the session statistics counters. Passes the rest to the method. */
s64 SSL_CTX_ctrl(S_004C3F68 *ctx, s32 cmd, s64 larg, s32 parg) {
    s64 ret;

    switch (cmd) {
    case 0x28:
        return ctx->read_ahead;
    case 0x29:
        ret = ctx->read_ahead;
        ctx->read_ahead = larg;
        return ret;
    case 0x2E:
        ret = 0;
        if (parg == 100 || parg == 101) {
            ctx->fE8 = larg;
            ret = 1;
        }
        if (parg == 102 || parg == 100) {
            ctx->fF0 = larg;
            ret = 1;
        }
        return ret;
    case 0x2F:
        ret = 0x19000;
        if (parg == 101) {
            if (ctx->fE8 != 0) {
                ret = ctx->fE8;
            }
        } else if (parg == 102) {
            if (ctx->fF0 != 0) {
                ret = ctx->fF0;
            }
        } else {
            ret = 0;
        }
        return ret;
    case 0x2A:
        ret = ctx->f20;
        ctx->f20 = larg;
        return ret;
    case 0x2B:
        return ctx->f20;
    case 0x2C:
        ret = ctx->f30;
        ctx->f30 = larg;
        return ret;
    case 0x2D:
        return ctx->f30;
    case 0x14:
        return ctx->f1C->f30;
    case 0x15:
        return ctx->f4C;
    case 0x16:
        return ctx->f54;
    case 0x17:
        return ctx->f50;
    case 0x18:
        return ctx->f58;
    case 0x19:
        return ctx->f60;
    case 0x1A:
        return ctx->f5C;
    case 0x1B:
        return ctx->f70;
    case 0x1C:
        return ctx->f74;
    case 0x1D:
        return ctx->f64;
    case 0x1E:
        return ctx->f68;
    case 0x1F:
        return ctx->f6C;
    case 0x20:
        return ctx->options |= larg;
    case 0x33:
        return ctx->f114;
    case 0x32:
        ret = ctx->f114;
        ctx->f114 = larg;
        return ret;
    case 0x36:
        return ctx->f118;
    case 0x35:
        ret = ctx->f118;
        ctx->f118 = larg;
        return ret;
    case 0x37:
        return ctx->f78;
    default:
        return ctx->method->ctx_ctrl(ctx, cmd, larg, parg);
    }
}
