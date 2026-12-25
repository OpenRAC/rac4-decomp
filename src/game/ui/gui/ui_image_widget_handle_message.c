#include "common.h"
#include "names/game.h"

extern void ui_image_widget_set_colors(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Handles a widget message: for code 0x6E or 0x44D sets all four colors to the message value and
   returns 1; otherwise returns 0. */
s32 ui_image_widget_handle_message(void *widget, u8 *message) {
    s32 handled = 1;
    u16 code = *(u16 *)(message + 4);
    if (code == 0x6E) {
        s32 color = *(s32 *)(message + 8);
        ui_image_widget_set_colors(widget, color, color, color, color);
    } else if (code == 0x44D) {
        s32 color = *(s32 *)(message + 8);
        ui_image_widget_set_colors(widget, color, color, color, color);
    } else {
        handled = 0;
    }
    return handled;
}
