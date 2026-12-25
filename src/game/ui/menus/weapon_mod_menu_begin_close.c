#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern u8 weapon_mod_menus[];

/* Sets context a0's weapon mod menu to phase 4 (closing) and plays sound 6. */
void weapon_mod_menu_begin_close(s32 context) {
    *((s32 *)(weapon_mod_menus + (context * 0x74))) = 4;
    func_00497980(0x6);
}
