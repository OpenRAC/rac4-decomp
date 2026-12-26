#include "common.h"
#include "names/game.h"

extern void ui_image_widget_set_colors(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Call `ui_image_widget_set_colors` on arg0 with four 0x80808080 words, then store arg1 at +0x58 of arg0. */
void ui_image_widget_set_source(void *arg0, s32 arg1) {
    ui_image_widget_set_colors(arg0, 0x80808080, 0x80808080, 0x80808080, 0x80808080);
    *(s32 *)((u8 *)arg0 + 0x58) = arg1;
}
