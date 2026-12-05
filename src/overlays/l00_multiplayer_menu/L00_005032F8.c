/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C74F8). */
typedef struct Type2 {
    u8 pad0[0x20];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    struct {
        void *x509;
        void *privatekey;
    } peer_pkeys[3];
} Type2;

typedef struct Type3 {
    u8 pad0[0x90];
    Type2 *sess_cert;
} Type3;

typedef struct Type4 {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} Type4;

typedef struct Type5 {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x158 - 0x84];
    s32 message_type;
    Type4 *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
} Type5;

typedef struct Type6 {
    s32 length;
    u8 *data;
} Type6;

typedef struct Type7 {
    u8 pad0[0x104];
    void *md5;
    void *sha1;
    void *dss1;
} Type7;

typedef struct Type8 {
    u8 pad0[0x3C];
    Type6 *init_buf;
    u8 pad40[0x54 - 0x40];
    Type5 *s3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    Type7 *ctx;
    u8 padE0[0x120 - 0xE0];
    long max_cert_list;
    void *md_ctx;
} Type8;

typedef struct Type9 {
    s32 type;
    u8 pad4[8];
    void *rsa;
} Type9;

extern long func_L00_00527340(void *, s32, s32, s32, long, s32 *);
extern void func_L00_00526210(void *);
extern void func_L00_00519050(void *);
extern void *func_L00_004FF228(void);
extern void *func_L00_005262A8(void);
extern s32 func_L00_00526370(void *, s32, void *, s32);
extern void *func_L00_004F7BE0(void *);
extern void *func_L00_00519010(void);
extern s32 func_L00_00519140(void *, s32, void *, s32);
extern s32 func_L00_00507D70(s32 *);
extern s32 func_L00_00519490(void *, void *);
extern void func_L00_00519578(void *, void *, s32);
extern void func_L00_005195A8(void *, void *, s32 *);
extern s32 func_L00_005267D0(s32, u8 *, u8 *, void *, s32);
extern s32 func_0011A2DC(void *, void *, s32);
extern s32 func_L00_0051D278(void *, u8 *, s32, void *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_00505D50(void *, s32, s32);

s32 func_L00_005032F8(Type8 *s) {
    u8 md_buf[40];
    u8 *param, *p, *q;
    s32 al, i, j, param_len, ok, num;
    long n, alg, strength;
    Type9 *pkey = 0;
    void *rsa = 0;
    void *dh = 0;

    n = func_L00_00527340(s, 0x1140, 0x1141, -1, s->max_cert_list ? s->max_cert_list : 0x19000, &ok);
    if (!ok) {
        return (s32)n;
    }
    if (s->s3->message_type != 0xC) {
        s->s3->reuse_message = 1;
        return 1;
    }

    param = p = s->init_buf->data;

    if (((Type3 *)s->session)->sess_cert != 0) {
        if (((Type3 *)s->session)->sess_cert->rsa_a != 0) {
            func_L00_00526210(((Type3 *)s->session)->sess_cert->rsa_a);
            ((Type3 *)s->session)->sess_cert->rsa_a = 0;
        }
        if (((Type3 *)s->session)->sess_cert->rsa_b != 0) {
            func_L00_00526210(((Type3 *)s->session)->sess_cert->rsa_b);
            ((Type3 *)s->session)->sess_cert->rsa_b = 0;
        }
        if (((Type3 *)s->session)->sess_cert->rsa_c != 0) {
            func_L00_00526210(((Type3 *)s->session)->sess_cert->rsa_c);
            ((Type3 *)s->session)->sess_cert->rsa_c = 0;
        }
        if (((Type3 *)s->session)->sess_cert->dh_a != 0) {
            func_L00_00519050(((Type3 *)s->session)->sess_cert->dh_a);
            ((Type3 *)s->session)->sess_cert->dh_a = 0;
        }
        if (((Type3 *)s->session)->sess_cert->dh_b != 0) {
            func_L00_00519050(((Type3 *)s->session)->sess_cert->dh_b);
            ((Type3 *)s->session)->sess_cert->dh_b = 0;
        }
    } else {
        ((Type3 *)s->session)->sess_cert = func_L00_004FF228();
    }

    param_len = 0;
    alg = s->s3->new_cipher->algorithms;
    strength = s->s3->new_cipher->algo_strength;

    if (alg & 0x1) {
        rsa = func_L00_005262A8();
        if (rsa == 0) {
            func_L00_004F84C8(0x14, 0x8D, 0x21, 0, 0);
            goto err;
        }
        i = (p[0] << 8) | p[1];
        p += 2;
        param_len = i + 2;
        if (param_len > n) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x79, 0, 0);
            goto f_err;
        }
        if (!func_L00_00526370(rsa, 0x10, p, i)) {
            func_L00_004F84C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        p += i;
        i = (p[0] << 8) | p[1];
        p += 2;
        param_len += i + 2;
        if (param_len > n) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x78, 0, 0);
            goto f_err;
        }
        if (!func_L00_00526370(rsa, 0x11, p, i)) {
            func_L00_004F84C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        p += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = func_L00_004F7BE0(((Type3 *)s->session)->sess_cert->peer_pkeys[0].x509);
        } else {
            func_L00_004F84C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (alg & 0x100000) {
            if ((s32)(strength & 0xFF00) == 0x400) {
                ((Type3 *)s->session)->sess_cert->rsa_c = rsa;
            } else {
                ((Type3 *)s->session)->sess_cert->rsa_b = rsa;
            }
        } else {
            ((Type3 *)s->session)->sess_cert->rsa_a = rsa;
        }
        rsa = 0;
    } else if (alg & 0x10) {
        dh = func_L00_00519010();
        if (dh == 0) {
            func_L00_004F84C8(0x14, 0x8D, 0x805, 0, 0);
            goto err;
        }
        i = (p[0] << 8) | p[1];
        p += 2;
        param_len = i + 2;
        if (param_len > n) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x6E, 0, 0);
            goto f_err;
        }
        if (func_L00_00519140(dh, 1, p, i)) {
            func_L00_004F84C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        p += i;
        i = (p[0] << 8) | p[1];
        p += 2;
        param_len += i + 2;
        if (param_len > n) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x6C, 0, 0);
            goto f_err;
        }
        if (func_L00_00519140(dh, 2, p, i)) {
            func_L00_004F84C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        p += i;
        i = (p[0] << 8) | p[1];
        p += 2;
        param_len += i + 2;
        if (param_len > n) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x6D, 0, 0);
            goto f_err;
        }
        if (func_L00_00519140(dh, 3, p, i)) {
            func_L00_004F84C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        p += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = func_L00_004F7BE0(((Type3 *)s->session)->sess_cert->peer_pkeys[0].x509);
        }
        if (alg & 0x40) {
            pkey = func_L00_004F7BE0(((Type3 *)s->session)->sess_cert->peer_pkeys[2].x509);
        }
        if (alg & 0x100000) {
            ((Type3 *)s->session)->sess_cert->dh_b = dh;
        } else {
            ((Type3 *)s->session)->sess_cert->dh_a = dh;
        }
        dh = 0;
    } else if (alg & 0x6) {
        al = 0x2F;
        func_L00_004F84C8(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }
    if (alg & 0x80) {
        al = 0x28;
        func_L00_004F84C8(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }

    if (pkey != 0) {
        i = (p[0] << 8) | p[1];
        p += 2;
        n -= 2;
        j = func_L00_00507D70((s32 *)pkey);
        if (i != n || n > j || n <= 0) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x108, 0, 0);
            goto f_err;
        }
        if (pkey->type == 6) {
            j = 0;
            q = md_buf;
            for (num = 2; num > 0; num--) {
                if (!func_L00_00519490(s->md_ctx, num == 2 ? s->ctx->md5 : s->ctx->sha1)) {
                    al = 0x50;
                    goto f_err;
                }
                func_L00_00519578(s->md_ctx, s->s3->client_random, 0x20);
                func_L00_00519578(s->md_ctx, s->s3->server_random, 0x20);
                func_L00_00519578(s->md_ctx, param, param_len);
                func_L00_005195A8(s->md_ctx, q, &i);
                q += i;
                j += i;
            }
            i = func_L00_005267D0(n, p, p, pkey->rsa, 1);
            if (i <= 0) {
                al = 0x33;
                func_L00_004F84C8(0x14, 0x8D, 0x76, 0, 0);
                goto f_err;
            }
            if (j != i || func_0011A2DC(p, md_buf, i) != 0) {
                al = 0x33;
                func_L00_004F84C8(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else if (pkey->type == 0x74) {
            if (!func_L00_00519490(s->md_ctx, s->ctx->dss1)) {
                func_L00_004F84C8(0x14, 0x8D, 0x806, 0, 0);
                al = 0x50;
                goto f_err;
            }
            func_L00_00519578(s->md_ctx, s->s3->client_random, 0x20);
            func_L00_00519578(s->md_ctx, s->s3->server_random, 0x20);
            func_L00_00519578(s->md_ctx, param, param_len);
            if (func_L00_0051D278(s->md_ctx, p, n, pkey) <= 0) {
                al = 0x33;
                func_L00_004F84C8(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else {
            func_L00_004F84C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
    } else {
        if (!(alg & 0x100)) {
            func_L00_004F84C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (n != 0) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8D, 0x99, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    func_L00_00505D50(s, 2, al);
err:
    if (dh != 0) {
        func_L00_00519050(dh);
    }
    return -1;
}
