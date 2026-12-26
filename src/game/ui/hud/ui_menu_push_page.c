#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern char ui_menu_states_short[];
extern void ui_menu_switch_page(s32 arg0, s32 arg1);

/* Pick slot arg0 (slot 0 while `is_online_game` is zero); if its word 4 differs from arg1, push the old word 4 into the slot's list, bump the count and call `ui_menu_switch_page`. */
void ui_menu_push_page(s32 arg0, s32 arg1) {
    s32 idx;
    s32 *ent;
    s32 old;

    idx = ((is_online_game ^ 1) != 0) ? 0 : arg0;
    ent = (s32 *)(ui_menu_states_short + idx * 0x3C);
    old = ent[1];
    if (old != arg1) {
        ((s32 *)((s32)ent + (ent[3] << 2)))[4] = old;
        ent[3] = ent[3] + 1;
        ui_menu_switch_page(idx, arg1);
    }
}
