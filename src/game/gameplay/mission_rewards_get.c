#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 w[6];
} RewardRecord;

extern RewardRecord *mission_rewards_find(s32, s32);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern s32 current_level;
extern s32 current_challenge_index;
extern u8 level_progress[];

/* Copies up to two 24-byte reward records of a mission to rewards and returns how many. Without
   include_completed, a mission already marked in the level progress gives none; a negative level
   or mission means the current one. */
s32 mission_rewards_get(RewardRecord *rewards, s32 level, s32 mission, s32 include_completed)
{
    s32 count = 0;
    char *info;
    s32 i;

    if (level < 0 || mission < 0) {
        level = current_level;
        mission = current_challenge_index;
    }
    if (!include_completed && level_progress[mission * 12 + ((level - 1) % 20) * 0x304 + 9]) {
        goto out;
    }
    info = challenge_def_get(challenge_id_get(level, mission));
    for (i = 0; i < 9 && count < 2; i++) {
        if (i == 0 && *(s32 *)(info + 0x24)) {
            rewards[count] = *mission_rewards_find(0, *(s32 *)(info + 0x24));
            count++;
        } else if (i == 1 && *(u8 *)(info + 0x31)) {
            rewards[count] = *mission_rewards_find(1, *(u8 *)(info + 0x31));
            count++;
        } else if (i == 5 && *(s32 *)(info + 0x28)) {
            rewards[count] = *mission_rewards_find(5, *(s32 *)(info + 0x28));
            count++;
        }
    }
out:
    return count;
}
