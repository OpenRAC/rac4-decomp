/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513B90. */
#include "common.h"

extern void func_00410468(s32 *);
extern s32 func_00412BB0();
extern void func_00410478(void *);
extern s32 func_0040EA70(void *, void *);
extern s32 func_004105C0(s32, void *);

typedef struct {
    s32 f0;
    s32 f4;
    unsigned long *f8;
    s32 fC;
} S;

extern void func_004118D0(unsigned long, unsigned long, unsigned long, unsigned long *, unsigned long *);
extern s32 func_00410ED0(void *, void *, void *, s32);

/* Estimates one quotient word of a big-number division and multiplies it back by the divisor. */
s32 func_00411710(void *a0, void *a1, void *a2, void *a3) {
    S *a = a0;
    S *b = a1;
    S *q = a2;
    S *r = a3;
    S x;
    S y;
    unsigned long qd;
    unsigned long rd;
    s32 m, n;
    s32 k, c, k2, c2;
    s32 ret;

    func_00410468((s32 *) &x);
    func_00410468((s32 *) &y);
    goto test;
body:
    if ((ret = func_0040EA70(a, &x)) != 0) goto end;
    if ((ret = func_0040EA70(b, &y)) != 0) goto end;
    k = m - 3;
    if (k >= 0) c = k; else c = 0;
    func_00412BB0(c, &x);
    k2 = n - 2;
    if (k2 >= 0) c2 = k2; else c2 = 0;
    func_00412BB0(c2, &y);
    func_004118D0(y.f8[y.f4 - 1], x.f8[x.f4 - 1], x.f8[x.f4 - 2], &qd, &rd);
    q->f8[0] = qd;
    q->f4 = 1;
    func_00410ED0(q, b, r, 1);
    goto end;
test:
    n = b->f4;
    m = a->f4;
    if (n < m) goto body;
    if (r->f0 <= 0) {
        if ((ret = func_004105C0(2, r)) != 0) goto end;
    }
    r->f8[0] = 0;
    r->f4 = 1;
    if (q->f0 <= 0) {
        if ((ret = func_004105C0(2, q)) != 0) goto end;
    }
    q->f8[0] = 0;
    q->f4 = 1;
    ret = 0;
end:
    func_00410478(&x);
    func_00410478(&y);
    return ret;
}
