/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void weapon_set_current_forward(s32, s32, s32);
extern s32 weapon_is_multiplayer_only(s32 arg0);
extern s32 weapon_is_valid_id(s32 arg0);
extern u8 *weapon_def_get(s32 arg0, s32 arg1);
extern s32 is_online_game[];
extern s32 D_0021EDD8[];

/* Register an entry on the object, notifying it when active. */
s32 hero_equip_weapon_slot(u8 *p, s32 a)
{
    if (is_online_game[0] == 0 && D_0021EDD8[0] == 0 && weapon_is_multiplayer_only(a) != 0) {
        return 0;
    }
    if (weapon_is_valid_id(a) == 0) {
        return 0;
    }
    *(s32 *)(p + ((s8)weapon_def_get(a, 0)[0x2C] << 2) + 0x2674) = a;
    if (p[0x266D] == 0) {
        return 1;
    }
    weapon_set_current_forward(((s32 (*)(void *))(*(void ***)(p + 0x14))[0x4C / 4])(p), a, 1);
    return 1;
}
