#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 pending_game_state;


/* Returns whether the pending game state equals the given one. */
s32 game_state_is_pending(s32 state) {
    return pending_game_state == state;
}
