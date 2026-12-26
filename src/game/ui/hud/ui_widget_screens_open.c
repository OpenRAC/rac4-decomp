/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 ui_shared_widgets_screen_get();
s32 ui_player_widgets_screen_get(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 *hero_count_ptr;

/* Resets and opens the widget screen of every player and the shared one (context 4). */
void ui_widget_screens_open(void) {
    s32 saved_context;
    s32 temp_v0;
    s32 player;

    player = 0;
    saved_context = gui_context_current();
    if (*hero_count_ptr > 0) {
        do {
            gui_context_select(player);
            gui_id_base_reset(ui_player_widgets_screen_get(player));
            temp_v0 = ui_player_widgets_screen_get(player);
            player += 1;
            gui_queue_screen(temp_v0);
        } while (player < *hero_count_ptr);
    }
    gui_context_select(4);
    gui_id_base_reset(ui_shared_widgets_screen_get());
    gui_queue_screen(ui_shared_widgets_screen_get());
    gui_context_select(saved_context);
}
