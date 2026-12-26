#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s32 a[4]; } StageStateTable;
extern StageStateTable station_boss_stage_states[];
extern void station_boss_enter_state(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// Picks an entry of a local copy of the `station_boss_stage_states` table by mode (or field 0x69 when mode is -1) and passes it to `station_boss_enter_state`.
void station_boss_enter_stage_state(u8 *moby, s32 mode) {
    StageStateTable states;
    u32 index;
    u32 selected;
    selected = moby[0x69];
    if (mode != -1)
        selected = mode;
    states = station_boss_stage_states[0];
    index = selected - 1;
    if (index < 4)
        station_boss_enter_state(moby, states.a[index], mode, 0);
}
