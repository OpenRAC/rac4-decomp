/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 75/424 (33 words differ).
 * First differing words at +0x8, +0x10, +0x14, +0x2C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_003E70D0 nonmatching/pal/shared/func_L05_003E70D0.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[0x114];
    f32 near, far;
} Data;
typedef struct {
    u8 pad[16];
    vu0_q pos;
    u8 state;
    u8 gap[0x8B];
    Data *data;
} Obj;
extern u8 *D_L05_00363038[];
extern s32 D_0021E714, D_0021E718;
typedef struct {
    u8 pad[0x1D0];
    u8 *items[4];
} List;
extern List *func_0047DE20(void);
int func_L05_003E70D0(Obj *o) {
    Data *d = o->data;
    s32 i;
    u8 **list = D_L05_00363038;
    u8 *p;
    vu0_q v;
    union {
        vu0_q q;
        f32 x;
    } tmp, dist;
    f32 distance;
    f32 r;
    s32 hit;
    for (i = 0, p = D_L05_00363038[0]; i < 10; p = *++list, i++) {
        if (p) {
            v = *(vu0_q *)(p + 0xA0);
            v = vu0_sub_xyz(o->pos, v);
            dist.q = vu0_sqrt_x(&tmp.q, vu0_sum_xy(vu0_square(v)));
            distance = vec_x(dist.q);
            r = o->state == 1 ? d->near : d->far;
            hit = distance < r;
            if (hit & 255)
                goto found;
        }
    }
    if (D_0021E714 || D_0021E718 != 1)
        goto scan;
    return 0;
found:
    return 1;
scan: {
    s32 j;
    u8 *other;
    for (j = 0; j < 4; j++) {
        other = func_0047DE20()->items[j];
        if (other) {
            v = *(vu0_q *)(other + 0x10);
            v = vu0_sub_xyz(o->pos, v);
            dist.q = vu0_sqrt_x(&tmp.q, vu0_sum_xy(vu0_square(v)));
            distance = vec_x(dist.q);
            r = o->state == 1 ? d->near : d->far;
            hit = distance < r;
            if (hit & 255)
                goto found;
        }
    }
}
    return 0;
}
