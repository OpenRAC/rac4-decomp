/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 seconds_per_frame;

/* Where something thrown is after some frames: start, speed and gravity. Notes the frame that it has reached. */
void thrown_object_predict_position(vu0_q *place, s32 *frame, s32 base, const vu0_q *speed, vu0_q gravity, const vu0_q *start, s32 first, s32 last, f32 wanted) {
    s32 step = (s32)wanted;
    s32 left = last - first;
    f32 time;

    if (step < left) {
        step = left;
    }
    *frame = base + step;
    *place = *start;
    time = (f32)(*frame - last) / (seconds_per_frame * 1000.0f);
    *place = vu0_add_xyz(*place, vu0_scale_xyz(*speed, vu0_float_x(time)));
    *place = vu0_add_xyz(*place, vu0_scale_xyz(gravity, vu0_float_x(time * 0.5f * time)));
}
