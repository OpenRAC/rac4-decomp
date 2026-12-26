/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct { u8 pad0[0x1F4]; f32 steer_input; } HoverbikeVars;

extern f32 lerp_float_pal(f32, f32, f32);

/* Eases a steering angle back to zero and turns it toward the input, within limits that depend on the input's size. */
void hoverbike_update_steer_angle(void *moby, HoverbikeVars *vars, s32 arg2, f32 *angle) {
    f32 limit;

    if (*angle > 0.0f) {
        *angle = *angle - 0.0016000001f > 0.0f ? *angle - 0.0016000001f : 0.0f;
    } else {
        *angle = *angle + 0.0016000001f < 0.0f ? *angle + 0.0016000001f : 0.0f;
    }
    if (vars->steer_input > 0.0f) {
        f32 lean;
        f32 turn;

        if (*angle > 0.0f) {
            turn = lerp_float_pal(0.0f, 0.012f, vars->steer_input);
        } else {
            turn = lerp_float_pal(0.0f, 0.004f, vars->steer_input);
        }
        *angle -= turn;
        lean = vars->steer_input * -0.16000001f;
        limit = *angle > lean ? lean : *angle;
        limit = limit < -0.16000001f ? -0.16000001f : limit;
        *angle = *angle < limit ? limit : *angle;
    } else {
        f32 lean;

        *angle += lerp_float_pal(0.0f, 0.014f, -vars->steer_input);
        lean = vars->steer_input * -0.48000002f;
        limit = *angle < lean ? lean : *angle;
        limit = limit > 0.48000002f ? 0.48000002f : limit;
        *angle = *angle > limit ? limit : *angle;
    }
}
