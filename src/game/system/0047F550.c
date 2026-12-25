#include "common.h"
#include "names/game_data.h"

extern s32 pending_game_state;


/* Returns whether the pending game state equals the given one. */
s32 func_0047F550(s32 state) {
    return pending_game_state == state;
}
