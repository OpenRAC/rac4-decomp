/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_0050B8C8). */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} Type2;
typedef struct {
    s32 tos;
    Type2 bn[1];
} Ctx_0050B8C8;

extern void func_L00_00547868(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *func_L00_005383D0(void *, void *);

/* OpenSSL BN_sqr */
s32 func_L00_005476D8(Type2 *r, Type2 *a, Ctx_0050B8C8 *ctx) {
    s32 max, al;
    Type2 *tmp, *rr;
    unsigned long t4[8];
    unsigned long t8[16];

    tmp = &ctx->bn[ctx->tos];
    rr = (a != r) ? r : &ctx->bn[ctx->tos + 1];

    al = a->top;
    if (al <= 0) {
        r->top = 0;
        return 1;
    }
    max = al + al;
    if (((max <= rr->dmax) ? rr : (Type2 *)func_L00_005382C8((void *)rr, max)) == 0) return 0;
    rr->top = max;
    rr->neg = 0;

    if (al == 4) {
        func_L00_00547868(rr->d, a->d, 4, t4);
    } else if (al == 8) {
        func_L00_00547868(rr->d, a->d, 8, t8);
    } else {
        if (((max <= tmp->dmax) ? tmp : (Type2 *)func_L00_005382C8((void *)tmp, max)) == 0) return 0;
        func_L00_00547868(rr->d, a->d, al, tmp->d);
    }

    if ((max > 0) && (rr->d[max - 1] == 0)) rr->top--;
    if (rr != r) func_L00_005383D0(r, rr);
    return 1;
}
