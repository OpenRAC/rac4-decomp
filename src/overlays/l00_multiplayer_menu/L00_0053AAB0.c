/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004FECA0 (src/levels/39_multiplayer_menu/L39_004FE1C8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 D_L39_0046EA54 __attribute__((section(".data")));

typedef struct S_004FE328 {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct S_004FE328 *);
} S_004FE328;

typedef struct E_004FE328 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} E_004FE328;

typedef struct S_004FE6B0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FE6B0;

typedef struct BN_004FE728 {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BN_004FE728;

typedef struct CTX_004FE728 {
    s32 tos;
    BN_004FE728 bn[1];
} CTX_004FE728;

typedef struct MONT_004FE728 {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 rr;
} MONT_004FE728;

extern s32 func_L00_00538508(BN_004FE728 *, unsigned long);

extern MONT_004FE728 *func_L00_00538D50(void);

extern s32 func_L00_0053B9C0(MONT_004FE728 *, BN_004FE728 *, CTX_004FE728 *);

extern s32 func_L00_00537CE8(BN_004FE728 *, BN_004FE728 *, BN_004FE728 *, CTX_004FE728 *);

extern void func_L00_00547500(MONT_004FE728 *);

typedef struct { s32 tos; BN_004FE728 bn[13]; s32 flags; } CTX_004FECA0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 RR;
    BN_004FE728 N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont_004FECA0;
extern BN_004FE728 *func_L00_005383D0(BN_004FE728 *, BN_004FE728 *);
extern s32 func_L00_00547998(BN_004FE728 *, unsigned char **, s32, CTX_004FECA0 *);
extern void func_L00_00538098(BN_004FE728 *, s32);
extern BN_004FE728 *func_L00_005382C8(BN_004FE728 *, s32);
extern void func_L00_00538F08(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void func_L00_00547CF0(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void func_L00_00547868(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *func_0011A370(void *, void *, s32);
extern void func_L00_00538128(BN_004FE728 *);

s32 func_L00_0053AAB0(BN_004FE728 *rr, BN_004FE728 *a, BN_004FE728 *p, BN_004FE728 *m, CTX_004FECA0 *ctx, Mont_004FECA0 *in_mont) {
    s32 ret = 0;
    unsigned char *s = 0;
    s32 tos;
    s32 ntab;
    BN_004FE728 *A, *B, *C, *D;
    BN_004FE728 *aa;
    Mont_004FECA0 *mont;
    unsigned long *val[16];
    unsigned long *Cd, *Dd, *Bd, *Nd, *RRd;
    unsigned long n0;
    s32 num, w, v, n, i, j;

    if (!(m->d[0] & 1)) {
        return 0;
    }
    tos = ctx->tos;
    if (a->top == 0 || (a->top == 1 && a->d[0] == 0)) {
        func_L00_00538508(rr, 0);
        return 1;
    }
    if (p->top == 0 || (p->top == 1 && p->d[0] == 0)) {
        func_L00_00538508(rr, 1);
        return 1;
    }
    if (p->top == 1 && p->d[0] == 1) {
        func_L00_005383D0(rr, a);
        return 1;
    }

    if (in_mont != 0) {
        mont = in_mont;
    } else {
        mont = (Mont_004FECA0 *)func_L00_00538D50();
        if (mont == 0) {
            goto err;
        }
        if (!func_L00_0053B9C0((MONT_004FE728 *)mont, m, (CTX_004FE728 *)ctx)) {
            goto err;
        }
    }

    func_L00_00547998(p, &s, 0, ctx);
    ctx->tos++;
    ntab = s[3];
    w = s[2];
    i = (w + 127) / w;
    s += 4;
    num = mont->N.top;
    if (a->top == num && a->d[num - 1] < m->d[num - 1]) {
        aa = a;
    } else if (a->top < num) {
        aa = &ctx->bn[ctx->tos++];
        aa->top = a->top;
        func_L00_00538098(aa, num);
        for (j = 0; j < a->top; j++) {
            aa->d[j] = a->d[j];
        }
    } else {
        aa = &ctx->bn[ctx->tos++];
        if (!func_L00_00537CE8(aa, a, m, (CTX_004FE728 *)ctx)) {
            goto err;
        }
        func_L00_00538098(aa, num);
    }

    j = ntab * num + (p->top * i + 5) / 4;
    A = &ctx->bn[ctx->tos++];
    B = &ctx->bn[ctx->tos++];
    C = &ctx->bn[ctx->tos++];
    D = &ctx->bn[ctx->tos++];
    if (rr->max < num) func_L00_005382C8(rr, num);
    if (B->max < num * 4) func_L00_005382C8(B, num * 4);
    if (C->max < num * 2) func_L00_005382C8(C, num * 2);
    if (A->max < j) func_L00_005382C8(A, j);
    if (D->max < num * 2) func_L00_005382C8(D, num * 2);

    n0 = mont->n0;
    Nd = mont->N.d;
    RRd = mont->RR.d;
    val[0] = A->d;
    Dd = D->d;
    Bd = B->d;
    Cd = C->d;
    func_L00_00538F08(Dd, aa->d, num, RRd, num);
    func_L00_00547CF0(val[0], Dd, Nd, num, n0);
    if (ntab >= 2) {
        func_L00_00547868(Dd, val[0], num, Bd);
        func_L00_00547CF0(Bd, Dd, Nd, num, n0);
        for (i = 1; i < ntab; i++) {
            val[i] = val[i - 1] + num;
            func_L00_00538F08(Dd, val[i - 1], num, Bd, num);
            func_L00_00547CF0(val[i], Dd, Nd, num, n0);
        }
    }
    v = *s++;
    n = *s++;
    func_0011A370(Cd, val[v >> 1], num * 8);
    while (n != 0) {
        for (i = 0; i < n; i++) {
            func_L00_00547868(Dd, Cd, num, Bd);
            func_L00_00547CF0(Cd, Dd, Nd, num, n0);
        }
        v = *s++;
        n = *s++;
        if (v == 0 && n == 0) {
            break;
        }
        if (n != 0 || v != 1) {
            func_L00_00538F08(Dd, Cd, num, val[v >> 1], num);
            func_L00_00547CF0(Cd, Dd, Nd, num, n0);
            if (ctx->flags & 0x4000) {
                goto err;
            }
        } else {
            func_L00_00538F08(Dd, Cd, num, aa->d, num);
            func_L00_00547CF0(rr->d, Dd, Nd, num, n0);
            goto done;
        }
    }
    for (i = num; i < num * 2; i++) {
        Cd[i] = 0;
    }
    func_L00_00547CF0(rr->d, Cd, Nd, num, n0);
done:
    rr->top = num;
    ret = 1;
    func_L00_00538128(rr);
err:
    if (in_mont == 0 && mont != 0) {
        func_L00_00547500((MONT_004FE728 *)mont);
    }
    ctx->tos = tos;
    return ret;
}
