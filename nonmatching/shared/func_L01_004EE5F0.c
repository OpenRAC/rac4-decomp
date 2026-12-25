/* Not matching yet: SIZE ours 476 / disc 492 (tools/try_func.py func_L01_004EE5F0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 a, b, c, d;
    u8 pad10[0x18];
    f32 angle0, angle1;
    u8 pad30[0xD0 - 0x30];
    void *model;
} Limb;

extern void func_L01_00587B28(void *, s32, vu0_q *);
extern f32 func_00453958(f32);

static __inline__ vu0_q root(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_mul(v, v);
    return vu0_sqrt_into(vu0_sum_acc(v, vu0_ones(), acc), saved, v);
}

static __inline__ vu0_q gap(vu0_q from, vu0_q to) {
    return root(vu0_sub_xyz(to, from));
}

/* Measures the sides of a jointed limb from three of its points and works out the two joint angles by the law of cosines. */
void func_L01_004EE5F0(void *owner, Limb *out) {
    vu0_q p1, p3, p2, side;
    void *model = out->model;

    func_L01_00587B28(model, 1, &p1);
    func_L01_00587B28(model, 3, &p3);
    func_L01_00587B28(model, 2, &p2);
    vu0_store_x(&out->a, root(p1));
    vu0_store_x(&out->b, gap(p1, p3));
    vu0_store_x(&out->c, gap(p3, p2));
    out->d = vu0_read_x(gap(p1, p2));
    out->angle0 = 1.5707964f - func_00453958((out->b * out->b + out->c * out->c - out->d * out->d) / (2.0f * out->b * out->c));
    out->angle1 = 1.5707964f - func_00453958((out->d * out->d + out->b * out->b - out->c * out->c) / (2.0f * out->d * out->b));
}
