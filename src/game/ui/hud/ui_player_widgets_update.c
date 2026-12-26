/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_boxes_update();
s32 ui_windows_update();
s32 ui_plates_update();
s32 ui_message_box_update();
s32 ui_list_popup_update();

/* Updates the windows, plates, boxes, message box and list of the current context. */
void ui_player_widgets_update(s32 a0) {
    ui_windows_update();
    ui_plates_update();
    ui_boxes_update();
    ui_message_box_update();
    ui_list_popup_update();
}
