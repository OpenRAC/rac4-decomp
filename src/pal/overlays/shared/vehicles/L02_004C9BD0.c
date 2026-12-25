/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x1F4]; f32 f1F4; } Vars;

extern f32 func_00475FB0(f32, f32, f32);

/* Eases a steering angle back to zero and turns it toward the input, within limits that depend on the input's size. */
void func_L02_004C9BD0(void *moby, Vars *vars, s32 arg2, f32 *angle) {
    f32 limit;

    if (*angle > 0.0f) {
        *angle = *angle - 0.0016000001f > 0.0f ? *angle - 0.0016000001f : 0.0f;
    } else {
        *angle = *angle + 0.0016000001f < 0.0f ? *angle + 0.0016000001f : 0.0f;
    }
    if (vars->f1F4 > 0.0f) {
        f32 lean;
        f32 turn;

        if (*angle > 0.0f) {
            turn = func_00475FB0(0.0f, 0.012f, vars->f1F4);
        } else {
            turn = func_00475FB0(0.0f, 0.004f, vars->f1F4);
        }
        *angle -= turn;
        lean = vars->f1F4 * -0.16000001f;
        limit = *angle > lean ? lean : *angle;
        limit = limit < -0.16000001f ? -0.16000001f : limit;
        *angle = *angle < limit ? limit : *angle;
    } else {
        f32 lean;

        *angle += func_00475FB0(0.0f, 0.014f, -vars->f1F4);
        lean = vars->f1F4 * -0.48000002f;
        limit = *angle < lean ? lean : *angle;
        limit = limit > 0.48000002f ? 0.48000002f : limit;
        *angle = *angle > limit ? limit : *angle;
    }
}
