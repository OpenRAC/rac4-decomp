#include "common.h"
#include "names/pal/levels.h"

/* Returns true when the hero's item slot holds weapon 17 or 18. From rac3-decomp's func_L39_006319D8. */
s32 hero_slot_has_weapon_17_or_18(char *hero, s32 slot) {
    char *slot_base = hero + slot * 80;
    s32 weapon_id = (*(s32 *)(slot_base + 8980) == 2) ? *(s32 *)(slot_base + 8984) : -1;
    return weapon_id == 17 || weapon_id == 18;
}
