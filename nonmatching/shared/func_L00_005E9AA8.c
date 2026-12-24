/* Not matching yet: SIZE ours 184 / disc 188 (tools/try_func.py func_L00_005E9AA8 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q resizeT(const vu0_q *v, f32 length) {
    vu0_q out, r, sum, weight;
    vu0_q saved[2];
    s32 bits, q;

    weight = vu0_ones();
    vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_square(out), weight), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    saved[1] = vu0_sqrt_slot_x(sum, &saved[0]);
    return vu0_read_x(saved[1]);
}

/* Moves a position towards a target by at most a step and returns the distance left. */
f32 func_L00_005E9AA8(vu0_q *position, const vu0_q *target, f32 step) {
    vu0_q delta, to;
    f32 distance, moved;

    to = *target;
    delta = vu0_sub_xyz(to, *position);
    distance = length_of(delta);
    moved = distance;

    moved = moved < step ? moved : step;
    moved = moved < -step ? -step : moved;
    delta = resizeT(&delta, moved);
    *position = vu0_add_xyz(*position, delta);
    return distance - moved;
}
