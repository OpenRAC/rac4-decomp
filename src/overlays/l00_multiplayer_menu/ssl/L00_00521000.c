/* cflags: -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/level_00.h"
/* Update an observed global or memory field. */

/* Installs the time comparison callback. */
void func_L00_00521000(MenuTimeCompare callback) {
    ssl_time_callbacks.f4 = callback;
}
