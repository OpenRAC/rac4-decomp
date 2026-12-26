#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 challenge_sets[];

// Return the address of `challenge_sets` plus arg0 times 0x38.
void *challenge_set_get(s32 arg0) {
    return (arg0 * 0x38) + (char *)challenge_sets;
}
