/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515708. */
#include "common.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 a[4], b[4], c[4];
} P;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 f18;
    s32 *f1C, *f20, *f24;
} S;

extern s32 func_004132F8__pal(void *, S *);

void func_00413288__pal(void *a, P *p) {
    S t;
    s32 *pa = p->a;
    s32 *pb = p->b;
    s32 *pc = p->c;
    t.f0 = p->f0;
    t.f4 = p->f4;
    t.f8 = p->f8;
    t.fC = p->fC;
    t.f10 = p->f10;
    t.f14 = p->f14;
    t.f18 = 2;
    t.f1C = pa;
    t.f20 = pb;
    t.f24 = pc;
    func_004132F8__pal(a, &t);
}
