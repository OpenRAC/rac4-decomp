/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 weapon_menu_slot_get_weapon(s32);
u32 weapon_get_display_color(s32, s32);
s32 gui_context_current();

/* Returns the color `weapon_get_display_color` gives for the weapon in quick-select slot `slot` in the current
   context. */
u32 weapon_mod_menu_weapon_slot_color(s32 slot, s32 highlighted) {
    s32 context;

    context = gui_context_current();
    return weapon_get_display_color(context, weapon_menu_slot_get_weapon(slot));
}
