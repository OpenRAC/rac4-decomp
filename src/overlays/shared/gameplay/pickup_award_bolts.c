#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 player_progress[];
extern s32 mission_accuracy_stats_short[];
// Add the object's +0x4C amount to two running totals.
void pickup_award_bolts(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);
    player_progress[0] += *(s32 *)(p + 0x4C);
    mission_accuracy_stats_short[2] += *(s32 *)(p + 0x4C);
}
