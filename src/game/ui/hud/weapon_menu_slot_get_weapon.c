/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_mod_menu_weapons[];
/* Returns entry i of the word table at `weapon_mod_menu_weapons`. */
s32 weapon_menu_slot_get_weapon(s32 i) {
    return weapon_mod_menu_weapons[i];
}
