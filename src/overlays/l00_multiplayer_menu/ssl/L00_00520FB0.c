/* cflags: -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/level_00.h"
/* Update an observed global or memory field. */

/* Installs the time-add callback. */
void func_L00_00520FB0(MenuTimeOffset callback) {
    ssl_time_callbacks.f0 = callback;
}
