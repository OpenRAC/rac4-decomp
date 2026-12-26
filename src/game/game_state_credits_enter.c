#include "common.h"
#include "names/game.h"

void credits_begin();                                  /* extern */

/* Calls `credits_begin`. */
void game_state_credits_enter(void) {
    credits_begin();
}
