#include "overlay_asset_entry.h"

/* PAL: from rac3-decomp's func_L04_004BB2E0 */
s32 func_L01_0062CA90(u32 id, OverlayAssetVector *v0, OverlayAssetVector *v1)
{
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->v0 = *v0;
        entry->v1 = *v1;
        return 1;
    }
    return 0;
}
