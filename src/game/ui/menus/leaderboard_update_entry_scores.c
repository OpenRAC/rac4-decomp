#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 amount;
    s32 marker_kind;
} LeaderboardEntry;

typedef struct {
    u8 f0;
    u8 f1;
} BonusGoalProgress;

extern s32 challenges_count_completed(void);

extern BonusGoalProgress bonus_goal_progress;
extern u8 level_progress_short[];
extern LeaderboardEntry leaderboard_entries_short[];

/* Updates leaderboard scores and flags in `leaderboard_entries_short` from `challenges_count_completed` and `level_progress_short` state. */
void leaderboard_update_entry_scores(void) {
    s32 v;
    s32 flags;

    v = challenges_count_completed();
    leaderboard_entries_short[7].amount += v * 0x6E;
    leaderboard_entries_short[10].amount += v * 0x21C;
    leaderboard_entries_short[11].amount += v * 0x3CA;
    if (level_progress_short[0x11D] == 0) {
        leaderboard_entries_short[6].amount += v * 0x12C;
    } else {
        leaderboard_entries_short[6].marker_kind = 1;
        leaderboard_entries_short[6].amount += bonus_goal_progress.f0 * 0x12C;
    }
    if (level_progress_short[0x1D1] == 0) {
        leaderboard_entries_short[3].amount += v * 0x190;
    } else {
        leaderboard_entries_short[3].marker_kind = 1;
        leaderboard_entries_short[3].amount += bonus_goal_progress.f1 * 0x190;
    }
    if (level_progress_short[0x1DD] == 0) {
        leaderboard_entries_short[0].amount += v * 0x1F4;
    } else {
        leaderboard_entries_short[0].marker_kind = 1;
        leaderboard_entries_short[0].amount += bonus_goal_progress.f1 * 0x1F4;
    }
    flags = level_progress_short[0xF10];
    if ((flags >> 3) & 1) {
        leaderboard_entries_short[8].marker_kind = 1;
    }
}
