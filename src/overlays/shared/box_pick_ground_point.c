/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void matrix_random_box_point(const vu0_q *, vu0_q *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);

/* Picks a random point in a box, on its top, and puts it on the ground below unless that is not wanted. */
void box_pick_ground_point(const vu0_q *m, vu0_q *out, s32 keep) {
    u64 xy = vu0_xy_zero();
    vu0_q zw = vu0_z_const(0xBF800000);
    vu0_q low = vu0_join(xy, zw);

    if (m != NULL) {
        vu0_q high;

        matrix_random_box_point(m, out);
        low = vu0_add_xyz(vu0_turn(low, m), m[3]);
        *out = vu0_copy_z(*out, low);
        xy = vu0_pair_const(0, 0);
        zw = vu0_pair_const_q(0x3F800000, 0x3F800000);
        high = vu0_join(xy, zw);
        high = vu0_turn_self(high, m);
        high = vu0_add_xyz(high, m[3]);
        if (vu0_below_z(*out, high)) {
            *out = vu0_copy_z(*out, high);
        }
        if (keep == 0) {
            f32 ground = collision_ground_height(*out, 0, 0, 0.0f, 32.0f);

            *out = vu0_set_z(*out, vu0_float_x(ground));
        }
    }
}
