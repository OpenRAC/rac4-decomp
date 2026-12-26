/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 challenge_id_get(s32, s32);
extern s32 current_level_view[];
extern s32 current_challenge_index_view[];
#define D_0021DE10 (D_0021DE10_[0])
#define D_0021F198 (D_0021F198_[0])

/* Looks up the id of the current challenge of the current level: the set's first id plus
   `current_challenge_index`. */
s32 challenge_current_id_get(void) {
    return challenge_id_get(current_level, current_challenge_index);
}
