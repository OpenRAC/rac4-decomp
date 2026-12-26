#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

extern vu0_q projectile_lead_target(s32, s32, vu0_q, f32, f32);

/* Runs the target leading routine with the difficulty level capped at the fourth argument, then
   restores it. */
vu0_q projectile_lead_target_capped(s32 from, s32 to, vu0_q velocity, s32 max_difficulty, f32 scale, f32 speed) {
    s32 saved_difficulty;
    vu0_q lead;

    saved_difficulty = game_difficulty;
    if (max_difficulty < saved_difficulty) {
        game_difficulty = max_difficulty;
    }
    lead = projectile_lead_target(from, to, velocity, scale, speed);
    game_difficulty = saved_difficulty;
    return lead;
}
