/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void up_vector_at(vu0_q *, vu0_q *, s32);

/* Moves a place back along the direction of its record by the given distance. */
void projectile_offset_down(vu0_q *from, vu0_q *place, f32 distance) {
    vu0_q step;

    up_vector_at(from, &step, 0);
    step = vu0_scale_xyz(step, vu0_float_x(distance));
    *place = vu0_sub_xyz(*place, step);
}
