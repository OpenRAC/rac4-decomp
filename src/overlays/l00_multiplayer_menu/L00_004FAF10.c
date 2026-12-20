/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BF110 (src/levels/39_multiplayer_menu/L39_004BEF58.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 func_L00_004FAF10();

typedef struct S_004BF110_ctx {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x7C - 0x50];
    void (*info_callback)();
} S_004BF110_ctx;

typedef struct S_004BF110 {
    u8 pad0[0x4];
    s32 type;
    u8 pad8[0x10 - 0x8];
    void *wbio;
    u8 pad14[0x1C - 0x14];
    s32 in_handshake;
    u8 pad20[0x24 - 0x20];
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    void *init_buf;
    s32 init_num;
    u8 pad44[0xB0 - 0x44];
    void *session;
    u8 padB4[0xC0 - 0xB4];
    void (*info_callback)();
    u8 padC4[0xDC - 0xC4];
    S_004BF110_ctx *ctx;
    s32 debug;
} S_004BF110;

extern s32 func_L00_00520E90(void);
extern void func_L00_00520E58(s32, s32);
extern void func_L00_00519EC8(void);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_00500CE0(S_004BF110 *);
extern void func_L00_004FF488(S_004BF110 *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_L00_00516F10(void);
extern s32 func_L00_00516FC0(void *, s32);
extern s32 func_L00_004FDFE0(S_004BF110 *);
extern s32 func_L00_004FE1A0(S_004BF110 *);
extern s32 func_L00_004FB1A0(S_004BF110 *);
extern s32 func_L00_004FB430(S_004BF110 *);
extern s32 func_L00_00516C48(void *, s32, s32, s32);

/* OpenSSL's ssl23_connect */
s32 func_L00_004FAF10(S_004BF110 *s) {
    void *buf;
    void (*cb)() = 0;
    s32 ret = -1;
    s32 new_state, state;

    func_L00_00520E58(func_L00_00520E90(), 2);
    func_L00_00519EC8();
    *func_0011A1A0() = 0;

    if (s->info_callback != 0) {
        cb = s->info_callback;
    } else if (s->ctx->info_callback != 0) {
        cb = s->ctx->info_callback;
    }

    if (!(func_L00_00500CE0(s) & 0x3000) || (func_L00_00500CE0(s) & 0x4000)) {
        func_L00_004FF488(s);
    }
    s->in_handshake++;

    for (;;) {
        state = s->state;

        switch (s->state) {
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            if (s->session != 0) {
                func_L00_004F84C8(0x14, 0x75, 0xDD, 0, 0);
                ret = -1;
                goto end;
            }
            s->server = 0;
            if (cb != 0) {
                cb(s, 0x10, 1);
            }
            s->type = 0x1000;
            if (s->init_buf == 0) {
                if ((buf = func_L00_00516F10()) == 0) {
                    ret = -1;
                    goto end;
                }
                if (!func_L00_00516FC0(buf, 0x800)) {
                    ret = -1;
                    goto end;
                }
                s->init_buf = buf;
            }
            if (!func_L00_004FDFE0(s)) {
                ret = -1;
                goto end;
            }
            if (!func_L00_004FE1A0(s)) {
                ret = -1;
                goto end;
            }
            s->state = 0x1210;
            s->ctx->sess_connect++;
            s->init_num = 0;
            break;

        case 0x1210:
        case 0x1211:
            s->shutdown = 0;
            ret = func_L00_004FB1A0(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x1220;
            s->init_num = 0;
            break;

        case 0x1220:
        case 0x1221:
            ret = func_L00_004FB430(s);
            if (ret >= 0) {
                cb = 0;
            }
            goto end;

        default:
            func_L00_004F84C8(0x14, 0x75, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (s->debug) {
            func_L00_00516C48(s->wbio, 0xB, 0, 0);
        }

        if (cb != 0 && s->state != state) {
            new_state = s->state;
            s->state = state;
            cb(s, 0x1001, 1);
            s->state = new_state;
        }
    }
end:
    s->in_handshake--;
    if (cb != 0) {
        cb(s, 0x1002, ret);
    }
    return ret;
}
