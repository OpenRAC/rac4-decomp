#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern s32 moby_is_dead_or_excluded_pal(void *);

/* Returns the target stored in slot index of the list at vars+0x20 if the test on it returns
   zero (probably it is still valid), else 0. */
s32 beam_weapon_get_target(void *object, s32 index)
{
    s32 *base;
    s32 *slot;
    s32 result;

    result = 0;
    base = (s32 *)((u8 *)*(void **)((u8 *)object + 0xAC) + 0x20);
    slot = base + index;
    if (moby_is_dead_or_excluded_pal((void *)*slot) == 0) {
        result = *slot;
    }
    return result;
}
