/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Joint {
    u8 pad0[0x250];
    vu0_q f250;
} Joint;

typedef struct Object {
    u8 pad0[0x170];
    Joint *f170;
} Object;

extern vu0_q D_0039AE70[];

static __inline__ void dot(f32 *out, vu0_q a, vu0_q b, vu0_q one) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_mul(a, b), one);

    vu0_store_x(out, sum);
    saved[0] = sum;
}

static __inline__ void dot_last(f32 *out, vu0_q a, vu0_q b, vu0_q one) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xyz(vu0_mul(a, b), one);

    vu0_store_x(out, sum);
    saved[0] = sum;
}

/* Gives the length of the joint's side along the three axes of a table. */
void func_L02_004C7EB0(void *unused, Object *o, f32 *x, f32 *y, f32 *z) {
    Joint *j = o->f170;
    const vu0_q *t = D_0039AE70;
    vu0_q one = vu0_ones();

    dot(x, j->f250, t[0], one);
    dot(y, j->f250, t[1], one);
    dot_last(z, j->f250, t[2], one);
}
