#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 player_challenge_mode_view[];
#define D_00171B66 (D_00171B66_[0])

/* Returns the byte at `player_challenge_mode`. */
u8 game_challenge_mode_value(void) {
    return player_challenge_mode;
}
