#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

void *local_hero_get_pal(s32 context);

/* Returns a tenth of the value at +0x2F24 (probably maximum health) of the hero the unit heals,
   at least 1. */
s32 heal_unit_get_heal_amount(void *object)
{
    s32 value;

    value = (s32)(*(f32 *)((u8 *)local_hero_get_pal(*(s32 *)((u8 *)*(void **)((u8 *)object + 0xAC) + 0x10)) + 0x2F24) * 0.1f);
    return value <= 0 ? 1 : value;
}
