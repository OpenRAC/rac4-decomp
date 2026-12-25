#include "common.h"
#include "names/game.h"

/* Stores the position where the text widget's last partial draw ended in out_x and out_y;
   returns 1. */
s32 ui_text_widget_get_end_position(void *widget, f32 *out_x, f32 *out_y) {
    *out_x = *(f32 *)(*(u8 **)((u8 *)widget + 0x40) + 0x28);
    *out_y = *(f32 *)(*(u8 **)((u8 *)widget + 0x40) + 0x2C);
    return 1;
}
