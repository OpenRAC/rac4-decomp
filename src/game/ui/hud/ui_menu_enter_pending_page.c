#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern u8 ui_menu_states_short[];
extern void ui_menu_run_page_enter_handler(s32 arg0);

// Pick slot arg0 (slot 0 while `is_online_game` is zero), copy its word at 8 to 4, then call `ui_menu_run_page_enter_handler` with the slot index.
void ui_menu_enter_pending_page(s32 arg0) {
    s32 idx;
    s32 *ent;

    idx = ((is_online_game ^ 1) != 0) ? 0 : arg0;
    ent = (s32 *)(ui_menu_states_short + idx * 0x3C);
    ent[1] = ent[2];
    ui_menu_run_page_enter_handler(idx);
}
