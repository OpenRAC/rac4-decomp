#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 alpha_mod_defs_level[];

/* Returns the address of entry `index` in the table of 56-byte records at `alpha_mod_defs_level`. */
s32 alpha_mod_def_get_level(s32 index) {
    return (s32)(alpha_mod_defs_level + 56 * index);
}
