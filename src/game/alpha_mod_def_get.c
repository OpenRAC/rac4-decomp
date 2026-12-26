#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 alpha_mod_defs[];

// Return the address of the 0x38-byte entry at index arg0 of `alpha_mod_defs`.
void *alpha_mod_def_get(s32 arg0) {
    return alpha_mod_defs + arg0 * 0x38;
}
