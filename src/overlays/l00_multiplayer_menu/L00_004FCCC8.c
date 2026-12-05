/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C0EC8). */
typedef struct Type2 {
    s32 length;
    u8 *data;
} Type2;
typedef struct Type3 {
    u8 _00[0x90];
    s32 conn_id_length;
    u8 conn_id[16];
} Type3;
typedef struct Type4 {
    u8 _00[0x30];
    s32 state;
    u8 _34[0x3C - 0x34];
    Type2 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _48[0x50 - 0x48];
    Type3 *s2;
} Type4;
typedef struct Type5 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} Type5;
typedef struct Type6 {
    s32 pad0;
    u8 *buf;
} Type6;
typedef struct Type7 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type6 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    Type5 *p;
} Type7;

typedef struct Type8 {
    void *x509;
    void *pkey;
} Type8;
typedef struct Type9 {
    s32 pad0;
    u8 *key;
} Type9;
typedef struct Type10 {
    u8 pad0[0x90];
    Type9 *sess_cert;
} Type10;
typedef struct Type11 {
    u8 pad0[0xA4];
    s32 key_len;
    u8 key[1];
} Type11;
typedef struct Type12 {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 pad88[0xDC - 0x88];
    s32 (*client_cert_cb)(void *, void **, void **);
    u8 pade0[0x100 - 0xE0];
    void *md;
} Type12;
typedef struct Type13 {
    s32 pad0;
    u8 *data;
} Type13;
typedef struct Type14 {
    u8 pad0[0x18];
    s32 rwstate;
    u8 pad1C[0x30 - 0x1C];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type13 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type11 *s2;
    u8 pad54[0x84 - 0x54];
    Type9 *cert;
    u8 pad88[0xB0 - 0x88];
    Type10 *session;
    u8 padB4[0xC4 - 0xB4];
    void (*msg_cb)(void *, s32, s32, void *);
    void *msg_arg;
    u8 padCC[0xDC - 0xCC];
    Type12 *ctx;
    u8 padE0[0x128 - 0xE0];
    void *sign_ctx;
} Type14;

struct Type7;
extern s32 func_L00_005010B0(struct Type7 *, u8 *, s32);
extern s32 func_L00_00501D70(struct Type7 *, s32, s32);
extern void func_L00_00501F00(struct Type7 *, s32);
extern s32 func_L00_00500D48(Type14 *, void *);
extern s32 func_L00_00500E00(Type14 *, void *);
extern void func_L00_004F79A0(void *);
extern void func_L00_004F8220(void *);
extern s32 func_L00_00519490(void *, void *);
extern void func_L00_00519578(void *, void *, s32);
extern s32 func_L00_004F7A30(void *, u8 **);
extern s32 func_L00_0051D120(void *, u8 *, u32 *, void *);

s32 func_L00_004FCCC8(Type14 *s) {
    u8 *buf = s->init_buf->data;
    u8 *cert_ch = buf + 2;
    s32 cert_ch_len = 0;
    s32 i;
    s32 no_cert = 0;
    void (*cb)(void *, s32, s32, void *) = 0;
    void *cb_arg = 0;
    u8 *p;
    u8 *d;
    u32 n;
    void *x509;
    void *pkey;

    if (s->state == 0x1050) {
        i = func_L00_005010B0((struct Type7 *)s, buf + s->init_num, 0x21 - s->init_num);
        if (i < 0x11 - s->init_num) {
            return func_L00_00501D70((struct Type7 *)s, 0x64, i);
        }
        if (buf[1] != 1) {
            func_L00_00501F00((struct Type7 *)s, 6);
            func_L00_004F84C8(0x14, 0x64, 0x66, 0, 0);
            return -1;
        }
        cert_ch_len = i - 1;
        if (s->cert == 0 || ((Type8 *)s->cert->key)->x509 == 0 || ((Type8 *)s->cert->key)->pkey == 0) {
            s->state = 0x1090;
        } else {
            s->state = 0x1052;
        }
    }

    if (s->state == 0x1090) {
        i = 0;
        x509 = 0;
        pkey = 0;
        if (s->ctx->client_cert_cb != 0) {
            i = s->ctx->client_cert_cb(s, &x509, &pkey);
        }
        if (i < 0) {
            s->rwstate = 4;
            return -1;
        }
        s->rwstate = 1;
        if (i == 1 && pkey != 0 && x509 != 0) {
            s->state = 0x1052;
            if (!func_L00_00500D48(s, x509) || !func_L00_00500E00(s, pkey)) {
                i = 0;
            }
            func_L00_004F79A0(x509);
            func_L00_004F8220(pkey);
        } else if (i == 1) {
            if (x509 != 0) {
                func_L00_004F79A0(x509);
            }
            if (pkey != 0) {
                func_L00_004F8220(pkey);
            }
            func_L00_004F84C8(0x14, 0x64, 0x6A, 0, 0);
            i = 0;
        }
        if (i == 0) {
            p = buf;
            s->state = 0x1051;
            *(p++) = 0;
            p[0] = 0;
            p[1] = 2;
            p += 2;
            s->init_num = 3;
            s->init_off = 0;
            no_cert = 1;
        }
    }

    if (s->state == 0x1051) {
        i = func_L00_00501E20((Type4 *)s);
        if (no_cert == 1) {
            if (s->msg_cb != 0) {
                cb = s->msg_cb;
                cb_arg = s->msg_arg;
            } else if (s->ctx->cb != 0) {
                cb = s->ctx->cb;
                cb_arg = s->ctx->arg;
            }
            if (cb != 0) {
                cb(s, 0x4008, 2, cb_arg);
            }
        }
        return i;
    }

    if (s->state == 0x1052) {
        if (func_L00_00519490(s->sign_ctx, s->ctx->md) == 0) {
            return -1;
        }
        func_L00_00519578(s->sign_ctx, s->s2->key, s->s2->key_len);
        func_L00_00519578(s->sign_ctx, cert_ch, cert_ch_len);
        p = buf;
        n = func_L00_004F7A30(((Type8 *)s->session->sess_cert->key)->x509, &p);
        func_L00_00519578(s->sign_ctx, buf, n);
        p = buf;
        d = p + 6;
        *(p++) = 8;
        *(p++) = 1;
        n = func_L00_004F7A30(((Type8 *)s->cert->key)->x509, &d);
        p[0] = (n >> 8) & 0xff;
        p[1] = n & 0xff;
        p += 2;
        if (func_L00_0051D120(s->sign_ctx, d, &n, ((Type8 *)s->cert->key)->pkey) <= 0) {
            goto fail;
        }
        p[0] = (n >> 8) & 0xff;
        p[1] = n & 0xff;
        p += 2;
        d += n;
        s->init_num = d - buf;
        s->init_off = 0;
        s->state = 0x1053;
    }
    return func_L00_00501E20((Type4 *)s);
fail:
    return -1;
}
