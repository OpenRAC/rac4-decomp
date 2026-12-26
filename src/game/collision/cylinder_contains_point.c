/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    vu0_q inverse_rotation[4];
} Cylinder;

extern Cylinder *level_cylinders;

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Tells whether a point of the cylinder's axes, z given apart, lies in the unit cylinder. */
static __inline__ s32 is_inside(vu0_q v, f32 z) {
    return flat_length(v) < 1.0f && z >= -1.0f && z <= 1.0f;
}

/* Tells whether a place lies inside a cylinder and gives its place in the cylinder's own axes. */
s32 cylinder_contains_point(vu0_q point, s32 cylinder_index, vu0_q *local_out) {
    Cylinder *cylinder;
    vu0_q local;

    if (cylinder_index < 0) {
        return 0;
    }
    cylinder = &level_cylinders[cylinder_index];
    local = vu0_turn(vu0_set_w(vu0_sub_xyz(point, cylinder->position), vu0_w_bits(0)), cylinder->inverse_rotation);
    if (local_out != NULL) {
        vu0_store_quad(local_out, local);
    }
    return is_inside(local, vec_z(local));
}
