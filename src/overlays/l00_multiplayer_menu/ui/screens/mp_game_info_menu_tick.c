#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Forwards to the shared menu method `mp_screen_tick` and does nothing else. */
void mp_game_info_menu_tick(void) {
    mp_screen_tick();
}
