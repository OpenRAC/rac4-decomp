#include "common.h"
#include "names/game.h"

extern s32 game_is_challenge_mode(void);
extern s32 weapon_get_max_level(s32 arg0);
extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void weapon_set_experience(s32, s32, s32);
extern s32 weapon_get_level_experience(s32, s32);

/* Sets a weapon's upgrade level in the inventory, limited to its maximum, and sets its
   experience to what the level below needs; -1 stores no level. */
void weapon_set_level(s32 inventory, s32 weapon, s32 level) {
    s32 max_level;

    game_is_challenge_mode();
    if (level == -1) {
        weapon_set_experience(inventory, weapon, 0);
        *(s16 *)(weapon * 0x44 + inventory + 0xA30) = level;
        return;
    }
    max_level = weapon_get_max_level(weapon);
    if (max_level < level) {
        level = max_level;
    }
    if (weapon_get_level(inventory, weapon) == level) {
        *(s16 *)(weapon * 0x44 + inventory + 0xA30) = level;
        return;
    }
    if (level > 0) {
        weapon_set_experience(inventory, weapon, weapon_get_level_experience(weapon, level - 1));
    } else {
        weapon_set_experience(inventory, weapon, 0);
    }
    *(s16 *)(weapon * 0x44 + inventory + 0xA30) = level;
}
