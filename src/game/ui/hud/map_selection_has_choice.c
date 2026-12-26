#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x16C];
    s32 flags16C;
} Record;

extern Record map_views[];

/* Returns 1 when the word at 0x16C of a player's map view is not negative. */
s32 map_selection_has_choice(s32 player)
{
    s32 result;

    if (~map_views[player].flags16C < 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
