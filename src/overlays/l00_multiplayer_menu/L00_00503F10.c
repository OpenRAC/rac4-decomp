/* cflags: @ee29 -O2 -G8 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C8110). */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} Type2;
typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} Type3;
typedef struct {
    s32 length;
    u8 *data;
} Type4;
typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    Type4 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Type3 *s3;
    u8 pad58[0x58];
    Type2 *session;
    u8 padB4[0x58];
    s32 client_version;
} Type5;

/* OpenSSL ssl3_send_client_key_exchange-like (RSA and DH branches) */
typedef struct { s32 type; u8 pad4[8]; void *rsa; } Type6;
typedef struct { u8 pad0[0x20]; void *f20; void *f24; void *f28; void *f2C; void *f30; u8 pad34[0xC]; void *f40; } Type7;
typedef struct { u8 pad0[0x10]; s32 master_key_length; u8 master_key[0x7C]; Type7 *cert; } Type8;
typedef struct { u8 pad0[0xC]; s32 (*generate_master_secret)(void *, u8 *, u8 *, s32); } Type9;
typedef struct { u8 pad0[0x54]; Type9 *enc; } Type10;
typedef struct { u8 pad0[0x10]; unsigned long algorithms; unsigned long algorithm2; } Type11;
typedef struct { u8 pad0[0x15C]; Type11 *cipher; } Type12;
typedef struct { s32 length; u8 *data; s32 max; } Type13;
typedef struct {
    s32 version;
    u8 pad4[4];
    Type10 *method;
    u8 pad0C[0x1C];
    s32 new_session;
    u8 pad2C[4];
    s32 state;
    u8 pad34[8];
    Type13 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Type12 *s3;
    u8 pad58[0x58];
    Type8 *session;
    u8 padB4[0x4C];
    unsigned long options;
    u8 pad108[4];
    s32 client_version;
} Type14;

extern void func_L00_00505D50(void *, s32, s32);
extern s32 func_L00_00505F80(Type5 *, s32);
extern void *func_L00_004F7BE0(void *);
extern s32 func_L00_00520E90(void);
extern void func_L00_00520DC8(s32, u8 *, s32);
extern s32 func_L00_005266A0(s32, u8 *, u8 *, void *, s32);
extern void *func_L00_005193E0(void *);
extern s32 func_L00_005192C0(void *);
extern s32 func_L00_00519178(void *, s32, u8 **, s32 *);
extern s32 func_L00_00519320(u8 *, s32 *, s32, u8 *, s32, void *);
extern void func_L00_00519050(void *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_0011A518(u8 *, s32, s32);
extern void *func_0011A370(void *, const void *, u32);

s32 func_L00_00503F10(Type14 *s) {
    u8 *p;
    u8 *d;
    u8 *q;
    u8 *a;
    s32 b;
    s32 n;
    unsigned long l;
    s32 max;
    unsigned long l2;
    void *dh_srvr;
    void *dh_clnt = 0;
    void *rsa;
    Type6 *pkey;
    u8 tmp_buf[0x30];

    if (s->state == 0x1180) {
        l = s->s3->cipher->algorithms;
        l2 = s->s3->cipher->algorithm2;
        d = s->init_buf->data;
        max = s->init_buf->max;
        p = d + 4;
        if (l & 1) {
            if ((l & 0x100000) && (s32)(l2 & 0xFF00) == 0x400 && s->session->cert->f28 != 0) {
                rsa = s->session->cert->f28;
            } else if ((l & 0x100000) && s->session->cert->f24 != 0) {
                rsa = s->session->cert->f24;
            } else if (!(l & 0x100000) && s->session->cert->f20 != 0) {
                rsa = s->session->cert->f20;
            } else {
                pkey = (Type6 *)func_L00_004F7BE0(s->session->cert->f40);
                if (pkey == 0 || pkey->type != 6 || pkey->rsa == 0) {
                    func_L00_004F84C8(0x14, 0x99, 0x9D, 0, 0);
                    goto err;
                }
                rsa = pkey->rsa;
            }
            q = p;
            tmp_buf[0] = s->client_version >> 8;
            tmp_buf[1] = s->client_version;
            func_L00_00520DC8(func_L00_00520E90(), &tmp_buf[2], 0x2E);
            s->session->master_key_length = 0x30;
            if (s->version > 0x300) {
                p += 2;
            }
            n = func_L00_005266A0(0x30, tmp_buf, p, rsa, 1);
            if (s->options & 0x8000000) {
                p[1]++;
            }
            if (s->options & 0x10000000) {
                tmp_buf[0] = 0x70;
            }
            if (n <= 0) {
                func_L00_004F84C8(0x14, 0x99, 0x77, 0, 0);
                goto err;
            }
            if (s->version > 0x300) {
                q[0] = n >> 8;
                q[1] = n;
                n += 2;
            }
            s->session->master_key_length = s->method->enc->generate_master_secret(s, s->session->master_key, tmp_buf, sizeof(tmp_buf));
            if (s->session->master_key_length == 0) {
                goto err;
            }
            func_0011A518(tmp_buf, 0, 0x30);
        } else if (l & 0x16) {
            if ((l & 0x100000) && s->session->cert->f30 != 0) {
                dh_srvr = s->session->cert->f30;
            } else if (!(l & 0x100000) && s->session->cert->f2C != 0) {
                dh_srvr = s->session->cert->f2C;
            } else {
                func_L00_00505D50(s, 2, 0x28);
                func_L00_004F84C8(0x14, 0x99, 0xEE, 0, 0);
                goto err;
            }
            dh_clnt = func_L00_005193E0(dh_srvr);
            if (dh_clnt == 0) {
                func_L00_004F84C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            if (func_L00_005192C0(dh_clnt) == 0) {
                func_L00_004F84C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            func_L00_00519178(dh_srvr, 3, &a, &b);
            if (func_L00_00519320(p, &n, max - (p - d), a, b, dh_clnt) <= 0) {
                func_L00_004F84C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            s->session->master_key_length = s->method->enc->generate_master_secret(s, s->session->master_key, p, n);
            if (s->session->master_key_length == 0) {
                goto err;
            }
            func_0011A518(p, 0, n);
            func_L00_00519178(dh_clnt, 3, &a, &n);
            p[0] = n >> 8;
            p[1] = n;
            func_0011A370(p + 2, a, n);
            n += 2;
            func_L00_00519050(dh_clnt);
        } else {
            func_L00_00505D50(s, 2, 0x28);
            func_L00_004F84C8(0x14, 0x99, 0x9D, 0, 0);
            goto err;
        }
        *(d++) = 0x10;
        d[0] = n >> 16;
        d[1] = n >> 8;
        d[2] = n;
        s->state = 0x1181;
        s->init_off = 0;
        s->init_num = n + 4;
    }
    return func_L00_00505F80((Type5 *)s, 0x16);
err:
    if (dh_clnt != 0) {
        func_L00_00519050(dh_clnt);
    }
    return -1;
}
