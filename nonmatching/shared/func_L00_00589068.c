/* Not matching yet: BYTES 7/316 (tools/try_func.py func_L00_00589068 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x14]; s32 f14; } Hit;
typedef struct { vu0_q f0; vu0_q f10, f20; vu0_q f30; u8 pad40[0x40]; } Shape;

extern Shape *D_00222504;
extern vu0_q D_0023EB70[];
extern Hit *func_L00_0059FB08(vu0_q, f32);

static __inline__ f32 vu0_length(vu0_q v) {
    vu0_q product, weight, sum, root;
    vu0_q saved[2];
    s32 q;
    f32 r;

    weight = vu0_ones();
    product = vu0_square(v);
    sum = vu0_sum_scheduled_xyz(product, weight);
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    r = vu0_read_x(root);
    saved[1] = root;
    return r;
}

/* Push a point out of the collision shape that holds it, by margin. */
s32 func_L00_00589068(vu0_q *position, f32 margin)
{
    Hit *hit;
    Shape *shape;
    vu0_q delta, out, dist;
    f32 radius, length, inverse, a, b;

    hit = func_L00_0059FB08(*position, margin);
    if (hit) {
        shape = D_00222504 + hit->f14;
        delta = vu0_sub_xyz(*position, shape->f30);
        radius = vu0_length(shape->f0);
        length = vu0_length(delta);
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
