/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 ui_menu_screen_get(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 is_online_game_view[];
#define D_0021EDD4 (D_0021EDD4_[0])

/* Switches to a player's GUI context (context 0 outside game mode 1), resets and opens that
   context's screen from `ui_menu_screen_get`, then restores the context. */
void ui_mode2_screen_open(s32 player) {
    s32 context;
    s32 saved_context;

    context = ((is_online_game ^ 1) == 0) ? player : 0;
    saved_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(ui_menu_screen_get(context));
    gui_queue_screen(ui_menu_screen_get(context));
    gui_context_select(saved_context);
}
