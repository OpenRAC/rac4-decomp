#include "common.h"
#include "names/game.h"

/* Maps a weapon id (1 to 8, or 15) to its column 0 to 8 in the per-weapon kill counters; -1 for
   any other. */
s32 weapon_get_stat_column(u32 weapon_id)
{
    s32 column = -1;
    switch (weapon_id) {
    case 1:
        column = 0;
        break;
    case 2:
        column = 1;
        break;
    case 3:
        column = 2;
        break;
    case 4:
        column = 3;
        break;
    case 5:
        column = 4;
        break;
    case 6:
        column = 5;
        break;
    case 7:
        column = 6;
        break;
    case 15:
        column = 7;
        break;
    case 8:
        column = 8;
        break;
    }
    return column;
}
