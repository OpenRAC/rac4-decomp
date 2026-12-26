#include "common.h"
#include "names/level_41.h"
#include "names/resident_data.h"

extern s32 level_game_time[];
s32 team_upgrade_player_use_times[4] __attribute__((section(".sdata"))) = {0};

/* Tests whether the entry has a timestamp within the last 2000 ticks. */
s32 func_L41_0040DE98(s32 index) {
    s32 *entry = team_upgrade_player_use_times + index;
    s32 now = level_game_time[0];
    s32 time = *entry;
    s32 elapsed = now - time;

    if (time == 0 || elapsed > 2000) {
        return 0;
    }
    return 1;
}
