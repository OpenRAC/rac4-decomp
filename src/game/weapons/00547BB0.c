#include "common.h"

extern int D_003DDE48[][10];
/* Returns the weapon's table entry for the level, the weapon number itself for level -1, and 0
   for a level out of range. */
int func_00547BB0(int weapon, int level)
{
    if ((unsigned)(level + 1) > 10)
        return 0;
    if (level == -1)
        return weapon;
    return D_003DDE48[weapon][level];
}
