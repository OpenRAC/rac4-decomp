#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Maps a level number to a group from 0 to 4; in online play the numbers from 21 up are first
   brought down to the same range. Unlisted levels give 0. */
s32 level_get_texture_set_c(u32 level)
{
    s32 group = 0;
    u32 index = level - 1;
    if (!is_online_game && D_0021EDD8 == 1)
        index = level - 21;
    switch (index) {
    case 0:
    case 1:
    case 3:
    case 4:
        group = 0;
        break;
    case 5:
    case 7:
        group = 1;
        break;
    case 6:
    case 9:
        group = 2;
        break;
    case 10:
    case 12:
        group = 3;
        break;
    case 13:
    case 14:
        group = 4;
        break;
    }
    return group;
}
