#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 current_level;
extern s32 current_mission;
extern s32 level_shot_color;
extern void func_00575EA0(s32);
extern s32 func_L00_00702608(s32, s32);

/* Picks the shot color for the current level (and, on one level, the mission) and passes the
   matching index on. */
void func_L01_004FB2A8(void) {
    switch ((D_0021E824 == 0 && D_0021E828 == 1) ? current_level - 20 : current_level) {
    case 1:
        switch (func_L00_00702608((D_0021E824 == 0 && D_0021E828 == 1) ? current_level - 20 : current_level, current_mission)) {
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
