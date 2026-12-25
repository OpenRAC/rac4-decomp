#include "common.h"
#include "names/game.h"

/* Stores a weapon's ammo in the inventory, not below 0; the weapon number is limited to 0 to 31. */
void weapon_set_ammo(u8 *inventory, s32 weapon, s32 ammo) {
    s32 *index = &weapon;

    if (weapon >= 0x20) {
        weapon = 0x1F;
    }
    if (weapon < 0) {
        weapon = 0;
    }
    if (ammo < 0) {
        ammo = 0;
    }
    *(s16 *)(inventory + *index * 0x44 + 0xA32) = ammo;
}
