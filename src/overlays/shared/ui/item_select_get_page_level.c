#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void item_select_get_page();                                  /* extern */

/* Forwards its arguments to `item_select_get_page` and does nothing else. */
void item_select_get_page_level(void) {
    item_select_get_page();
}
