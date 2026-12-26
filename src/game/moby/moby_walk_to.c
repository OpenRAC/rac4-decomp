#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 math_atan2(f32, f32);
extern s32 moby_mover_update(void *, vu0_q, s32, f32, f32);

/* Moves a moby toward a target on the ground with the mover update, facing the target. */
void moby_walk_to(u8 *moby, vu0_q target, f32 speed) {
    vu0_q position = *(vu0_q *)(moby + 0x10);

    moby_mover_update(moby, target, 0, speed, math_atan2(vec_x(target) - vec_x(position), vec_y(target) - vec_y(position)));
}
