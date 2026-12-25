#include "common.h"
#include "names/game.h"

/* Sets the step by which a scrolling text widget moves on each update. */
void ui_text_widget_set_scroll_speed(u8 *widget, f32 speed) {
    *(f32 *)(*(u8 **)(widget + 0x40) + 0x48) = speed;
}
