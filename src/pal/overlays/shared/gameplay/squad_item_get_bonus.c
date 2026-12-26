#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 squad_get(void);

/* Returns the bonus for upgrade index: 0 if it is not owned, else a level multiplier from 1 to 8
   scaled by 1, 3, 5 or 10 depending on the index. */
f32 squad_item_get_bonus(s32 selector)
{
    u8 *context;
    f32 tier;

    context = (u8 *)squad_get();
    if (((u8 *)((u32)context + (u32)selector))[0x1F4] == 0)
        return 0.0f;

    tier = 1.0f;
    if (context[0x204] != 0)
        tier = 8.0f;
    else if (context[0x203] != 0)
        tier = 7.0f;
    else if (context[0x202] != 0)
        tier = 6.0f;
    else if (context[0x201] != 0)
        tier = 5.0f;
    else if (context[0x200] != 0)
        tier = 4.0f;
    else if (context[0x1FF] != 0)
        tier = 3.0f;
    else if (context[0x1FE] != 0)
        tier = 2.0f;

    if (selector == 1)
        return tier;
    if (selector == 3)
        return tier * 3.0f;
    if (selector == 2)
        return tier * 5.0f;
    if (selector == 4)
        return tier * 5.0f;
    if (selector == 5)
        return tier * 10.0f;
    return 0.0f;
}
