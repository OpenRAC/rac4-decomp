#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void credits_begin();                                  /* extern */

/* Calls `credits_begin`. */
void credits_begin_forward(void) {
    credits_begin();
}
