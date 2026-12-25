#include "common.h"
#include "names/pal/game.h"

// PAL version of func_0050EF18: stores delay converted to 50 Hz frames ((delay * 5 + 2) / 6) at +0x4C of
// the object at +0x40.
void ui_text_widget_set_scroll_delay(u8 *widget, s32 delay) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x4C) = (delay * 5 + 2) / 6;
}
