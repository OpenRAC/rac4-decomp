/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { f32 heading; f32 elevation; f32 length; } Aim;

extern f32 math_atan2(f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

    return vu0_sqrt_into(sum, saved, sum);
}

/* Writes the heading, elevation and length of the way from one point to another; always returns
   0. */
s32 vector_to_angles_between(Aim *aim, const vu0_q *to, const vu0_q *from) {
    s32 result = 0;
    vu0_q way = vu0_sub_xyz(*to, *from);

    aim->elevation = math_atan2(length_xy(way), vec_z(way));
    aim->heading = math_atan2(vec_x(way), vec_y(way));
    vu0_store_x(&aim->length, length_xyz(way));
    return result;
}
