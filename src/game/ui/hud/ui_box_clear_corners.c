#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_boxes_short[];
extern u8 ui_player_boxes_short[];
// Clears the byte at +0x2C of one 0x34-byte record and stores 0.0 at +0x30 when the byte at +0x24 is zero.
void ui_box_clear_corners(s32 arg0, s32 arg1) {
    u8 *var;
    u8 temp;
    if (arg0 == 4) {
        var = ui_full_screen_boxes_short + arg1 * 0x34;
    } else {
        var = ui_player_boxes_short + (arg0 << 9) + arg1 * 0x34;
    }
    temp = var[0x24];
    var[0x2C] = 0;
    if (temp == 0) {
        *(f32 *)(var + 0x30) = (f32)temp;
    }
}
