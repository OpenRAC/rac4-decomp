#include "common.h"
#include "names/game.h"

/* Returns a weapon's upgrade level from the inventory. */
s16 weapon_get_level(s32 inventory, s32 weapon) {
    return *(s16 *)(inventory + weapon * 0x44 + 0xA30);
}
