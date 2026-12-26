#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 challenge_new_special_bits;

/* Returns the mask, over four tracked challenges, of those the last progress refresh newly
   unlocked. */
s32 challenge_new_special_mask(void) {
    return challenge_new_special_bits;
}
