/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, void *);
extern s32 collision_hit_material(void);

/* Takes gravity off the velocity and returns whether the object still sticks to its surface:
 * a line cast 6 units along -gravity has to hit material 2, otherwise gravity goes straight down. */
s32 gravity_apply_magnetic_surface(f32 strength, vu0_q *gravity, vu0_q *point, vu0_q *velocity, s32 on_surface) {
    vu0_q t;

    if (on_surface != 0) {
        t = vu0_resize_copy(*gravity, -6.0f);
        t = vu0_add_xyz(t, *point);
        if (coll_test_line(point, &t, 2, 0, 0) == 0 || collision_hit_material() != 2) {
            vu0_q down[1];
            down[0] = vu0_rotated_axis();
            *gravity = down[0];
            *gravity = vu0_scale_xyz(*gravity, vu0_float_x(strength));
            on_surface = 0;
        }
    }
    *velocity = vu0_sub_xyz(*velocity, *gravity);
    return on_surface;
}
