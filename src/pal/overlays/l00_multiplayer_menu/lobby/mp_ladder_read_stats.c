#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 x[100];
} LadderStats;

typedef struct {
    u8 pad0[0x34];
    s32 account_id;
    u8 pad38[0xA4 - 0x38];
} OnlineSession;

extern LadderStats mp_cached_stats_first;
extern LadderStats mp_cached_stats_second;
extern OnlineSession online_session_state_pal[];
s32 mp_cached_stats_first_id = 0;
s32 mp_cached_stats_second_id = 0;
extern s32 net_ladder_read_stats_and_wait(s32, s32, LadderStats *);

/* Reads the stats of account id for local player 0 or 1 into stats, using the cached copy when the
   id matches and caching the local player's own stats. Returns the lookup result. */
s32 mp_ladder_read_stats(s32 arg0, s32 account_id, s32 player, LadderStats *stats) {
    s32 result;

    if (player == 0 && account_id == mp_cached_stats_first_id) {
        *stats = mp_cached_stats_first;
        return 1;
    }
    if (player == 1 && account_id == mp_cached_stats_second_id) {
        *stats = mp_cached_stats_second;
        return 1;
    }
    result = net_ladder_read_stats_and_wait(account_id, player, stats);
    if (player == 0 && result == 1 && account_id == online_session_state_pal[0].account_id) {
        mp_cached_stats_first = *stats;
        mp_cached_stats_first_id = online_session_state_pal[0].account_id;
    } else if (player == 1 && result == 1 && account_id == online_session_state_pal[1].account_id) {
        mp_cached_stats_second = *stats;
        mp_cached_stats_second_id = online_session_state_pal[1].account_id;
    }
    return result;
}
