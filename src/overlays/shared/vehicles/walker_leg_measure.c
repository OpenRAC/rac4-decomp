/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 a, b, c, d;
    u8 pad10[0x18];
    f32 angle0, angle1;
    u8 pad30[0xD0 - 0x30];
    void *model;
} Limb;

extern void moby_joint_get_scaled_position(void *, s32, vu0_q *);
extern f32 fast_asin(f32);

/* The length of a vector, in x. */
static __inline__ vu0_q root(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
}

/* The distance between two points, in x. */
static __inline__ vu0_q gap(vu0_q from, vu0_q to) {
    return root(vu0_sub_xyz(to, from));
}

/* The angle between the sides a and b of a triangle, taken from a right angle, by the law of cosines. */
static __inline__ f32 angle(f32 a, f32 b, f32 c) {
    f32 top = a * a + b * b - c * c;
    f32 cosine = top / (2.0f * a * b);

    return 1.5707964f - fast_asin(cosine);
}

/* Measures the sides of a jointed limb from three of its points and works out the two joint angles by the law of cosines. */
void walker_leg_measure(void *owner, Limb *out) {
    vu0_q p1, p3, p2;
    void *model = out->model;

    moby_joint_get_scaled_position(model, 1, &p1);
    moby_joint_get_scaled_position(model, 3, &p3);
    moby_joint_get_scaled_position(model, 2, &p2);
    vu0_store_x_star(&out->a, root(p1));
    vu0_store_x_star(&out->b, gap(p1, p3));
    vu0_store_x_star(&out->c, gap(p3, p2));
    out->d = vu0_read_x(gap(p1, p2));
    out->angle0 = angle(out->b, out->c, out->d);
    out->angle1 = angle(out->d, out->b, out->c);
}
