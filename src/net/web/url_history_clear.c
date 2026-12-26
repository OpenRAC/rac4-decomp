#include "common.h"
#include "names/net.h"

void url_history_init();                                  /* extern */

/* Calls `url_history_init` to clear a page history. */
void url_history_clear(void) {
    url_history_init();
}
