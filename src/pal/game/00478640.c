/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    vu0_q turn[4];
} Shape;

extern Shape *D_00221594__pal;

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

/* Whether a point is inside cylinder index; its place in the cylinder's own frame goes to out unless that is null. */
s32 func_00478640(vu0_q point, s32 index, vu0_q *out) {
    Shape *shape;
    vu0_q local;
    vu0_q temp;
    f32 z;
    s32 inside;

    if (index < 0) {
        return 0;
    }
    shape = &D_00221594__pal[index];
    local = vu0_turn(vu0_set_w(vu0_sub_xyz(point, shape->position), vu0_w_bits(0)), shape->turn);
    point = local;
    temp = point;
    if (out) {
        *out = temp;
    }
    z = vec_z(local);
    inside = 0;
    temp = length_xy(local);
    if (vu0_read_x(temp) < 1.0f && z >= -1.0f && z <= 1.0f) {
        inside = 1;
    }
    return inside;
}
