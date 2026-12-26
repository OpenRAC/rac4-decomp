/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_0021EE28;
extern vu0_q gravity_get_direction(vu0_q position, s32 flip);

/* Moves a point along gravity by a distance; without a gravity field that is straight down. */
vu0_q gravity_move_point(vu0_q position, vu0_q point, f32 distance) {
    vu0_q moved, out;

    if (D_0021EE28 == 0) {
        out = vu0_sub_z(point, vu0_float_x(distance));
    } else {
        moved = gravity_get_direction(position, 0);
        moved = vu0_resize_at(&moved, distance);
        out = vu0_add_xyz(point, moved);
    }
    return out;
}
