#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

void projectile_lead_target();                              /* extern */

/* Runs the target leading routine with the difficulty level capped at the fourth argument, then
   restores it. */
void projectile_lead_target_capped(s32 unused0, s32 unused1, s32 unused2, s32 max_difficulty) {
    s32 saved_difficulty;

    saved_difficulty = game_difficulty;
    if (max_difficulty < saved_difficulty) {
        game_difficulty = max_difficulty;
    }
    projectile_lead_target();
    game_difficulty = saved_difficulty;
}
