#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int weapon_level_entry_ids[][10];
/* Returns the weapon's table entry for the level, the weapon number itself for level -1, and 0
   for a level out of range. */
int weapon_get_level_entry_id(int weapon, int level)
{
    if ((unsigned)(level + 1) > 10)
        return 0;
    if (level == -1)
        return weapon;
    return weapon_level_entry_ids[weapon][level];
}
