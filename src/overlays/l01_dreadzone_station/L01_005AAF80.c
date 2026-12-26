/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Type1;

extern s32 moby_get_motion_vars(void *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 func_L00_0061E448(void *, vu0_q, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Aims the object at the point as far away as target, on a heading turned by turn from
   the direction to target, when the object allows it. */
s32 func_L01_005AAF80(Type1 *moby, vu0_q target, f32 turn, f32 a, f32 b)
{
    vu0_q delta;
    f32 length, heading;
    s32 vf15;

    if (!moby_get_motion_vars(moby)) {
        return 0;
    }
    target = vu0_sub_xyz(target, moby->pos);
    delta = target;
    length = length_of(delta);
    heading = math_atan2(vec_x(delta), vec_y(delta));
    heading = angle_add(turn, heading);
    {
        f32 pair[2];

        vu0_sin_cos(heading, pair, vf15);
        delta = vu0_set_xyz(delta, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
    }
    delta = vu0_add_xyz(delta, moby->pos);
    return func_L00_0061E448(moby, delta, a, b);
}
