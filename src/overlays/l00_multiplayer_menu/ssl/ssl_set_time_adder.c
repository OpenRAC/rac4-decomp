/* cflags: -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Update an observed global or memory field. */

/* Installs the time-add callback. */
void ssl_set_time_adder(MenuTimeOffset callback) {
    ssl_time_callbacks.f0 = callback;
}
