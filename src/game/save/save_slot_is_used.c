#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_state[][8];

// Returns nonzero when word 13 of row arg0 (8-word rows) is not -1.
s32 save_slot_is_used(s32 arg0) {
    return ~memcard_state[arg0][13] != 0;
}
