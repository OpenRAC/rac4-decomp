#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 special_mod_defs[];

// Returns the address of entry arg0 in the 0x28-byte table at `special_mod_defs`.
void *special_mod_def_get(s32 arg0) {
    return special_mod_defs + arg0 * 0x28;
}
