#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Forwards to the shared menu method `mp_screen_tick` and does nothing else. */
void mp_eight_toggle_screen_tick(void) {
    mp_screen_tick();
}
