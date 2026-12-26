#include "common.h"
#include "names/game.h"

extern void ui_play_sound(s32 arg0);
extern s32 options_menu_get_screen(s32 index);
extern void gui_id_base_reset(s32 *arg0);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern void gui_queue_screen(s32);
extern s32 D_0021F840;

// Re-runs the setup calls on arg0 and on the value from `gui_context_current`, sets flag D_0021F840 to 2, then calls `ui_play_sound` with 0xB.
void options_menu_open_for_second_player(s32 arg0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    gui_id_base_reset(options_menu_get_screen(arg0));
    gui_queue_screen(options_menu_get_screen(arg0));
    gui_context_select(temp_s1);
    D_0021F840 = 2;
    ui_play_sound(0xB);
}
