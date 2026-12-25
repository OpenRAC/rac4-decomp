#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct {
    s32 x[100];
} LadderStats;

typedef struct {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0xA4 - 0x38];
} Slot_00777640;

extern LadderStats mp_cached_stats_first;
extern LadderStats mp_cached_stats_second;
extern Slot_00777640 online_session_state[];
s32 mp_cached_stats_first_id = 0;
s32 mp_cached_stats_second_id = 0;
extern s32 func_0015BEE8(s32, s32, LadderStats *);

/* Reads the stats of account id for local player 0 or 1 into stats, using the cached copy when the
   id matches and caching the local player's own stats. Returns the lookup result. */
s32 func_L00_00772630(s32 arg0, s32 account_id, s32 player, LadderStats *stats) {
    s32 result;

    if (player == 0 && account_id == mp_cached_stats_first_id) {
        *stats = mp_cached_stats_first;
        return 1;
    }
    if (player == 1 && account_id == mp_cached_stats_second_id) {
        *stats = mp_cached_stats_second;
        return 1;
    }
    result = func_0015BEE8(account_id, player, stats);
    if (player == 0 && result == 1 && account_id == online_session_state[0].x34) {
        mp_cached_stats_first = *stats;
        mp_cached_stats_first_id = online_session_state[0].x34;
    } else if (player == 1 && result == 1 && account_id == online_session_state[1].x34) {
        mp_cached_stats_second = *stats;
        mp_cached_stats_second_id = online_session_state[1].x34;
    }
    return result;
}
