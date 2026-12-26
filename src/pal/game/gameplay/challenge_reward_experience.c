/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 a;
    s32 pad[3];
} ChallengeRewardEntry;

typedef struct {
    ChallengeRewardEntry e[64];
    s32 x400;
    s32 x404;
} ChallengeRewardTable;

typedef struct {
    s32 a;
    s32 pad[2];
} ChallengeEarnings;

typedef struct {
    ChallengeEarnings e[64];
    s32 pad;
} LevelChallengeEarnings;

extern s32 current_level;
s32 current_challenge_index = 0;
extern ChallengeRewardTable challenge_reward_table;
extern LevelChallengeEarnings level_progress[];
extern s32 game_is_challenge_mode(void);
extern s32 reward_apply_falloff(s32, f32, f32, f32, f32);

/* Returns the experience an object is worth: its value at +0xB6, reduced once the current
   challenge has already paid out, and adds it to that challenge's total. In challenge mode
   returns the full value. */
s32 challenge_reward_experience(u8 *moby) {
    s32 r;
    s32 earned;

    if (game_is_challenge_mode() != 0) {
        return *(u16 *)(moby + 0xB6);
    }
    earned = level_progress[(current_level - 1) % 20].e[current_challenge_index].a;
    r = reward_apply_falloff(*(u16 *)(moby + 0xB6), (f32)earned, (f32)challenge_reward_table.e[current_challenge_index].a,
                      (f32)challenge_reward_table.x400 / 100.0f, (f32)challenge_reward_table.x404 / 100.0f);
    level_progress[(current_level - 1) % 20].e[current_challenge_index].a += r;
    return r;
}
