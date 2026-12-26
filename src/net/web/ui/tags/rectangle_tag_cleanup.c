#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Runs the base widget cleanup. */
void rectangle_tag_cleanup(void) {
    ui_widget_cleanup();
}
