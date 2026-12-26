/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern f32 hoverbike_strafe_direction[];

/* Moves the sideways speed *strafe_speed towards 1/6, -1/6 or 0 by the sign of the strafe input,
   accelerating faster when the turn rate opposes it. */
void hoverbike_update_strafe_speed(void *a0, u8 *vars, void *a2, f32 *strafe_speed)
{
    f32 x;
    f32 step;
    f32 v;

    x = *(f32 *)(vars + 0x1C8);
    step = 0.00240000011f;
    if (x != 0.0f && x * *strafe_speed < 0.0f) {
        step = 0.00600000005f;
    }
    if (hoverbike_strafe_direction[0] < 0.0f) {
        v = *strafe_speed;
        if (v > 0.200000018f) {
            *strafe_speed = MAX(v - 0.00480000023f, 0.200000018f);
            return;
        }
        if (v < 0.0f) {
            *strafe_speed = v + step;
        }
        *strafe_speed = MIN(*strafe_speed + 0.0100000007f, 0.200000018f);
    } else if (hoverbike_strafe_direction[0] > 0.0f) {
        v = *strafe_speed;
        if (v < -0.200000018f) {
            *strafe_speed = MIN(v + 0.00480000023f, -0.200000018f);
            return;
        }
        if (v > 0.0f) {
            *strafe_speed = v - step;
        }
        *strafe_speed = MAX(*strafe_speed - 0.0100000007f, -0.200000018f);
    } else if (*strafe_speed > 0.0f) {
        *strafe_speed = MAX(*strafe_speed - step, 0.0f);
    } else {
        *strafe_speed = MIN(*strafe_speed + step, 0.0f);
    }
}
