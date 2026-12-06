/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FE728). */
typedef struct Type2 {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} Type2;

typedef struct Type3 {
    s32 tos;
    Type2 bn[1];
} Type3;

typedef struct Type4 {
    s32 f0;
    s32 f4;
    s32 f8;
    Type2 rr;
} Type4;

extern s32 func_L00_00537F68(Type2 *);
extern s32 func_L00_00538508(Type2 *, unsigned long);
extern Type4 *func_L00_00538D50(void);
extern s32 func_L00_0053B9C0(Type4 *, Type2 *, Type3 *);
extern void func_L00_00538180(Type2 *);
extern s32 func_L00_00538770(Type2 *, Type2 *);
extern s32 func_L00_00537CE8(Type2 *, Type2 *, Type2 *, Type3 *);
extern s32 func_L00_005470C8(Type2 *, Type2 *, Type2 *, Type4 *, Type3 *);
extern Type2 *func_L00_00546E60(void);
extern s32 func_L00_00547068(Type2 *, s32);
extern s32 func_L00_005472D0(Type2 *, Type2 *, Type4 *, Type3 *);
extern void func_L00_00547500(Type4 *);
extern void func_L00_00537FB0(Type2 *);

/* from OpenSSL 0.9.x crypto/bn/bn_exp2.c, BN_mod_exp2_mont */
s32 func_L00_0053A538(Type2 *rr, Type2 *a1, Type2 *p1, Type2 *a2, Type2 *p2, Type2 *m, Type3 *ctx, Type4 *in_mont) {
    s32 i, j, k, bits, bits1, bits2, ret = 0, wstart, wend, window, xvalue, yvalue;
    s32 start = 1, ts = 0, x, y, size;
    Type2 *d, *aa1, *aa2, *r;
    Type2 val[4][4];
    Type4 *mont = 0;

    if (!(m->d[0] & 1)) {
        return 0;
    }
    d = &ctx->bn[ctx->tos++];
    r = &ctx->bn[ctx->tos++];
    bits1 = func_L00_00537F68(p1);
    bits2 = func_L00_00537F68(p2);
    if (bits1 == 0 && bits2 == 0) {
        func_L00_00538508(r, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? bits1 : bits2;

    if (in_mont != 0) {
        mont = in_mont;
    } else {
        if ((mont = func_L00_00538D50()) == 0) goto err;
        if (!func_L00_0053B9C0(mont, m, ctx)) goto err;
    }

    func_L00_00538180(&val[0][0]);
    func_L00_00538180(&val[1][1]);
    func_L00_00538180(&val[0][1]);
    func_L00_00538180(&val[1][0]);
    ts = 1;
    if (func_L00_00538770(a1, m) >= 0) {
        func_L00_00537CE8(&val[1][0], a1, m, ctx);
        aa1 = &val[1][0];
    } else {
        aa1 = a1;
    }
    if (func_L00_00538770(a2, m) >= 0) {
        func_L00_00537CE8(&val[0][1], a2, m, ctx);
        aa2 = &val[0][1];
    } else {
        aa2 = a2;
    }
    if (!func_L00_005470C8(&val[1][0], aa1, &mont->rr, mont, ctx)) goto err;
    if (!func_L00_005470C8(&val[0][1], aa2, &mont->rr, mont, ctx)) goto err;
    if (!func_L00_005470C8(&val[1][1], &val[1][0], &val[0][1], mont, ctx)) goto err;

    size = 4;
    for (x = 0; x < size; x++) {
        if (x >= 2) {
            func_L00_00538180(&val[x][0]);
            func_L00_00538180(&val[x][1]);
            if (!func_L00_005470C8(&val[x][0], &val[1][0], &val[x - 1][0], mont, ctx)) goto err;
            if (!func_L00_005470C8(&val[x][1], &val[1][0], &val[x - 1][1], mont, ctx)) goto err;
        }
        for (y = 2; y < size; y++) {
            func_L00_00538180(&val[x][y]);
            if (!func_L00_005470C8(&val[x][y], &val[x][y - 1], &val[0][1], mont, ctx)) goto err;
        }
    }
    ts = size;

    start = 1;
    wstart = bits - 1;
    wend = 0;
    if (!func_L00_005470C8(r, func_L00_00546E60(), &mont->rr, mont, ctx)) goto err;

    for (;;) {
        xvalue = func_L00_00547068(p1, wstart);
        yvalue = func_L00_00547068(p2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!func_L00_005470C8(r, r, r, mont, ctx)) goto err;
            }
            wstart--;
            if (wstart < 0) break;
            continue;
        }

        j = wstart;
        wend = 0;
        for (i = 1; i < 2; i++) {
            if (wstart - i < 0) break;
            xvalue += xvalue;
            xvalue |= func_L00_00547068(p1, wstart - i);
            yvalue += yvalue;
            yvalue |= func_L00_00547068(p2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!func_L00_005470C8(r, r, r, mont, ctx)) goto err;
            }
        }

        if (xvalue || yvalue) {
            if (!func_L00_005470C8(r, r, &val[xvalue][yvalue], mont, ctx)) goto err;
        }

        wstart -= i;
        start = 0;
        if (wstart < 0) break;
    }
    func_L00_005472D0(rr, r, mont, ctx);
    ret = 1;
err:
    if (in_mont == 0 && mont != 0) func_L00_00547500(mont);
    ctx->tos -= 2;
    for (i = 0; i < ts; i++) {
        for (j = 0; j < ts; j++) {
            func_L00_00537FB0(&val[i][j]);
        }
    }
    return ret;
}
