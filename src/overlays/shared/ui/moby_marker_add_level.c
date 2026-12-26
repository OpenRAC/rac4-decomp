#include "common.h"
#include "names/levels.h"

void moby_marker_fill_entry_level();                              /* extern */

/* Forwards its arguments to `moby_marker_fill_entry_level` and does nothing else. */
void moby_marker_add_level(void) {
    moby_marker_fill_entry_level();
}
