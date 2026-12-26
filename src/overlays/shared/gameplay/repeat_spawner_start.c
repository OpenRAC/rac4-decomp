#include "common.h"
#include "names/levels.h"

// If pvar+0x1C is free, store arg1/arg2 there, set the flags and call `moby_set_state_level`(moby, 1, -1).

typedef struct RepeatSpawnerVars {
    char _p0[0x1C];
    s32 f1C;
    s32 f20;
    char _p24[0x28 - 0x24];
    u8 is_running;
} RepeatSpawnerVars;

typedef struct Moby {
    char _p0[0x30];
    u8 f30;
    char _p31[0xAC - 0x31];
    RepeatSpawnerVars *fAC;
} Moby;

extern void moby_set_state_level(Moby *arg0, s32 arg1, s32 arg2);

/* Starts the spawner when it is free: stores the two arguments it spawns with, marks it running
   and puts it in state 1. Returns 1 when it started. */
s32 repeat_spawner_start(Moby *moby, s32 arg1, s32 arg2) {
    RepeatSpawnerVars *pvars = moby->fAC;

    if (pvars->f1C == 0) {
        moby->f30 = 0xFF;
        pvars->f1C = arg1;
        pvars->f20 = arg2;
        pvars->is_running = 1;
        moby_set_state_level(moby, 1, -1);
        return 1;
    }
    return 0;
}
