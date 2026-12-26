/* cflags: -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Update an observed global or memory field. */

/* Installs the time comparison callback. */
void ssl_set_time_comparer(MenuTimeCompare callback) {
    ssl_time_callbacks.f4 = callback;
}
