#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Runs the base widget cleanup. */
void quick_link_tag_cleanup(void) {
    ui_widget_cleanup();
}
