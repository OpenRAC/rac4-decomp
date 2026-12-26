#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 b[0x190]; } LadderStats;
extern s32 net_ladder_write_stats_and_wait(s32 arg0, LadderStats *arg1);
extern LadderStats mp_cached_stats_first[];
extern LadderStats mp_cached_stats_second[];

/* Copies a 0x190-byte stats record into the cache for the first or second local player, then
   passes it to `net_ladder_write_stats_and_wait`. */
s32 mp_ladder_write_stats(s32 arg0, s32 player, LadderStats *stats) {
    if (player == 0) {
        mp_cached_stats_first[0] = *stats;
    } else {
        mp_cached_stats_second[0] = *stats;
    }
    return net_ladder_write_stats_and_wait(player, stats);
}
