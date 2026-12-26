/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q coll_hit_point;

/* Returns the height of the ground below a point, or a height far above it where there is none. */
f32 point_get_ground_height_l05(vu0_q point) {
    vu0_q high[1], low[1];

    high[0] = point;
    low[0] = point;
    high[0] = vu0_add_z(high[0], vu0_const_x(0x4280051F));
    low[0] = vu0_sub_z(low[0], vu0_const_x(0x3F000000));

    if (coll_test_line(high, low, 0x1002, 0, 0)) {
        return vu0_lane_z(coll_hit_point);
    }
    return vu0_lane_z(high[0]);
}
