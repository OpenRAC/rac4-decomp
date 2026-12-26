#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Calls `ui_widget_cleanup`. */
void text_input_tag_cleanup(void) {
    ui_widget_cleanup();
}
