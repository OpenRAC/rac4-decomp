#include "common.h"
#include "names/pal/game.h"

// PAL version of func_0050EF08: stores value converted to 50 Hz frames ((value * 5 + 2) / 6) at +0x44 of
// the object at +0x40.
void ui_text_widget_set_scroll_start_wait(u8 *widget, s32 value) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x44) = (value * 5 + 2) / 6;
}
