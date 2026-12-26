#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void ui_play_sound(s32); extern s32 tip_menu_get_screen(s32); extern void gui_id_base_reset(s32); extern void gui_context_select(s32); extern s32 gui_context_current(void); extern void gui_queue_screen(s32);
typedef struct { u8 pad[0x27C]; s32 pending_tip; } Entry;
extern Entry tip_menu_screens_short[];
/* Selects the player's GUI context, hands the screen from `tip_menu_get_screen` to `gui_id_base_reset` and
   `gui_queue_screen`, restores the context, calls `ui_play_sound` and forgets the pending tip id. */
void tip_menu_register(s32 arg0) {
    s32 saved = gui_context_current();
    gui_context_select(arg0);
    gui_id_base_reset(tip_menu_get_screen(arg0));
    gui_queue_screen(tip_menu_get_screen(arg0));
    gui_context_select(saved);
    ui_play_sound(0xB);
    tip_menu_screens_short[arg0].pending_tip = -1;
}
