/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 active;
    s32 start;
    s32 x8;
    s32 xC;
} HoldRecord;

typedef struct {
    u8 pad0[0x4CC];
    f32 current[10];
    f32 total[10];
} HoldScore;

typedef struct {
    u8 pad0[0x1D];
    u8 hill_time_limit;
} MatchRules;

extern void *hero_list_full[];
extern HoldRecord hill_hold_timers[];
extern HoldScore match_player_stats;
extern MatchRules *match_rules;
extern void match_reward_hill_holder(s32);

/* Adds the time since the player's record started (ms to s) to both hold times, limits them to the
 * configured length, and clears the record. */
void hill_add_held_time(s32 player, s32 now)
{
    f32 msPerSecond;
    f32 elapsed;

    if (hero_list_full[player] == NULL) {
        return;
    }
    if (hill_hold_timers[player].active <= 0) {
        return;
    }
    msPerSecond = 1000.0f;
    elapsed = now - hill_hold_timers[player].start;
    match_player_stats.total[player] += elapsed / msPerSecond;
    match_player_stats.current[player] = match_player_stats.total[player];
    if (match_rules->hill_time_limit != 0) {
        f32 limit = match_rules->hill_time_limit * 30.0f;

        match_player_stats.total[player] = MAX(MIN(limit, match_player_stats.total[player]), 0.0f);
        match_player_stats.current[player] = MAX(MIN(limit, match_player_stats.current[player]), 0.0f);
    }
    match_reward_hill_holder(player);
    hill_hold_timers[player].x8 = 0;
    hill_hold_timers[player].xC = 0;
    hill_hold_timers[player].active = 0;
}
