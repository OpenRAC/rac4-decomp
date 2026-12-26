/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_widgets_destroy();

/* Removes the widget groups through `ui_widgets_destroy`. */
void ui_widgets_destroy_forward(void) {
    ui_widgets_destroy();
}
