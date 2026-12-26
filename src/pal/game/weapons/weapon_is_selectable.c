#include "common.h"
#include "names/pal/game.h"

extern void *weapon_def_get(s32 index, s32 mode);

/* Returns 1 when the weapon is not number 1 and the byte at +0x2C of its definition is zero. */
s32 weapon_is_selectable(s32 weapon)
{
    const s8 *record;

    if (weapon == 1) {
        return 0;
    }
    record = weapon_def_get(weapon, 0);
    if (record[0x2C] != 0) {
        return 0;
    }
    return 1;
}
