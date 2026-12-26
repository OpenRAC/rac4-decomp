#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 mission_reward_records[];

/* Returns the entry of `mission_reward_records` with the given index. */
void *mission_rewards_get_by_index(s32 arg0) {
    return mission_reward_records + arg0 * 0x18;
}
