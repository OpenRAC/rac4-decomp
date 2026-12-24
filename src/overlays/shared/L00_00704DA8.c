/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern f32 D_0021DDF4;

/* Where something thrown is after some frames: start, speed and gravity. Notes the frame that it has reached. */
void func_L00_00704DA8(vu0_q *place, s32 *frame, s32 base, const vu0_q *speed, vu0_q gravity, const vu0_q *start, s32 first, s32 last, f32 wanted) {
    s32 step = (s32)wanted;
    s32 left = last - first;
    f32 time;

    if (step < left) {
        step = left;
    }
    *frame = base + step;
    *place = *start;
    time = (f32)(*frame - last) / (D_0021DDF4 * 1000.0f);
    *place = vu0_add_xyz(*place, vu0_scale_xyz(*speed, vu0_float_x(time)));
    *place = vu0_add_xyz(*place, vu0_scale_xyz(gravity, vu0_float_x(time * 0.5f * time)));
}
