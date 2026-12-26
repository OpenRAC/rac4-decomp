/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void hero_set_ground_length(u8 *, vu0_q *, vu0_q *, f32);
extern void hero_set_point_height(u8 *, vu0_q *, vu0_q *, f32);

/* Applies gravity to a hero velocity: straight down in mode 0, against one of two ground normals otherwise. */
void hero_apply_gravity(u8 *hero, vu0_q *out, vu0_q *in, f32 gravity) {
    switch (hero[0x2659]) {
    case 0:
        *out = vu0_copy_z(*out, *in);
        *out = vu0_sub_z(*out, vu0_float_x(gravity));
        break;
    case 1: {
        vu0_q step;
        vu0_q up;

        vu0_resize_into(step, *(vu0_q *)(hero + 0x250), -gravity);
        hero_set_ground_length(hero, &up, in, 0.0f);
        hero_set_point_height(hero, out, out, 0.0f);
        *out = vu0_add_xyz(*out, up);
        *out = vu0_add_xyz(*out, step);
        break;
    }
    case 2: {
        vu0_q step;
        vu0_q up;

        vu0_resize_into(step, *(vu0_q *)(hero + 0x270), gravity);
        hero_set_ground_length(hero, &up, in, 0.0f);
        hero_set_point_height(hero, out, out, 0.0f);
        *out = vu0_add_xyz(*out, up);
        *out = vu0_add_xyz(*out, step);
        break;
    }
    }
}
