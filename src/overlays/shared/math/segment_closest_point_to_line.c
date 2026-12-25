/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* The dot product of a and b as a float; the vector is kept in a slot of its own. */
#define dot(a, b, weight, acc)                                               \
    __extension__({                                                          \
        vu0_q saved_[1];                                                     \
        vu0_q sum_ = vu0_sum_acc(vu0_mul(a, b), weight, acc);                \
        saved_[0] = sum_;                                                    \
        vu0_read_x(sum_);                                                    \
    })

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    if (x < low) return low;
    if (high < x) return high;
    return x;
}

/* The point of the segment from start to end that lies nearest to a line; its middle if the two run side by side. */
vu0_q segment_closest_point_to_line(s32 unused, vu0_q point, vu0_q line, vu0_q start, vu0_q end) {
    vu0_q ones = vu0_ones();
    vu0_q along = vu0_sub_xyz(end, start);
    s32 acc;
    vu0_q away = vu0_sub_xyz(point, start);
    f32 slope = dot(line, along, ones, acc);
    f32 length2 = dot(along, along, ones, acc);
    f32 scale = length2 - slope * slope;
    f32 up = dot(line, away, ones, acc);
    f32 part = dot(along, away, ones, acc);
    if (scale < 0.000001f) {
        return vector_lerp(start, end, 0.5f);
    }
    return vu0_add_xyz(start, vu0_scale_xyz(along, vu0_float_x(clamp(part - slope * up, 0.0f, scale) / scale)));
}
