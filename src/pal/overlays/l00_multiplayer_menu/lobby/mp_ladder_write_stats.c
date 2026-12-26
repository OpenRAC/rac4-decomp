#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 x[100];
} Blk;

extern Blk mp_cached_stats_first;
extern Blk mp_cached_stats_second;
extern s32 net_ladder_write_stats_and_wait(s32, Blk *);

/* Copies a 0x64-byte stats record into the cache for the first or second local player, then
   passes it to `net_ladder_write_stats_and_wait`. */
s32 mp_ladder_write_stats(s32 arg0, s32 which, Blk *src) {
    if (which == 0) {
        mp_cached_stats_first = *src;
    } else {
        mp_cached_stats_second = *src;
    }
    return net_ladder_write_stats_and_wait(which, src);
}
