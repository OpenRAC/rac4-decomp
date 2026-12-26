#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    f32 f20;
    f32 f24;
} State;

extern f32 math_approach_accel(f32 *pos, f32 *vel, f32 target, f32 step, f32 accel, f32 max_speed);

/* Advance the position toward target and lower the cached bound if needed. */
s32 walker_set_ride_height(void *unused, State *state, f32 target, f32 speed, f32 cap)
{
    f32 value;
    f32 limit;

    if (target == state->f18)
        return 0;

    math_approach_accel(&state->f18, &state->f20, target, cap, cap, speed);
    value = state->f14 + state->f18;
    limit = state->f24;
    if (value < limit)
        state->f24 = value;
    return 1;
}
