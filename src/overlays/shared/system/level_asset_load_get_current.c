/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_asset_load;

/* Returns the first word of the level asset load block. */
s32 level_asset_load_get_current(void) {
    return level_asset_load;
}
