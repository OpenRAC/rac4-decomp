/* Not matching yet: SIZE ours 208 / disc 204 (tools/try_func.py func_L01_00413108 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x180];
    vu0_q f180;
    u8 pad190[0xC0];
    vu0_q f250;
} Body;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The direction from a point to where a target will be when a shot of the given distance arrives. */
vu0_q func_L01_00413108(Body *a, Body *b, vu0_q from, vu0_q to, f32 distance) {
    vu0_q velocity = vu0_zero();

    if (a != 0) {
        velocity = a->f180;
    } else if (b != 0) {
        velocity = b->f250;
    }
    to = vu0_add_xyz(to, vu0_scale_xyz(velocity, vu0_from_float((s32)(distance / 26.666668f))));
    return unit_of(vu0_sub_xyz(to, from));
}
