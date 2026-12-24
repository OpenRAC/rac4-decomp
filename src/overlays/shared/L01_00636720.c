/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern void func_004EA490(s32, vu0_q *, vu0_q *);

/* Moves a position back along the direction read for the object, by a distance. */
void func_L01_00636720(s32 object, vu0_q *from, vu0_q *position, f32 distance) {
    vu0_q step;

    func_004EA490(object, from, &step);
    step = vu0_scale_xyz(step, vu0_float_x(distance));
    *position = vu0_sub_xyz(*position, step);
}
