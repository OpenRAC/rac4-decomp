#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 gui_context_current(void);
extern s32 recent_weapons[][3];

/* Returns how many recent weapon slots are filled before the first empty one for the current
   player. */
s32 recent_weapons_count_current(void)
{
    s32 player = gui_context_current();
    s32 i;
    for (i = 0; i < 3; i++) {
        if (recent_weapons[player][i] == 0) {
            return i;
        }
    }
    return 3;
}
