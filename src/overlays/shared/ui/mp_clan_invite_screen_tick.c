#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Runs the shared menu update (`mp_screen_tick`) for the menu passed in. */
void mp_clan_invite_screen_tick(void) {
    mp_screen_tick();
}
