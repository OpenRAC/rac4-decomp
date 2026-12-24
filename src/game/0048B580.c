/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u16 f0;
    u8 pad2[0xA];
    s32 fC;
    vu0_q f10;
} Type1;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Type2 __attribute__((aligned(16)));

extern f32 func_0048AFF8(void *);
extern f32 func_0048B0A0(void *, const vu0_q *);
extern f32 func_0048B1C8(void *, const Type2 *);
extern f32 func_0048B470(vu0_q, vu0_q, s32, s64);

static __inline__ f32 square_length(vu0_q v, vu0_q *saved) {
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The vector (0, 0, 0, 0) from one pair of constants. */
static __inline__ vu0_q zero_pairs(void) {
    vu0_q pair = vu0_pair_const_q(0, 0);

    return pcpyld_asm(pair, pair);
}

/* The squared distance of a point from a shape's centre, in units of the shape's size in that direction. */
f32 func_0048B580(Type1 *shape, vu0_q *point, void *direction) {
    f32 scale;
    union {
        vu0_q q;
        Type2 v;
    } work;
    vu0_q centre;

    if (shape->f0 == 1) {
        scale = func_0048AFF8(direction);
    } else if (shape->f0 == 2) {
        centre = zero_pairs();
        scale = func_0048B0A0(direction, &centre);
    } else if (shape->f0 == 3) {
        work.v.x = 0.0f;
        work.v.y = 0.0f;
        work.v.z = 0.0f;
        work.v.w = 0.0f;
        scale = func_0048B1C8(direction, &work.v);
    } else if (shape->f0 == 4) {
        scale = func_0048B470(*point, shape->f10, shape->fC, 1);
    } else {
        scale = 1.0f;
    }
    return square_length(vu0_scale_xyz(vu0_sub_xyz(*point, shape->f10), vu0_float_x(scale)), &work.q);
}
