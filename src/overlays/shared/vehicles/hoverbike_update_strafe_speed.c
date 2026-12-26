/* cflags: -ffast-math */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern f32 hoverbike_strafe_direction[];

static __inline__ f32 max_f32(f32 a, f32 b)
{
    return a < b ? b : a;
}

static __inline__ f32 min_f32(f32 a, f32 b)
{
    return a > b ? b : a;
}

/* Moves the sideways speed *strafe_speed towards 1/6, -1/6 or 0 by the sign of the strafe input,
   accelerating faster when the turn rate opposes it. */
void hoverbike_update_strafe_speed(void *a0, u8 *vars, void *a2, f32 *strafe_speed)
{
    f32 turn_rate;
    f32 step;
    f32 speed;

    turn_rate = *(f32 *)(vars + 0x1C8);
    step = 0.001666666707f;
    if (turn_rate != 0.0f && turn_rate * *strafe_speed < 0.0f) {
        step = 0.004166666884f;
    }
    if (hoverbike_strafe_direction[0] < 0.0f) {
        speed = *strafe_speed;
        if (speed > 0.1666666716f) {
            *strafe_speed = max_f32(speed - 0.003333333414f, 0.1666666716f);
            return;
        }
        if (speed < 0.0f) {
            *strafe_speed = speed + step;
        }
        *strafe_speed = min_f32(*strafe_speed + 0.006944444496f, 0.1666666716f);
    } else if (hoverbike_strafe_direction[0] > 0.0f) {
        speed = *strafe_speed;
        if (speed < -0.1666666716f) {
            *strafe_speed = min_f32(speed + 0.003333333414f, -0.1666666716f);
            return;
        }
        if (speed > 0.0f) {
            *strafe_speed = speed - step;
        }
        *strafe_speed = max_f32(*strafe_speed - 0.006944444496f, -0.1666666716f);
    } else if (*strafe_speed > 0.0f) {
        *strafe_speed = max_f32(*strafe_speed - step, 0.0f);
    } else {
        *strafe_speed = min_f32(*strafe_speed + step, 0.0f);
    }
}
