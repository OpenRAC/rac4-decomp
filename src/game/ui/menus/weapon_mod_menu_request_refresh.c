#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 weapon_mod_menus_short[];

/* Set bits 0x76 of word 2 of the table entry chosen by `gui_context_current`, clearing bit 0. */
void weapon_mod_menu_request_refresh(void) {
    s32 *entry = (s32 *)(weapon_mod_menus_short + gui_context_current() * 0x74);
    entry[2] = (entry[2] | 0x76) & ~1;
}
