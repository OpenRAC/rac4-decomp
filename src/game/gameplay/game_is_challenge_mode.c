#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 player_challenge_mode_view[];
#define D_00171B66 (D_00171B66_[0])

/* Returns 1 when the byte at `player_challenge_mode` is nonzero. */
s32 game_is_challenge_mode(void) {
    return player_challenge_mode != 0;
}
