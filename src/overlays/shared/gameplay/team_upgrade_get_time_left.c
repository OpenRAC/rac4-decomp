#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 level_game_time_view[];
#define D_00172378 (D_00172378_[0])
s32 team_upgrade_cooldown_start_times[2] __attribute__((section(".sdata"))) = {0, 0};
/* Returns how much of a 2000-tick period is left since the start time stored for this index,
   clamped to 0..2000; 0 when no start time is stored. */
s32 team_upgrade_get_time_left(s32 index) {
    s32 time_left = 2000 - (level_game_time - team_upgrade_cooldown_start_times[index]);
    if (team_upgrade_cooldown_start_times[index] == 0 || time_left < 0) {
        time_left = 0;
    }
    if (time_left > 2000) {
        time_left = 2000;
    }
    if (time_left < 0) {
        time_left = 0;
    }
    return time_left;
}
