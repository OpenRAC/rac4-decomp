#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 vendor_menu_short[];
extern u8 vendor_menu_list_short[];
extern void ui_play_sound(s32 arg0);
extern void ui_list_select_next(void *arg0);
extern void ui_list_select_previous(void *arg0);

// Calls `ui_list_select_previous` or `ui_list_select_next` on `vendor_menu_list_short` by arg, sets bit 1 of `vendor_menu_short`'s word at 4, then calls `ui_play_sound`(0); if `vendor_menu_list_short`'s word at 0x50 is below 2 it calls `ui_play_sound`(4) instead.
void vendor_menu_move_selection(s32 arg0) {
    u8 *base;
    u8 *flags;

    base = (u8 *)vendor_menu_list_short;
    if (*(s32 *)(base + 0x50) >= 2) {
        if (arg0 != 0) {
            ui_list_select_previous(base);
        } else {
            ui_list_select_next(base);
        }
        flags = (u8 *)vendor_menu_short;
        *(s32 *)(flags + 4) = *(s32 *)(flags + 4) | 2;
        ui_play_sound(0);
    } else {
        ui_play_sound(4);
    }
}
