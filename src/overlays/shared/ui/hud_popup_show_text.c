#include "common.h"
#include "names/levels.h"

void hud_popup_show_text_level();                              /* extern */

/* Forwards its arguments to `hud_popup_show_text_level` and does nothing else. */
void hud_popup_show_text(void) {
    hud_popup_show_text_level();
}
