/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 lerp_float(f32 first, f32 last, f32 fraction);
extern f32 angle_approach_accel(f32 *a, f32 *b, s32 c, f32 d, f32 e, f32 f, f32 g);

// Copies the vector at arg 2, clamps wanted[1] to +/-0.5235988 and calls `angle_approach_accel` twice.
void turret_approach_aim(s32 arg0, s32 arg1, u128 *wanted, f32 *yaw, f32 *yaw_speed, f32 *pitch, f32 *pitch_speed, s32 fast, f32 rate_scale) {
    u128 copy[1];
    f32 *p;
    f32 a;
    f32 b;
    f32 k0;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 k4;
    f32 k5;
    f32 wanted_pitch;
    f32 hi;
    f32 lo;

    copy[0] = *wanted;
    p = (f32 *)copy;
    if (rate_scale < 1.0f) {
        b = rate_scale;
        a = lerp_float(b, 1.0f, 0.5f);
    } else if (1.0f < rate_scale) {
        b = lerp_float(rate_scale, 1.0f, 0.5f);
        a = rate_scale;
    } else {
        a = rate_scale;
        b = a;
    }
    if (fast != 0) {
        k0 = b * 0.004848137f;
        k1 = b * 0.019392548f;
        k2 = a * 0.023271058f;
        k3 = b * 0.0014544411f;
        k4 = b * 0.0009696274f;
        k5 = a * 0.11635529f;
        lo = -0.5235988f;
        hi = 0.5235988f;
    } else {
        k0 = b * 0.0024240685f;
        k1 = b * 0.009696274f;
        k2 = a * 0.017453294f;
        k3 = k0;
        k4 = b * 0.0019392548f;
        k5 = a * 0.14544411f;
        lo = -0.5235988f;
        hi = 0.5235988f;
    }
    wanted_pitch = p[1];
    wanted_pitch = hi < wanted_pitch ? hi : wanted_pitch;
    wanted_pitch = lo > wanted_pitch ? lo : wanted_pitch;
    p[1] = wanted_pitch;
    angle_approach_accel(pitch, pitch_speed, 0, wanted_pitch, k0, k1, k2);
    angle_approach_accel(yaw, yaw_speed, 0, p[2], k3, k4, k5);
}
