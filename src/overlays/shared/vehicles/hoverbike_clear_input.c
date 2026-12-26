#include "common.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
extern void math_velocity_approach_accel(void *, f32, f32, f32, f32);
extern f32 hoverbike_work[];
/* Lets the turn rate fall back to zero and clears the input, for a hoverbike with no one
   steering. Returns 0, no buttons. */
s32 hoverbike_clear_input(s32 moby, u8 *vars) {
    math_velocity_approach_accel(vars + 0x1C8, 0.0f, 0.0014544411f, 0.0014544411f, 0.14544411f);
    hoverbike_work[12] = 0.0f;
    hoverbike_work[13] = 0.0f;
    hoverbike_work[14] = 0.0f;
    hoverbike_work[15] = 0.0f;
    hoverbike_work[16] = 0.0f;
    hoverbike_work[17] = 0.0f;
    *(f32 *)(vars + 0x1F0) = 0.0f;
    *(f32 *)(vars + 0x1F4) = 0.0f;
    return 0;
}
