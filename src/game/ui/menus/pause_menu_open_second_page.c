#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32 arg0);
extern void ui_menu_push_page(s32 param, s32 count);
extern s32 ui_list_get_selection(s32 arg0);
extern s32 gui_context_current(void);
extern s32 pause_menu_states_short[];
s8 D_0021F7E8 = 0;

// Stores `ui_list_get_selection`'s result at offset 0 of the 0x1F8-byte slot of `pause_menu_states_short` for the current owner, clears D_0021F7E8 and re-registers the owner with count 6.
void pause_menu_open_second_page(void) {
    s32 idx;
    s32 val;

    idx = gui_context_current();
    val = ui_list_get_selection(idx);
    D_0021F7E8 = 0;
    *(s32 *)((u8 *)pause_menu_states_short + idx * 0x1F8) = val;
    ui_menu_push_page(idx, 6);
    ui_play_sound(7);
}
