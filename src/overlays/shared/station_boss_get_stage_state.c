#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s32 a[4]; } StageStateTable;
extern StageStateTable station_boss_stage_states[];
// Look up a value in a four-entry local table by field 0x69 minus one.
s32 station_boss_get_stage_state(u8 *obj) {
    StageStateTable t;
    u32 i;
    t = station_boss_stage_states[0];
    i = obj[0x69] - 1;
    if (i < 4)
        return t.a[i];
    return -1;
}
