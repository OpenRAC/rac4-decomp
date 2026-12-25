#include "common.h"
#include "names/pal/levels.h"

static inline s32 stat_index(s32 index)
{
    switch (index) {
    case 0:
        return 17;
    case 1:
        return 24;
    case 2:
        return 11;
    case 3:
        return 31;
    case 4:
        return 38;
    default:
        return 17;
    }
}

/* Returns the index in a player's stat block where the given game mode's group of stats starts
   (17, 24, 11, 31 or 38; 17 for any other mode). */
s32 mp_stats_mode_block_index(s32 mode)
{
    return stat_index(mode);
}

/* Returns the stat block index of the given game mode's rating (17, 24, 11, 31 or 38; 17 for any
   other mode). */
s32 mp_stats_mode_rating_index(s32 mode)
{
    return stat_index(mode);
}
