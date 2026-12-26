#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_006C1008(s32);
extern void func_L00_005DA5D8(s32, s32);
extern s32 func_L00_00702608(s32, s32);
extern void reward_record_apply(u8 *arg0);
extern void reward_items_grant(u8 *p);
extern s32 current_level;
s32 current_mission = 0;
extern u8 level_progress_short[];

/* On a mission not yet completed, looks up its reward record and grants the items in it. */
void mission_grant_rewards(void) {
    s32 level = current_level;
    s32 mission = current_mission;
    s32 flags = level_progress_short[mission * 12 + ((level - 1) % 20) * 0x304 + 8];

    if (((flags >> 2) & 1) == 0) {
        u8 *reward = (u8 *)func_006C1008(func_L00_00702608(level, mission));

        reward_record_apply(reward + 0x2C);
        reward_items_grant(reward + 0x50);
        func_L00_005DA5D8(0, -1);
    }
}
