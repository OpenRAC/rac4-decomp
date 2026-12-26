#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 level_challenge_set_ids[];

// Return the entry of `level_challenge_set_ids` picked by arg0 (negative values count as 0), modulo 20.
s32 level_get_challenge_set(s32 arg0) {
    return level_challenge_set_ids[((arg0 <= -1) ? 0 : arg0) % 20];
}
