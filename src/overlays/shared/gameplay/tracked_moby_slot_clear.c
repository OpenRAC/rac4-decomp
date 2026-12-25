#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 tracked_mobys[];
extern s32 tracked_moby_times[];
extern s32 tracked_moby_ids[];

/* Zeroes the moby, time and id of one slot of the tracked moby table. */
void tracked_moby_slot_clear(s32 slot) {
    tracked_mobys[slot] = 0;
    tracked_moby_times[slot] = 0;
    tracked_moby_ids[slot] = 0;
}
