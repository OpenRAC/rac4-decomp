#include "common.h"
#include "names/game.h"

/* Sets the 16-bit value at 0x44 of the text widget's settings. */
void ui_text_widget_set_scroll_start_wait(u8 *widget, s16 value) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x44) = value;
}
