#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Forwards to `ui_widget_cleanup`. */
void logout_tag_cleanup(void) {
    ui_widget_cleanup();
}
