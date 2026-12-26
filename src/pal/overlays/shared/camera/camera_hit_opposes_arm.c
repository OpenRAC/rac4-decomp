/* cflags: -mvu0-use-vf0-vf4 */
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern vu0_q coll_hit_point_l00;

/* Returns 1 for step 1 when the collision point lies behind the probe as seen along the camera
   arm, else 0. */
s32 camera_hit_opposes_arm(u8 *camera, s32 step, u8 *probe) {
    union { vu0_q q; f32 x; } slot0;

    if (step != 1) {
        goto block23;
    }
    slot0.q = vu0_sum_scheduled_xyz(vu0_mul(vu0_sub_xyz(coll_hit_point_l00, *(vu0_q *)(probe)), *(vu0_q *)(*(u8 **)(camera + 0x70) + 0x180)), vu0_ones());
    if ((vec_x(slot0.q) < 0.0f) != 0) {
        return 1;
    }
block23: ;
    return 0;
}
