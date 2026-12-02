#include "overlay_asset_entry.h"

s32 func_L01_0062CA38(u32 id, f32 value)
{
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->f08 = value;
        return 1;
    }
    return 0;
}
