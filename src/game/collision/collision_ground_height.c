/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q coll_hit_point;

/* Returns the height of the ground between two distances above and below a point, 0 if there is none. */
f32 collision_ground_height(vu0_q point, s32 mask, void *skip, f32 above, f32 below) {
    vu0_q low[1], high[1];
    f32 z;

    low[0] = point;
    z = vec_z(low[0]) - below;
    z = z < 0.01f ? 0.01f : z;
    low[0] = vu0_set_z(low[0], vu0_float_x(z));
    high[0] = point;
    high[0] = vu0_add_z(high[0], vu0_float_x(above));

    if (coll_test_line(high, low, mask | 2, skip, 0)) {
        return vu0_lane_z(coll_hit_point);
    }
    return 0.0f;
}
