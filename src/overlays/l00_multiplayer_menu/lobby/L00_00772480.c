#include "common.h"
#include "names/level_00.h"

typedef struct { u8 b[0x190]; } LadderStats;
extern void func_0015BA20(s32 arg0, LadderStats *arg1);
extern LadderStats mp_cached_stats_first[];
extern LadderStats mp_cached_stats_second[];

/* Copies a 0x190-byte stats record into the cache for the first or second local player, then
   passes it to func_0015BA20. */
void func_L00_00772480(s32 arg0, s32 player, LadderStats *stats) {
    if (player == 0) {
        mp_cached_stats_first[0] = *stats;
    } else {
        mp_cached_stats_second[0] = *stats;
    }
    func_0015BA20(player, stats);
}
