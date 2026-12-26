#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 info_menus_short[];
s32 gui_context_current(void);
s32 gui_id_base_clear(s32);
void info_menu_handle_input(void);
void info_menu_fill_list(void);
void info_menu_show_selected(void);

// Dispatch on the state word of the current owner's entry (`info_menus_short`): state 0
// moves it to 2, state 1 runs `gui_id_base_clear` with the parameter and state 2 runs
// `info_menu_handle_input`. Then run `info_menu_fill_list` (bit 0) and `info_menu_show_selected` (bit 1) for
// the bits of the +8 flags.
void info_menu_update(s32 param) {
    u8 *entry = info_menus_short + gui_context_current() * 0x114;
    switch (*(s32 *)entry) {
    case 0: *(s32 *)entry = 2; break;
    case 1: gui_id_base_clear(param); break;
    case 2: info_menu_handle_input(); break;
    }
    if (*(s32 *)(entry + 8) & 1) info_menu_fill_list();
    if (*(s32 *)(entry + 8) & 2) info_menu_show_selected();
}
