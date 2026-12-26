#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
s32 save_dialog_get_screen(s32);
void gui_id_base_reset(s32);
void gui_context_select(s32);
s32 gui_context_current(void);
void gui_queue_screen(s32);
s32 save_menu_mode = 0;
/* Opens the screen from `save_dialog_get_screen` for context `context`, restores the previous context and clears
   `save_menu_mode`. */
void save_menu_open(s32 context) {
    s32 previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(save_dialog_get_screen(context));
    gui_queue_screen(save_dialog_get_screen(context));
    gui_context_select(previous_context);
    save_menu_mode = 0;
}
