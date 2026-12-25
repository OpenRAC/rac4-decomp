/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q D_0023F2A0;

/* Returns the height of the ground below a point, or a height far above it where there is none. */
f32 func_L05_00569978(vu0_q point) {
    vu0_q high[1], low[1];

    high[0] = point;
    low[0] = point;
    high[0] = vu0_add_z(high[0], vu0_const_x(0x4280051F));
    low[0] = vu0_sub_z(low[0], vu0_const_x(0x3F000000));

    if (coll_test_line(high, low, 0x1002, 0, 0)) {
        return vu0_lane_z(D_0023F2A0);
    }
    return vu0_lane_z(high[0]);
}
