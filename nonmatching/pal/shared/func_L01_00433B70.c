/* Not matched: PAL SCES_532.85.
 * Exact, but only with a repeated `t != 0 &&` test inside the `if (t != 0)` block.
 * Without that redundant null test: SIZE ours 528 / disc 524. The static inline mat3_copy
 * is also needed (element-wise copies in place give SIZE 520 / 524).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00433B70 nonmatching/pal/shared/func_L01_00433B70.c --diff
 */
#include "common.h"
#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Mat3 {
    u128 r[3];
} Mat3;

typedef struct Type2 {
    u8 f0;
    char pad1[3];
    s16 f4;
    s16 f6;
    s8 f8;
    s8 f9;
} Type2;

typedef struct Obj {
    char pad0[0x10];
    u128 f10;
    u8 f20;
    char pad21[0x49];
    u16 f6A;
    char pad6C[0x40];
    Type2 *fAC;
    char padB0[0x8];
    struct Obj *fB8;
    char padBC[0x4];
    Mat3 fC0;
    Mat3 fF0;
} Obj;

static inline void mat3_copy(Mat3 *dst, Mat3 *src)
{
    dst->r[0] = src->r[0];
    dst->r[1] = src->r[1];
    dst->r[2] = src->r[2];
}

extern void func_00473A88(Obj *, u8, s32);
extern void func_0046D160(Obj *, s32, void *);
extern void func_00477680(void *, void *);
extern void func_0046D258(Obj *, u8, void *);
extern void func_L01_00433A58(Obj *);
extern s32 func_00453D20(s16 *);
extern void func_0046BDD0(Obj *);
extern void func_L01_004329D0(void *);

/* Bumps f6A (state 3 past 0x96), clears fB8 when its f20 is 0xFE/0xFD, fills fC0 and f10 from
   fB8 (func_0046D160/func_00477680, func_0046D258), then runs the f20 state switch */
void func_L01_00433B70(Obj *o)
{
    Type2 *s = o->fAC;
    Obj *t;
    Obj *t0;
    u128 m[4];
    s32 a, b;

    if (++o->f6A > 0x96) {
        func_00473A88(o, 3, -1);
    }
    t0 = o->fB8;
    if (t0 == 0 || t0->f20 == 0xFE || t0->f20 == 0xFD) {
        o->fB8 = 0;
    }
    if (o->f20 != 3) {
        t = o->fB8;
        if (t != 0) {
            if (t != 0 && t->f20 != 0xFE && t->f20 != 0xFD && s->f9 >= 0) {
                func_0046D160(t, s->f9, m);
                func_00477680(m, &o->fF0);
                mat3_copy(&o->fC0, (Mat3 *)m);
            }
            t = o->fB8;
            if (t != 0 && t->f20 != 0xFE && t->f20 != 0xFD && s->f8 >= 0) {
                func_0046D258(t, s->f8, &o->f10);
            }
        }
    }
    switch (o->f20) {
    case 0:
        func_00473A88(o, 1, -1);
        break;
    case 1:
        if ((s->f0 ^ 1) & 1) {
            func_L01_00433A58(o);
        }
        s->f4 = 0xC;
        s->f6 = 0x10;
        func_00473A88(o, 2, -1);
        break;
    case 2:
        a = func_00453D20(&s->f6) != 0;
        b = func_00453D20(&s->f4) != 0;
        if (a && b) {
            func_00473A88(o, 3, -1);
        } else {
            func_004493E8(&D_00222B9C, func_L01_004329D0, o);
        }
        break;
    case 3:
        func_0046BDD0(o);
        break;
    }
}
