#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_message_box_short[];
extern u8 ui_player_message_boxes_short[];

// Returns the byte at +0x1C of the entry for index (`ui_full_screen_message_box_short` for 4, else `ui_player_message_boxes_short` with 0x200 bytes each).
u8 ui_message_box_is_buttonless(s32 arg0) {
    u8 *var_v0;

    if (arg0 == 4) {
        var_v0 = ui_full_screen_message_box_short;
    } else {
        var_v0 = ui_player_message_boxes_short + (arg0 << 9);
    }
    return var_v0[0x1C];
}
