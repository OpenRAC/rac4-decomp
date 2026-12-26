/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 level_challenge_count(s32);
extern s32 current_level_view[];
#define D_0021DE10 (D_0021DE10_[0])

/* Counts the completed challenges of the current level with `level_challenge_count`. */
void current_level_challenge_count(void) {
    level_challenge_count(current_level);
}
