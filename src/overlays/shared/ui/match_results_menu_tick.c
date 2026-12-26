#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Runs the shared menu update (`mp_screen_tick`) for the menu passed in. */
void match_results_menu_tick(void) {
    mp_screen_tick();
}
