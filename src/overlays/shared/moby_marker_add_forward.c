#include "common.h"
#include "names/levels.h"

void moby_marker_add_level();                              /* extern */

/* Calls `moby_marker_add_level`. */
void moby_marker_add_forward(void) {
    moby_marker_add_level();
}
