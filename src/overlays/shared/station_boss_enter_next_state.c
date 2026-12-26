#include "common.h"
#include "names/levels.h"

// Release the handle at pvar+0x74C with `station_boss_enter_state`, or call `station_boss_enter_stage_state` when there is none.

typedef struct StationBossVars {
    char _p0[0x74C];
    s32 pending_state;
} StationBossVars;

typedef struct StationBossMoby {
    char _p0[0xAC];
    StationBossVars *vars;
} StationBossMoby;

extern void station_boss_enter_state(StationBossMoby *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void station_boss_enter_stage_state(StationBossMoby *arg0, s32 arg1);

void station_boss_enter_next_state(StationBossMoby *moby) {
    StationBossVars *vars = moby->vars;

    if (vars->pending_state != -1) {
        station_boss_enter_state(moby, vars->pending_state, -1, 0);
        vars->pending_state = -1;
    } else {
        station_boss_enter_stage_state(moby, -1);
    }
}
