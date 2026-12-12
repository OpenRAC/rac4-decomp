#include "common.h"

#include "overlay_asset_entry.h"

/* C adapted from rac3-decomp func_L04_004BB348 */
s32 func_L01_00627B78(u32 id, s32 a1, s32 a2, s32 a3) {
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->f10 = a1;
        entry->f14 = a2;
        entry->f18 = a3;
        return 1;
    }
    return 0;
}
