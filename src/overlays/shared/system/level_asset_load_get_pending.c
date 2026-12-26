/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_asset_pending_load;

/* Returns the second word of the level asset load block. */
s32 level_asset_load_get_pending(void) {
    return level_asset_pending_load;
}
