#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Forwards to `ui_widget_cleanup`. */
void hidden_input_tag_cleanup(void) {
    ui_widget_cleanup();
}
