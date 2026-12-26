/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Extends the line through two timed points to at least min ticks past the first, and gives the time and place reached. */
void motion_track_extrapolate(vu0_q *out, s32 *time, s32 base, vu0_q *a, vu0_q *b, s32 *time_a, s32 *time_b, f32 unused, f32 min) {
    f32 span = *time_b - *time_a;
    f32 ahead = min < span ? span : min;
    f32 blend = ahead / span;
    f32 rest;

    *time = base + (s32)ahead;
    rest = 1.0f - blend;
    *out = vu0_add_xyz(vu0_scale_xyz(*a, vu0_float_x(rest)), vu0_scale_xyz(*b, vu0_float_x(blend)));
}
