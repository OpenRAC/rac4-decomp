/* cflags: @ee29 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 kind;
    s32 index;
    u8 pad8[0x10];
} MissionReward;

extern MissionReward mission_reward_records[];

/* Find the record with both keys or return the table's first record. */
MissionReward *mission_rewards_find(s32 arg0, s32 arg1) {
    MissionReward *entry = mission_reward_records;
    MissionReward *end = entry + 30;

    do {
        if (entry->kind == arg0 && entry->index == arg1) {
            return entry;
        }
        entry++;
    } while ((s32)entry < (s32)end);
    return mission_reward_records;
}
