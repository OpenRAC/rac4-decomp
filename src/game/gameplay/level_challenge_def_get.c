#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 level_challenge_defs[];

/* Returns the address of record arg0 (0x30 bytes each) in the `level_challenge_defs` table. */
void *level_challenge_def_get(s32 arg0) {
    return (arg0 * 0x30) + level_challenge_defs;
}
