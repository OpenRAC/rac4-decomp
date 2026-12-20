/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004FECA0. */
#include "common.h"

typedef struct BN {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BN;

typedef struct CTX_004FE728 {
    s32 tos;
    BN bn[1];
} CTX_004FE728;

typedef struct MONT {
    s32 f0;
    s32 f4;
    s32 f8;
    BN rr;
} MONT;

extern s32 func_L00_00538508(BN *, unsigned long);
extern MONT *func_L00_00539250(void);
extern s32 func_L00_0053B9C0(MONT *, BN *, CTX_004FE728 *);
extern s32 func_L00_00537CE8(BN *, BN *, BN *, CTX_004FE728 *);
extern void func_L00_00547500(MONT *);
typedef struct { s32 tos; BN bn[13]; s32 flags; } CTX_004FECA0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BN RR;
    BN N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont;

extern BN *func_L00_005383D0(BN *, BN *);
extern s32 func_L00_00547998(BN *, unsigned char **, s32, CTX_004FECA0 *);
extern void func_L00_00538098(BN *, s32);
extern BN *func_L00_005382C8(BN *, s32);
extern void func_L00_00538F08(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void func_L00_00547CF0(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void func_L00_00547868(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *memcpy(void *, void *, s32);
extern void func_L00_00538128(BN *);

s32 func_L00_0053AFB0(BN *rr, BN *a, BN *p, BN *m, CTX_004FECA0 *ctx, Mont *in_mont) {
    s32 ret = 0;
    unsigned char *s = 0;
    s32 tos;
    s32 ntab;
    BN *A, *B, *C, *D;
    BN *aa;
    Mont *mont;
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
        mont = (Mont *)func_L00_00539250();
        if (mont == 0) {
            goto err;
        }
        if (!func_L00_0053B9C0((MONT *)mont, m, (CTX_004FE728 *)ctx)) {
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
    memcpy(Cd, val[v >> 1], num * 8);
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
        func_L00_00547500((MONT *)mont);
    }
    ctx->tos = tos;
    return ret;
}
