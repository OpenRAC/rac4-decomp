/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x14]; s32 f14; } Hit;
typedef struct { vu0_q f0; vu0_q f10, f20; vu0_q f30; u8 pad40[0x40]; } Shape;

extern Shape *D_00222504;
extern vu0_q D_0023EB70[];
extern Hit *func_L00_0059FB08(vu0_q, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q product = vu0_square(v);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(product, weight, acc), saved));
}

/* Push a point out of the collision shape that holds it, by margin. */
s32 func_L00_00589068(vu0_q *position, f32 margin)
{
    Hit *hit;
    Shape *shape;
    vu0_q delta, out;
    f32 radius, length, inverse, a, b;

    hit = func_L00_0059FB08(*position, margin);
    if (hit) {
        shape = D_00222504 + hit->f14;
        delta = vu0_sub_xyz(*position, shape->f30);
        radius = length_of(shape->f0);
        length = length_of(delta);
        inverse = 1.0f / length;
        b = radius + margin;
        a = radius * inverse;
        b *= inverse;
        out = vu0_scale_xyz(delta, vu0_float_x(b));
        delta = vu0_scale_xyz(delta, vu0_float_x(a));
        D_0023EB70[-1] = delta;
        D_0023EB70[0] = out;
        D_0023EB70[0] = vu0_add_xyz(out, shape->f30);
        D_0023EB70[-1] = vu0_add_xyz(delta, shape->f30);
        return 1;
    }
    return 0;
}
