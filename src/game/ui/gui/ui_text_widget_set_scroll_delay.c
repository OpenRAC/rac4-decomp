#include "common.h"
#include "names/game.h"

/* Sets how long a scrolling text widget waits at the end of its text before starting over. */
void ui_text_widget_set_scroll_delay(u8 *widget, s16 delay) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x4C) = delay;
}
