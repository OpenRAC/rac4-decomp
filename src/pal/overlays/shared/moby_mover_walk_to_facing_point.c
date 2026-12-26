#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 math_atan2_pal(f32, f32);
extern void moby_mover_update(u8 *, vu0_q, s32, f32, f32);

/* Forward position and planar angle from moby+0x10 to face_point into `moby_mover_update` with mode 0. */
void moby_mover_walk_to_facing_point(u8 *moby, vu0_q position, vu0_q face_point, f32 arg3) {
    vu0_q origin = *(vu0_q *)(moby + 0x10);

    moby_mover_update(moby, position, 0, arg3, math_atan2_pal(vec_x(face_point) - vec_x(origin), vec_y(face_point) - vec_y(origin)));
}
