/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 level_asset_load;

/* Returns the first word of the level asset load block. */
s32 func_L01_00653498(void) {
    return level_asset_load;
}
