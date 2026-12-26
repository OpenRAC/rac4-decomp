#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 recent_weapons[][3];

/* Returns how many recent weapon slots are filled before the first empty one for the given
   player. */
s32 recent_weapons_count(s32 player)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        if (recent_weapons[player][i] == 0) {
            return i;
        }
    }
    return 3;
}
