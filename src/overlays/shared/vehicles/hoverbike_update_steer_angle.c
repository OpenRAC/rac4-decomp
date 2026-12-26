/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x1F4]; f32 steer_input; } HoverbikeVars;

extern f32 lerp_float(f32, f32, f32);

/* Eases a steering angle back to zero and turns it toward the input, within limits that depend on the input's size. */
void hoverbike_update_steer_angle(void *moby, HoverbikeVars *vars, s32 arg2, f32 *angle) {
    f32 limit;

    if (*angle > 0.0f) {
        *angle = *angle - 0.0011111111f > 0.0f ? *angle - 0.0011111111f : 0.0f;
    } else {
        *angle = *angle + 0.0011111111f < 0.0f ? *angle + 0.0011111111f : 0.0f;
    }
    if (vars->steer_input > 0.0f) {
        f32 lean;
        f32 turn;

        if (*angle > 0.0f) {
            turn = lerp_float(0.0f, 0.008333334f, vars->steer_input);
        } else {
            turn = lerp_float(0.0f, 0.0027777778f, vars->steer_input);
        }
        *angle -= turn;
        lean = vars->steer_input * -0.13333334f;
        limit = *angle > lean ? lean : *angle;
        limit = limit < -0.13333334f ? -0.13333334f : limit;
        *angle = *angle < limit ? limit : *angle;
    } else {
        f32 lean;

        *angle += lerp_float(0.0f, 0.009722223f, -vars->steer_input);
        lean = vars->steer_input * -0.40000004f;
        limit = *angle < lean ? lean : *angle;
        limit = limit > 0.40000004f ? 0.40000004f : limit;
        *angle = *angle > limit ? limit : *angle;
    }
}
