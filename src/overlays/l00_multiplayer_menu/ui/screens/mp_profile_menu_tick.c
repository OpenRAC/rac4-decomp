#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Runs the base menu page routine `mp_screen_tick` and nothing else. */
void mp_profile_menu_tick(void) {
    mp_screen_tick();
}
