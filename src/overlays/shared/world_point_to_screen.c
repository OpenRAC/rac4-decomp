/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q middle;
    vu0_q scale;
} Screen;

extern vu0_q camera_position;
extern Screen screen_transform;
extern f32 D_00240060[];

/* Where a point of the world is on the screen. */
void world_point_to_screen(vu0_q point, f32 *x, f32 *y) {
    vu0_q *eye = &camera_position;
    vu0_q v = vu0_scale_xyz(vu0_sub_xyz(point, *eye), vu0_const_x(0x44800000));

    v = vu0_set_w(v, vu0_w_const(0x3F80));
    v = vu0_turn4_self(v, eye - 0x10);
    v = vu0_scale_xyz(v, vu0_float_x(D_00240060[0] / vec_w(v)));
    v = vu0_add_xyz(v, screen_transform.middle);
    v = vu0_mul_xyz(v, screen_transform.scale);
    *x = vec_x(v);
    *y = vec_y(v);
}
