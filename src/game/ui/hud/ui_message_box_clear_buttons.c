#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void gui_element_set_visible(s32, s32);
extern u8 ui_full_screen_message_box_short[];
extern u8 ui_player_message_boxes_short[];
/* Removes a message box's buttons: zeroes the count and hides the three button element pairs. */
void ui_message_box_clear_buttons(s32 context) {
    u8 *box;
    s32 offset;
    s32 a;
    s32 b;
    s32 count;
    if (context == 4) box = ui_full_screen_message_box_short;
    else box = ui_player_message_boxes_short + (context << 9);
    offset = context << 6;
    *(s32 *)(box + 0x10) = 0;
    a = offset + 0x130005;
    b = offset + 0x130006;
    count = 2;
    do {
        gui_element_set_visible(b, 0);
        b += 2;
        gui_element_set_visible(a, 0);
        count--;
        a += 2;
    } while (count >= 0);
}
