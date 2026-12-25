/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/audio/L01_0062CA38.c, with the US names. */
#include "overlay_asset_entry.h"

/* Sets the float at offset 8 of the pool record with the given id. Returns 1 if the record is
   active, else 0. */
s32 func_L01_00627AB8(u32 id, f32 value)
{
    OverlayAssetEntry *entry = find_overlay_asset_entry(id);

    if (entry != NULL) {
        entry->f08 = value;
        return 1;
    }
    return 0;
}
