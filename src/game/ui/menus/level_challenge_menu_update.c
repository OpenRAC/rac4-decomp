#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_list_update(void *);
extern void level_challenge_menu_clear_dirty_bit1(void);
extern void level_challenge_menu_show_details(void);
extern void level_challenge_menu_update_highlight(void);
extern void level_challenge_menu_handle_input(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern u8 challenge_menu_screens[];

/* Per-frame update of the current player's level challenge list screen: handles input in state
   0, leaves state 1, runs `gui_id_base_clear` in state 2, then redraws what the dirty bits 1, 2 and 4
   ask for and updates the list. */
void level_challenge_menu_update(s32 arg0) {
    u8 *entry = challenge_menu_screens + gui_context_current() * 0x103C;
    switch (*(s32 *)entry) {
    case 1:
        *(s32 *)entry = 0;
        break;
    case 2:
        gui_id_base_clear(arg0);
        break;
    case 0:
        level_challenge_menu_handle_input();
        break;
    }
    if (*(s32 *)(entry + 8) & 1) {
        level_challenge_menu_clear_dirty_bit1();
    }
    if (*(s32 *)(entry + 8) & 2) {
        level_challenge_menu_show_details();
    }
    ui_list_update(entry + 0xF90);
    if (*(s32 *)(entry + 8) & 4) {
        level_challenge_menu_update_highlight();
    }
}
