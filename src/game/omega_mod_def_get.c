#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 omega_mod_defs[];

// Returns the address of entry arg0 in the 0x38-byte table at `omega_mod_defs`.
void *omega_mod_def_get(s32 arg0) {
    return omega_mod_defs + arg0 * 0x38;
}
