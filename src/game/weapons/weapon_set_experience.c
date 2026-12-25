#include "common.h"
#include "names/game.h"

/* Stores a weapon's experience in the inventory, not below 0. */
void weapon_set_experience(u8 *inventory, s32 weapon, s32 experience) {
    s32 *index = &weapon;

    if (weapon >= 0x20) {
        weapon = 0x1F;
    }
    if (weapon < 0) {
        weapon = 0;
    }
    if (experience < 0) {
        experience = 0;
    }
    *(s32 *)(inventory + *index * 0x44 + 0xA34) = experience;
}
