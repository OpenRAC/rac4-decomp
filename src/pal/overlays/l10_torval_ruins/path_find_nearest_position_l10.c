/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
} Path;

#define POINT(path, i) (*(vu0_q *)((u8 *)(path) + 0x10 + (i) * 16))

extern f32 segment_get_point_fraction_l10(vu0_q, vu0_q, vu0_q, f32);

/* Position on the closed path that is closest to the point: the segment's number plus the part of it. distance holds the
 * end of the segment first: with a constant of its own in the test, GCC moves the 1.0 out of the loop. */
f32 path_find_nearest_position_l10(Path *path, vu0_q point) {
    f32 result = 0.0f;
    f32 best = 1e8f;
    vu0_q saved[2];
    s32 i;

    for (i = 0; i < path->count; i++) {
        s32 next = i == path->count - 1 ? 0 : i + 1;
        vu0_q start = POINT(path, i);
        vu0_q step = vu0_sub_xyz(POINT(path, next), start);
        f32 t = segment_get_point_fraction_l10(start, step, point, vec_w(start));
        f32 distance = 1.0f;

        if (!(t >= distance)) {
            vu0_q gap = vu0_sub_xyz(vu0_add_xyz(start, vu0_scale_xyz(step, vu0_float_here(t))), point);

            distance = vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(gap), vu0_ones()), saved));
            if (distance < best) {
                best = distance;
                result = i + t;
            }
        }
    }
    return result;
}
