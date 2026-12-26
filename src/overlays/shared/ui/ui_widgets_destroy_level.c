#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_widgets_destroy();                                  /* extern */

/* Removes the widget groups from the page through `ui_widgets_destroy`. */
void ui_widgets_destroy_level(void) {
    ui_widgets_destroy();
}
