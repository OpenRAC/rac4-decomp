#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 tracked_mobys[];
extern s32 tracked_moby_times[];
extern s32 tracked_moby_ids[];
extern s32 game_frame_count;

// Record the entry for index: the first value, the current `game_frame_count` and the
// second value in three parallel tables.
void tracked_moby_slot_set(s32 index, s32 value_a, s32 value_b) {
    tracked_mobys[index] = value_a;
    tracked_moby_times[index] = game_frame_count;
    tracked_moby_ids[index] = value_b;
}
