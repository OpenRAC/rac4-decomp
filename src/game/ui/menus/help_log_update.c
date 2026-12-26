#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_list_update(void *);
extern void help_log_clear_dirty_bit1(void);
extern void help_log_show_message(void);
extern void help_log_update_highlight(void);
extern void help_log_handle_input(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern u8 help_log_screens[];

/* Per-frame update of the current player's help log screen: handles input in state 0, leaves
   state 1, runs `gui_id_base_clear` in state 2, then redraws what the dirty bits 1, 2 and 4 ask for
   and updates the list. */
void help_log_update(s32 arg0) {
    u8 *entry = help_log_screens + gui_context_current() * 0x9E0;
    switch (*(s32 *)entry) {
    case 1:
        *(s32 *)entry = 0;
        break;
    case 2:
        gui_id_base_clear(arg0);
        break;
    case 0:
        help_log_handle_input();
        break;
    }
    if (*(s32 *)(entry + 8) & 1) {
        help_log_clear_dirty_bit1();
    }
    if (*(s32 *)(entry + 8) & 2) {
        help_log_show_message();
    }
    ui_list_update(entry + 0x974);
    if (*(s32 *)(entry + 8) & 4) {
        help_log_update_highlight();
    }
}
