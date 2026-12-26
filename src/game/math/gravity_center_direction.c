/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern vu0_q gravity_center_position;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The horizontal direction from a point to the centre, or away from it. */
vu0_q gravity_center_direction(vu0_q position, s32 toward) {
    vu0_q direction = vu0_set_z(vu0_sub_xyz(gravity_center_position, position), vu0_const_x(0));

    direction = unit_of(direction);
    if (toward == 0) {
        direction = vu0_scale_xyz(direction, vu0_const_x(0xBF800000));
    }
    return direction;
}
