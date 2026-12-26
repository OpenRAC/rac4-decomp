#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 save_dialog_get_screen(s32 index);
extern void gui_id_base_reset(s32 *arg0);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern void gui_queue_screen(s32);
s32 save_menu_mode = 0;
// Calls the `gui_context_current` / `save_dialog_get_screen` chain and the `gui_context_select` / `gui_queue_screen` calls for arg0, then sets `save_menu_mode` to 1.
void save_dialog_open_for_save(s32 arg0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    gui_id_base_reset((s32 *)save_dialog_get_screen(arg0));
    gui_queue_screen(save_dialog_get_screen(arg0));
    gui_context_select(temp_s1);
    save_menu_mode = 1;
}
