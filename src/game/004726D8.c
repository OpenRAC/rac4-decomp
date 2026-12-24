#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

/* A random point around the origin, at a distance between min and max. */
void func_004726D8(vu0_q *point, f32 min, f32 max) {
    f32 length = func_004725D8(min, max);
    f32 turn = func_00472690();
    f32 tilt = func_00472690();
    s32 vf15;
    f32 pair[2];
    f32 sin_turn, cos_turn, sin_tilt, cos_tilt;

    vu0_sin_cos(turn, pair, vf15);
    sin_turn = pair[0];
    cos_turn = pair[1];
    vu0_sin_cos(tilt, pair, vf15);
    sin_tilt = pair[0];
    cos_tilt = pair[1];
    *point = vu0_join(vu0_quad_floats(cos_turn * sin_tilt * length, sin_turn * sin_tilt * length), vu0_z_and_zero(cos_tilt * length));
}
