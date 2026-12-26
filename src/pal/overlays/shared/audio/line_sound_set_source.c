#include "overlay_asset_entry.h"
#include "names/pal/levels.h"

/* PAL: from rac3-decomp's func_L04_004BB348, constants adapted */
s32 line_sound_set_source(u32 id, s32 f10, s32 f14, s32 f18)
{
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->f10 = f10;
        entry->f14 = f14;
        entry->f18 = f18;
        return 1;
    }
    return 0;
}
