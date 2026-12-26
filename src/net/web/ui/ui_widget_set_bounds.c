#include "common.h"
#include "names/net.h"

/* Sets a widget's four layout floats (position and size). */
void ui_widget_set_bounds(void *widget, f32 x, f32 y, f32 width, f32 height) {
    *(f32 *)((u8 *)widget + 0x18) = x;
    *(f32 *)((u8 *)widget + 0x1C) = y;
    *(f32 *)((u8 *)widget + 0x24) = width;
    *(f32 *)((u8 *)widget + 0x28) = height;
}
