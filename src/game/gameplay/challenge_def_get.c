#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 challenge_defs[];

// Return the address of `challenge_defs` plus arg0 times 0x60.
void *challenge_def_get(s32 arg0) {
    return (arg0 * 0x60) + (char *)challenge_defs;
}
