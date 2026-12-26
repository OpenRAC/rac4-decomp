#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_boxes_short[];
extern u8 ui_player_boxes_short[];
/* Sets the target of a box's corner pieces, applying it at once while the box is hidden. */
void ui_box_set_corners(s32 context, s32 box_index, s32 corners_on) {
    u8 *box;
    u8 temp;

    if (context == 4) {
        box = ui_full_screen_boxes_short + box_index * 0x34;
    } else {
        box = ui_player_boxes_short + (context << 9) + box_index * 0x34;
    }
    temp = box[0x24];
    box[0x2C] = corners_on;
    if (temp == 0) {
        *(f32 *)(box + 0x30) = (f32)(corners_on & 0xFF);
    }
}
