#include "common.h"
#include "names/game.h"

void credits_end();                                  /* extern */

/* Calls `credits_end`. */
void game_state_credits_leave(void) {
    credits_end();
}
