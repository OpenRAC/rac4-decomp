#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s16 weapon_get_ammo(u8 *a0, s32 a1);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 match_rules;
extern s32 is_online_game;

/* Returns 1 when the weapon can fire: it uses no ammo, has some left, or multiplayer rules give
   it anyway. */
s32 weapon_has_ammo(u8 *inventory, s32 weapon) {
    s32 has_ammo;

    if (*(s16 *)((u8 *)weapon_def_get(weapon, 0) + 0x42) == 0) {
        return 1;
    }
    has_ammo = 0;
    if (weapon_get_ammo(inventory, weapon) > 0 || (is_online_game == 1 && *(s8 *)((u8 *)match_rules + 0x20) != 0)) {
        has_ammo = 1;
    }
    return has_ammo;
}
