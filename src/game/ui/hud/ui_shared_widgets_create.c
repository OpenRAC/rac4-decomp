#include "ui_object.h"
#include "names/game.h"

s32 ui_boxes_create(s32, s32);
s32 ui_windows_create(s32, s32);
s32 ui_plates_create(s32, s32);
s32 ui_message_box_create(s32, s32);
s32 gui_set_page_root(s32, s32);

/* Builds the shared context's boxes, windows, plate and message box and registers each group on
   the page. */
void ui_shared_widgets_create(void) {
    gui_group_create(0x100000);
    ui_boxes_create(0x100000, 4);
    gui_set_page_root(0x15, 0x100000);
    gui_group_create(0x110000);
    ui_windows_create(0x110000, 4);
    gui_set_page_root(0xE, 0x110000);
    gui_group_create(0x130000);
    ui_message_box_create(0x130000, 4);
    gui_set_page_root(0x14, 0x130000);
    gui_group_create(0x120000);
    ui_plates_create(0x120000, 4);
    gui_set_page_root(0x13, 0x120000);
}
