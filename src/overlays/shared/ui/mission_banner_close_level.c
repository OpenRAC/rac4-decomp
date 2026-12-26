#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void mission_banner_close();                                  /* extern */

/* Forwards its arguments to `mission_banner_close` and does nothing else. */
void mission_banner_close_level(void) {
    mission_banner_close();
}
