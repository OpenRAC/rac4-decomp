#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void credits_update();                                  /* extern */

/* Calls `credits_update`. */
void credits_update_forward(void) {
    credits_update();
}
