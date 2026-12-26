#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern u8 ui_menu_states_short[];
extern void ui_menu_run_page_handler(s32 arg0);

/* Pick slot arg0 (slot 0 while `is_online_game` is zero), store arg1 at its word 8, call `ui_menu_run_page_handler` with the slot index, then store arg1 at its word 4. */
void ui_menu_switch_page(s32 arg0, s32 arg1) {
    s32 idx;
    s32 *ent;

    idx = ((is_online_game ^ 1) != 0) ? 0 : arg0;
    ent = (s32 *)(ui_menu_states_short + idx * 0x3C);
    ent[2] = arg1;
    ui_menu_run_page_handler(idx);
    ent[1] = arg1;
}
