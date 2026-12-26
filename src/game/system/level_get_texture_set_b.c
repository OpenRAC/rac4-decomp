#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Maps an index (from 1, or from 21 when `is_online_game` is 0 and D_0021EDD8 is 1) to a group from 0 to 4. */
s32 level_get_texture_set_b(s32 arg0)
{
    s32 index = arg0 - 1;

    if (is_online_game == 0 && D_0021EDD8 == 1) {
        index = arg0 - 21;
    }
    switch (index) {
    case 0:
    case 1:
    case 3:
    case 4:
        return 0;
    case 5:
    case 7:
        return 1;
    case 6:
    case 9:
        return 2;
    case 10:
    case 12:
        return 3;
    case 13:
    case 14:
        return 4;
    }
    return 0;
}
