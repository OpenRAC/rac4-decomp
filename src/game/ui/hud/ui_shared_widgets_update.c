/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_boxes_update();
s32 ui_windows_update();
s32 ui_plates_update();
s32 ui_message_box_update();

/* Updates the boxes, windows, message box and plates of the current context. */
void ui_shared_widgets_update(s32 a0) {
    ui_boxes_update();
    ui_windows_update();
    ui_message_box_update();
    ui_plates_update();
}
