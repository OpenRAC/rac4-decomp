#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* A random point around the origin, at a distance between min and max. */
void vector_random_in_shell(vu0_q *point, f32 min, f32 max) {
    f32 radius = rand_range(min, max);
    f32 turn = rand_angle();
    f32 tilt = rand_angle();
    s32 vf15;
    f32 pair[2];
    f32 sin_turn, cos_turn, sin_tilt, cos_tilt;

    vu0_sin_cos(turn, pair, vf15);
    sin_turn = pair[0];
    cos_turn = pair[1];
    vu0_sin_cos(tilt, pair, vf15);
    sin_tilt = pair[0];
    cos_tilt = pair[1];
    *point = vu0_join(vu0_quad_floats(cos_turn * sin_tilt * radius, sin_turn * sin_tilt * radius), vu0_z_and_zero(cos_tilt * radius));
}
