/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 index;
    u8 pad04[0xC];
    f32 progress;
    f32 initialZ;
    u8 direction;
    u8 pad19[7];
    s32 group;
    s32 wave;
    s32 timer;
    u8 active;
    u8 pending;
    u8 step;
} SpawnerVars;

typedef struct {
    u8 pad00[0x18];
    f32 z;
    u8 pad1C[0x14];
    u8 marker;
    u8 pad31[0x7B];
    SpawnerVars *state;
} SpawnerMoby;

/* Starts a wave on an idle spawner: stores the two arguments (group and wave), resets its timer,
   step and flags and keeps it updating at any distance. Returns 0 when one is already running. */
s32 wave_spawner_start_l05(SpawnerMoby *spawner, s32 group, s32 wave)
{
    SpawnerVars *vars = spawner->state;

    if (vars->group != 0)
        return 0;

    spawner->marker = 0xFF;
    vars->group = group;
    vars->wave = wave;
    vars->active = 1;
    vars->pending = 0;
    vars->direction = 0;
    vars->timer = 0;
    vars->step = 0;
    return 1;
}
