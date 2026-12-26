/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 weapon_mod_menu_get_screen(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the weapon mod screen for context `context`, restores the previous context and plays sound 5. */
void weapon_mod_menu_open(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(weapon_mod_menu_get_screen(context));
    gui_queue_screen(weapon_mod_menu_get_screen(context));
    gui_context_select(previous_context);
    ui_play_sound(5);
}
