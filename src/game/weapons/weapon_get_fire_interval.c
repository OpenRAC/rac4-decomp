#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 is_online_game;

/* Returns one over the float at +0x4C of a weapon's definition, with multiplayer overrides for
   weapons 2, 3 and 9. */
f32 weapon_get_fire_interval(s32 weapon) {
    f32 value;

    value = *(f32 *)((u8 *)weapon_def_get(weapon, 0) + 0x4C);
    if (is_online_game == 1) {
        switch (weapon) {
        case 9:
            value = *(f32 *)((u8 *)weapon_def_get(7, 0) + 0x4C);
            break;
        case 3:
            value = 1.5f;
            break;
        case 2:
            value = 8.5f;
            break;
        }
    }
    return 1.0f / value;
}
