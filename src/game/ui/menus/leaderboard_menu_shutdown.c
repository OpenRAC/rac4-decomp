#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void message_voice_stop(void);
extern void ui_menu_enter_pending_page(s32);
extern void ui_boxes_set_count(s32, s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void leaderboard_menu_release(void);
extern s32 gui_context_current(void);
extern s32 leaderboard_menu_gui_short;
extern char leaderboard_menus_short[];

// Initialization and index-based function calls
void leaderboard_menu_shutdown(void) {
    s32 idx;
    void *ptr;

    message_voice_stop();
    idx = gui_context_current();

    ptr = (void *)(&leaderboard_menus_short[0] + (idx * 0x528));
    *(s32 *)((u32)ptr + 0x4) = 0;

    ui_box_detach(idx, 0, leaderboard_menu_gui_short, 0);
    ui_boxes_set_count(idx, 1);
    leaderboard_menu_release();
    ui_menu_enter_pending_page(idx);
}
