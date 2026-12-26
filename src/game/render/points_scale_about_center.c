/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x, y;
} Vec2;

/* Scales a list of 2D points about a centre. */
void points_scale_about_center(void *unused, f32 scale_x, f32 scale_y, Vec2 centre, s32 count, Vec2 *points) {
    f32 y = centre.y;
    u64 last = vu0_pair_const(0, 0x3F800000);
    u64 zero = vu0_pair_const(0, 0);
    vu0_q scale = vu0_join(vu0_quad_floats(scale_x, scale_y), zero);
    vu0_q origin = vu0_join(vu0_pair_mixed(centre.x, y), last);
    vu0_q point = vu0_join(zero, last);
    vu0_q out;

    if (count > 0) {
        vu0_q middle = vu0_from_quad(origin);
        s32 left = count;

        do {
            point = vu0_set_xy(point, vu0_join(vu0_load_pair(points->x, points->y), vu0_pair_const_q(0, 0)));
            out = vu0_sub_xyz(point, middle);
            out = vu0_mul_xyz(out, vu0_from_quad(scale));
            out = vu0_add_xyz(out, middle);
            *points++ = *(Vec2 *)&out;
        } while (--left);
    }
}
