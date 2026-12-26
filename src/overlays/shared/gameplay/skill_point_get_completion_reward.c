#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char skill_point_completion_rewards[];
/* Returns the word of the 20-entry table at `skill_point_completion_rewards` for the index modulo 20. */
s32 skill_point_get_completion_reward(s32 level) {
    return (*(s32 *)((u8 *)(((s32)skill_point_completion_rewards + ((level % 20) * 4))) + 0));
}
