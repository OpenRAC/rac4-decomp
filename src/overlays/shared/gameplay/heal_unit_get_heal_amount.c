#include "common.h"
#include "names/levels.h"

extern u8 *func_006658C0(s32);

/* Returns a tenth of the value at +0x2F24 (probably maximum health) of the hero the unit heals,
   at least 1. */
s32 heal_unit_get_heal_amount(u8 *moby) {
    s32 amount = *(f32 *)(func_006658C0(*(s32 *)(*(u8 **)(moby + 0xAC) + 0x10)) + 0x2F24) * 0.1f;
    return amount > 0 ? amount : 1;
}
