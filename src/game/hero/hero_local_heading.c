/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 math_atan2(f32, f32);
extern f32 angle_sub_directed(f32, f32, s32);

/* Returns the heading of a point in the hero's own axes, measured from 0; turn_direction, when
   nonzero, forces the way round. */
f32 hero_local_heading(u8 *hero, const vu0_q *point, s32 turn_direction) {
    const vu0_q *m = (vu0_q *)(hero + 0x60);
    vu0_q local[1];

    local[0] = vu0_turn4(*point, m);
    return angle_sub_directed(math_atan2(vec_x(local[0]), vec_y(local[0])), 0.0f, turn_direction);
}
