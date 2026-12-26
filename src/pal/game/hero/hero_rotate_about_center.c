/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/pal/game.h"

extern void moby_rotate_about_point(s32, vu0_q, f32, f32, f32);

/* Rotates the hero by three angles about a point 0.6 above his position. */
void hero_rotate_about_center(s32 hero, f32 angle_x, f32 angle_y, f32 angle_z) {
    moby_rotate_about_point(hero, vu0_set_z(vu0_zero(), vu0_scalar(0x3F19999A)), angle_x, angle_y, angle_z);
}
