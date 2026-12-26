#include "common.h"
#include "names/net.h"

void ui_widget_cleanup();                                  /* extern */

/* Passes its arguments on to another routine. */
void browser_init_tag_cleanup(void) {
    ui_widget_cleanup();
}
