/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Moves the end of a line back to 0.1 below zero on each axis on which it is negative. */
void line_clip_end_above_floor(vu0_q *start, vu0_q *end) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (vu0_lane_by(*end, i) < 0.0f) {
            vu0_q from = *start;
            vu0_q step = vu0_sub_xyz(*end, from);
            f32 part = fabs_asm((vu0_lane_by(from, i) - 0.1f) / vu0_lane_by(step, i));

            *end = vu0_add_xyz(from, vu0_scale_xyz(step, vu0_float_x(part)));
        }
    }
}
