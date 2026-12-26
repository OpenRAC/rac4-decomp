#include "common.h"
#include "names/game.h"

extern s32 bonus_goal_try_award(s32, s32, s32 *);
/* Count the enabled resource flags. */
int bonus_goal_count_earned(void)
{
    int n = 0;
    if (bonus_goal_try_award(0x26FA, 0, 0))
        n++;
    if (bonus_goal_try_award(0x26FB, 0, 0))
        n++;
    if (bonus_goal_try_award(0x26FC, 0, 0))
        n++;
    if (bonus_goal_try_award(0x26FD, 0, 0))
        n++;
    if (bonus_goal_try_award(0x26FE, 0, 0))
        n++;
    if (bonus_goal_try_award(0x2716, 0, 0))
        n++;
    return n;
}
