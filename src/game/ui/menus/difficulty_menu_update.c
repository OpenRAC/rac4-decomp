#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void difficulty_menu_show_selected(void);
extern void difficulty_menu_handle_input(void);
extern void gui_id_base_clear(s32);
extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

// Dispatch on the state word of the current owner's entry (`difficulty_menu_screens_short`, 0x1C bytes
// each): state 1 resets it to 0, state 2 runs `gui_id_base_clear` with param and
// state 0 runs `difficulty_menu_handle_input`. Then run `difficulty_menu_show_selected` when bit 0 of +8 is set.
void difficulty_menu_update(s32 param) {
    u8 *entry = difficulty_menu_screens_short + gui_context_current() * 0x1C;
    switch (*(s32 *)entry) {
    case 1:
        *(s32 *)entry = 0;
        break;
    case 2:
        gui_id_base_clear(param);
        break;
    case 0:
        difficulty_menu_handle_input();
        break;
    }
    if (*(s32 *)(entry + 8) & 1) difficulty_menu_show_selected();
}
