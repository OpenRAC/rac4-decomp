/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q middle;
    vu0_q scale;
} Screen;

extern vu0_q camera_position;
extern Screen screen_transform;
extern f32 view_focal_scale[];

extern void copy_aligned(void *, const void *, s32);

/* Where a point of the world is on the screen, both lanes copied out. */
void view_project_point_to_screen(vu0_q point, f32 *out) {
    vu0_q *eye = &camera_position;
    vu0_q v;

    v = vu0_set_w(vu0_scale_xyz(vu0_sub_xyz(point, *eye), vu0_const_x(0x44800000)), vu0_w_const(0x3F80));
    v = vu0_turn4_self(v, eye - 0x10);
    v = vu0_scale_xyz(v, vu0_float_x(view_focal_scale[0] / vec_w(v)));
    v = vu0_add_xyz(v, screen_transform.middle);
    v = vu0_mul_xyz(v, screen_transform.scale);
    copy_aligned(out, &v, 8);
}
