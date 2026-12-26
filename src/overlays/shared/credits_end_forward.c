#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void credits_end();                                  /* extern */

/* Calls `credits_end`. */
void credits_end_forward(void) {
    credits_end();
}
