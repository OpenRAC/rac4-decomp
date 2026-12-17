#include "overlay_asset_entry.h"

extern OverlayAssetEntry D_L05_00349EA0[];

/* PAL: from rac3-decomp's func_L04_004BB2E0 */
s32 func_L05_005FE048(u32 id, OverlayAssetVector *v0, OverlayAssetVector *v1)
{
    u32 index = id >> 16;
    OverlayAssetEntry *entry = NULL;

    if (index < 12) {
        OverlayAssetEntry *candidate = &D_L05_00349EA0[index];
        if (candidate->active != 0 && candidate->id == (id & 0xFFFF)) {
            entry = candidate;
        }
    }

    if (entry != NULL) {
        entry->v0 = *v0;
        entry->v1 = *v1;
        return 1;
    }
    return 0;
}
