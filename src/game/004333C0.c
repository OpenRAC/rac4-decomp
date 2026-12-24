/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

extern s32 D_0021EDD4;

typedef struct Vars {
    u8 _p0[0x18];
    f32 f18;
    f32 f1C;
} Vars;

typedef struct Type1 {
    u8 _p0[0xAC];
    Vars *fAC;
    u8 _pB0[0xC0 - 0xB0];
    vu0_q fC0[3];
} Type1;



/* Grows the object's matrix rows 1 and 2 up to a size that depends on the mode. */
void func_004333C0(Type1 *p)
{
    f32 lim1C;
    f32 lim18;
    Vars *v;
    vu0_q *m;
    vu0_q *n;

    v = p->fAC;
    lim1C = 1.6f;
    if (D_0021EDD4 == 1) {
        lim1C = 1.2f;
    }
    lim18 = 3.5f;
    if (D_0021EDD4 == 1) {
        lim18 = 2.2f;
    }

    if (v->f1C < lim1C) {
        v->f1C += 0.1f;
    } else {
        v->f1C = lim1C;
    }
    if (v->f18 < lim18) {
        if (v->f1C == lim1C) {
            v->f18 += 0.25f;
        }
    } else {
        v->f18 = lim18;
    }
    m = p->fC0;
    m[1] = vu0_resize_copy(m[1], v->f18);
    n = p->fC0;
    n[2] = vu0_resize_copy(n[2], v->f1C);
}
