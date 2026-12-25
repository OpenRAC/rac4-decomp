#include "common.h"

/* Returns a widget's four layout floats (position and size) through the pointers. */
void func_01EF3C2C(void *widget, f32 *x, f32 *y, f32 *width, f32 *height) {
    f32 v;

    v = *(f32 *)((u8 *)widget + 0x18);
    *x = v;
    v = *(f32 *)((u8 *)widget + 0x1C);
    *y = v;
    v = *(f32 *)((u8 *)widget + 0x24);
    *width = v;
    v = *(f32 *)((u8 *)widget + 0x28);
    *height = v;
}
