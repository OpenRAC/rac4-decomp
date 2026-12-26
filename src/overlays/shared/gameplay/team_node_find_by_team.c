#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 *moby_array_start_short;
extern u8 *moby_array_end_short;

/* Returns the first moby of class 0x266E whose first pvar byte, probably its team, equals the
   argument, or NULL. */
u8 *team_node_find_by_team(s32 team) {
    u8 *moby;
    u8 *result = 0;

    for (moby = moby_array_start_short; moby < moby_array_end_short; moby += 0x100) {
        if (*(s16 *)(moby + 0xBC) == 0x266E && *(u8 **)(moby + 0xAC) != 0 &&
            **(u8 **)(moby + 0xAC) == team) {
            result = moby;
            break;
        }
    }
    return result;
}
