#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_lists_short[];
extern s32 ui_take_menu_button(s32);
extern void ui_list_move_selection(s32 arg0);

/* Dispatches on mode 6 to the callback of the 512-byte entry arg0. */
void ui_list_handle_input(s32 arg0) {
    u8 *p = (u8 *)ui_lists_short + (arg0 << 9);
    s32 flag = 0;
    void (*cb)(s32);

    switch (ui_take_menu_button(6)) {
    case 1:
        cb = *(void (**)(s32))(*(s32 *)(p + 0x2C) * 0xC + *(s32 *)(p + 0x3C) + 8);
        if (cb) cb(0);
        break;
    case 13:
        cb = *(void (**)(s32))(p + 0x40);
        if (cb) cb(1);
        break;
    case 2:
        cb = *(void (**)(s32))(p + 0x40);
        if (cb) cb(0);
        break;
    case 5:
        flag = 1;
    case 6:
        ui_list_move_selection(flag);
        break;
    }
}
