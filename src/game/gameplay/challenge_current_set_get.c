/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 level_get_challenge_set(s32);
extern s32 current_level_view[];
#define D_0021DE10 (D_0021DE10_[0])

/* Looks up the challenge set of the current level and discards the result. */
void challenge_current_set_get(void) {
    level_get_challenge_set(current_level);
}
