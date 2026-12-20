/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED228. */
#include "common.h"

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} AS;

typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} AC;

typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BN *p;
    BN *q;
    BN *g;
    BN *pub_key;
    BN *priv_key;
    BN *kinv;
    BN *r;
    s32 flags;
    void *method_mont_p;
} DSA;

extern void *func_L00_005381D8(void);
extern void func_L00_00538680(BN *);
extern s32 func_L00_005360B8(AC *, long *);
extern void *func_L00_00535300(AS **, u8 **, long);
extern BN *func_L00_00538590(u8 *, s32, BN *);
extern s32 func_L00_00536038(AC *);
extern void *func_L00_00539250(void);
extern s32 func_L00_0053B9C0(void *, BN *, void *);
extern BN *func_L00_00537D20(BN *, BN *, BN *, void *);
extern s32 func_L00_0053B900(BN *, BN *, BN *, BN *, void *);
extern s32 func_L00_0053A538(BN *, BN *, BN *, BN *, BN *, BN *, void *, void *);
extern s32 func_L00_00537CE8(BN *, BN *, BN *, void *);
extern s32 func_L00_00538770(BN *, BN *);
extern void func_L00_005367F8(void *);
extern void func_L00_00538038(BN *);
extern void func_L00_00538258(void *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

s32 func_L00_00529528(s32 type, u8 *dgst, s32 dgst_len, u8 *sigbuf, s32 siglen, DSA *dsa) {
    long length = siglen;
    AC c;
    void *ctx;
    BN u1, u2, r, t1;
    AS *bs = 0;
    void *mont;
    s32 ret = 0;

    ctx = func_L00_005381D8();
    if (ctx == 0) goto err;

    func_L00_00538680(&u1);
    func_L00_00538680(&u2);
    func_L00_00538680(&r);
    func_L00_00538680(&t1);

    c.p = sigbuf;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L00_005360B8(&c, &length)) { c.line = 57; goto err; }
    c.q = c.p;
    if (func_L00_00535300(&bs, &c.p, c.slen) == 0) { c.line = 58; goto err; }
    c.slen -= (c.p - c.q);
    if (func_L00_00538590(bs->data, bs->length, &r) == 0) goto err_bn;
    c.q = c.p;
    if (func_L00_00535300(&bs, &c.p, c.slen) == 0) { c.line = 61; goto err; }
    c.slen -= (c.p - c.q);
    if (func_L00_00538590(bs->data, bs->length, &u1) == 0) goto err_bn;
    if (!func_L00_00536038(&c)) goto err;

    if (dsa->method_mont_p == 0 && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = func_L00_00539250()) != 0)
            if (!func_L00_0053B9C0(dsa->method_mont_p, dsa->p, ctx)) goto err;
    }
    mont = dsa->method_mont_p;

    if (func_L00_00537D20(&u2, &u1, dsa->q, ctx) == 0) goto err_bn;
    if (func_L00_00538590(dgst, dgst_len, &u1) == 0) goto err_bn;
    if (!func_L00_0053B900(&u1, &u1, &u2, dsa->q, ctx)) goto err_bn;
    if (!func_L00_0053B900(&u2, &r, &u2, dsa->q, ctx)) goto err_bn;
    if (!func_L00_0053A538(&t1, dsa->g, &u1, dsa->pub_key, &u2, dsa->p, ctx, mont)) goto err_bn;
    if (!func_L00_00537CE8(&u1, &t1, dsa->q, ctx)) goto err_bn;
    ret = func_L00_00538770(&u1, &r) == 0;
    if (0) {
err:
        func_L00_004F84C8(10, 0x6C, c.error, 0, 0);
    }
    if (0) {
err_bn:
        func_L00_004F84C8(10, 0x6C, 0x803, 0, 0);
    }
    if (bs != 0) func_L00_005367F8(bs);
    func_L00_00538038(&r);
    func_L00_00538038(&u1);
    func_L00_00538038(&u2);
    func_L00_00538038(&t1);
    if (ctx != 0) func_L00_00538258(ctx);
    return ret;
}
