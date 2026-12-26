#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void screen_effects_init();                                  /* extern */

/* Calls screen_effects_init. */
void screen_effects_init_forward(void) {
    screen_effects_init();
}
