/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C1660). */
typedef struct Type2 {
    void *x509;
    void *pkey;
} Type2;
typedef struct Type3 {
    u8 pad0[4];
    Type2 *peer_key;
    u8 pad8[0x40 - 0x8];
    Type2 peer_pkeys[1];
} Type3;
typedef struct Type4 {
    u8 pad0[0x90];
    void *sess_cert;
} Type4;
typedef struct Type5 {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
} Type5;
typedef struct Type6 {
    s32 type;
} Type6;
typedef struct Type7 {
    u8 pad0[0xB0];
    Type4 *session;
    s32 verify_mode;
    u8 padB8[0xC4 - 0xB8];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 padCC[0xDC - 0xCC];
    Type5 *ctx;
} Type7;

extern void *func_L00_004F7A78(void *, u8 **, long);
extern void *func_L00_00508028(void *);
extern s32 func_L00_005081E0(void *, void *);
extern s32 func_L00_004FF3D8(Type7 *, void *);
extern Type3 *func_L00_004FF228(void);
extern void func_L00_004FF298(void *);
extern Type6 *func_L00_004F7BE0(void *);
extern s32 func_L00_004FF3C8(Type3 *, s32);
extern void func_L00_00508338(void *);
extern void func_L00_004F79A0(void *);

s32 func_L00_004FD460(Type7 *s, s32 a1, s32 len, u8 *data) {
    void (*cb)(void *, s32, s32, void *) = 0;
    void *cb_arg = 0;
    void *sk = 0;
    void *x509 = 0;
    Type6 *pkey;
    Type3 *sc;
    s32 ret = 0;
    s32 i;

    if (s->cb != 0) {
        cb = s->cb;
        cb_arg = s->arg;
    } else if (s->ctx->cb != 0) {
        cb = s->ctx->cb;
        cb_arg = s->ctx->arg;
    }

    x509 = func_L00_004F7A78(0, &data, len);
    if (x509 == 0) {
        if (cb != 0) {
            cb(s, 0x4004, 0, cb_arg);
        }
        func_L00_004F84C8(0x14, 0x7E, 0x80B, 0, 0);
        goto err;
    }

    sk = func_L00_00508028(0);
    if (sk == 0 || !func_L00_005081E0(sk, x509)) {
        if (cb != 0) {
            cb(s, 0x4004, 0, cb_arg);
        }
        func_L00_004F84C8(0x14, 0x7E, 0x21, 0, 0);
        goto err;
    }

    i = func_L00_004FF3D8(s, sk);
    if (s->verify_mode != 0 && i == 0) {
        if (cb != 0) {
            cb(s, 0x4004, 0, cb_arg);
        }
        func_L00_004F84C8(0x14, 0x7E, 0x86, 0, 0);
        goto err;
    }

    sc = func_L00_004FF228();
    if (sc == 0) {
        ret = -1;
        goto err;
    }
    if (s->session->sess_cert != 0) {
        func_L00_004FF298(s->session->sess_cert);
    }
    s->session->sess_cert = sc;

    sc->peer_pkeys[0].x509 = x509;
    sc->peer_key = &sc->peer_pkeys[0];

    pkey = func_L00_004F7BE0(x509);
    x509 = 0;
    if (pkey == 0) {
        if (cb != 0) {
            cb(s, 0x4004, 0, cb_arg);
        }
        func_L00_004F84C8(0x14, 0x7E, 0xED, 0, 0);
        goto err;
    }
    if (pkey->type != 6) {
        if (cb != 0) {
            cb(s, 0x4004, 0, cb_arg);
        }
        func_L00_004F84C8(0x14, 0x7E, 0xD2, 0, 0);
        goto err;
    }
    ret = func_L00_004FF3C8(sc, 1) != 0;

err:
    if (sk != 0) {
        func_L00_00508338(sk);
    }
    if (x509 != 0) {
        func_L00_004F79A0(x509);
    }
    return ret;
}
