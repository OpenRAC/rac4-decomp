#include "common.h"
#include "names/game.h"

// Stores a float at offset 0x3C of the sub-object at +0x40, then sets the flag byte at +0x44 to 1.
void ui_text_widget_set_line_height(void *arg0, f32 fparg0) {
    *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x3C) = fparg0;
    *(u8 *)((u8 *)arg0 + 0x44) = 1;
}
