#include "common.h"
#include "names/game_data.h"

extern u8 mission_reward_records[];

/* Returns the address of entry arg0 in the 0x18-byte table at `mission_reward_records`. */
void *func_004FBF78(s32 arg0) {
    return mission_reward_records + arg0 * 0x18;
}
