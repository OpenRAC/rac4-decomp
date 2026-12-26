#include "common.h"

#include "overlay_asset_entry.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L04_004BB348 */
s32 line_sound_set_source(u32 id, s32 value_10, s32 value_14, s32 value_18) {
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->f10 = value_10;
        entry->f14 = value_14;
        entry->f18 = value_18;
        return 1;
    }
    return 0;
}
