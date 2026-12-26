#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_menu_enter_pending_page();                                  /* extern */

/* Forwards its arguments to `ui_menu_enter_pending_page` and does nothing else. */
void ui_menu_enter_pending_page_forward(void) {
    ui_menu_enter_pending_page();
}
