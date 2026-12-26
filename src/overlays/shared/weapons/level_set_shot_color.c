#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 current_level;
extern s32 current_mission;
extern s32 level_shot_color;
extern void func_00575EA0(s32);
extern s32 func_L00_00702608(s32, s32);

/* Picks the shot color for the current level (and, on one level, the mission) and passes the
   matching index on. */
void level_set_shot_color(void) {
    switch ((multiplayer_match_mode == 0 && coop_campaign_active == 1) ? current_level - 20 : current_level) {
    case 1:
        switch (func_L00_00702608((multiplayer_match_mode == 0 && coop_campaign_active == 1) ? current_level - 20 : current_level, current_mission)) {
        case 10:
        case 13: case 14: case 15: case 16:
            func_00575EA0(1);
            level_shot_color = 4;
            break;
        case 17: case 18: case 19: case 20: case 21: case 24:
            func_00575EA0(2);
            level_shot_color = 2;
            break;
        case 22: case 23: case 25: case 26: case 39:
            func_00575EA0(4);
            level_shot_color = 5;
            break;
        case 27: case 29: case 35: case 37: case 40:
            func_00575EA0(4);
            level_shot_color = 5;
            break;
        default:
            func_00575EA0(0);
            level_shot_color = 1;
            break;
        }
        break;
    case 6: case 8:
        func_00575EA0(1);
        level_shot_color = 4;
        break;
    case 7: case 10:
        func_00575EA0(2);
        level_shot_color = 2;
        break;
    case 11: case 13:
        func_00575EA0(3);
        level_shot_color = 3;
        break;
    case 14: case 15:
        func_00575EA0(4);
        level_shot_color = 5;
        break;
    default:
        func_00575EA0(0);
        level_shot_color = 1;
        break;
    }
}
