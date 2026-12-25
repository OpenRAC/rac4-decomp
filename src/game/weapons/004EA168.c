/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern void func_004EA1C8(vu0_q *, vu0_q *, s32);

/* Moves a place back along the direction of its record by the given distance. */
void func_004EA168(vu0_q *from, vu0_q *place, f32 distance) {
    vu0_q step;

    func_004EA1C8(from, &step, 0);
    step = vu0_scale_xyz(step, vu0_float_x(distance));
    *place = vu0_sub_xyz(*place, step);
}
