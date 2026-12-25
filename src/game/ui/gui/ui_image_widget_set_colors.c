#include "common.h"
#include "names/game.h"

/* Sets an image widget's main color and its three other colors. */
void ui_image_widget_set_colors(void *widget, s32 color, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)widget + 0x30) = color;
    *(s32 *)((u8 *)widget + 0x44) = color1;
    *(s32 *)((u8 *)widget + 0x48) = color2;
    *(s32 *)((u8 *)widget + 0x4C) = color3;
}
