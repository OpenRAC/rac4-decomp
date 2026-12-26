/* cflags: -mno-split-addresses */
#include "ui_object.h"
#include "names/game.h"

s32 ui_boxes_create(s32, s32);
s32 ui_windows_create(s32, s32);
s32 ui_plates_create(s32, s32);
s32 ui_message_box_create(s32, s32);
s32 ui_list_create(s32, s32);
s32 gui_context_current();
s32 gui_set_page_root(s32, s32);

/* Builds the current context's boxes, windows, message box, plate and list and registers each
   group on the page. */
void ui_player_widgets_create(void) {
    s32 context;

    context = gui_context_current();
    gui_group_create(0x100000);
    ui_boxes_create(0x100000, context);
    gui_set_page_root(0x15, 0x100000);
    gui_group_create(0x110000);
    ui_windows_create(0x110000, context);
    gui_set_page_root(0xE, 0x110000);
    gui_group_create(0x120000);
    ui_plates_create(0x120000, context);
    gui_set_page_root(0x13, 0x120000);
    gui_group_create(0x130000);
    ui_message_box_create(0x130000, context);
    gui_set_page_root(0x14, 0x130000);
    gui_group_create(0x140000);
    ui_list_create(0x140000, context);
    gui_set_page_root(0x12, 0x140000);
}
