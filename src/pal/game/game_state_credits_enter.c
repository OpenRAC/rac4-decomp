/* Forward the call to the observed resident helper. */
#include "common.h"
#include "names/pal/game.h"

s32 credits_begin();

void game_state_credits_enter(void) {
    credits_begin();
}
