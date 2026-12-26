/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void up_vector_on_magnetic_surface(s32, vu0_q *, vu0_q *);

/* Moves a position back along the direction read for the object, by a distance. */
void projectile_path_back_off_surface(s32 object, vu0_q *from, vu0_q *position, f32 distance) {
    vu0_q step;

    up_vector_on_magnetic_surface(object, from, &step);
    step = vu0_scale_xyz(step, vu0_float_x(distance));
    *position = vu0_sub_xyz(*position, step);
}
