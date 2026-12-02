#ifndef RAC4_OVERLAY_ASSET_ENTRY_H
#define RAC4_OVERLAY_ASSET_ENTRY_H

#include "common.h"

typedef int OverlayAssetVector __attribute__((mode(TI)));

typedef struct {
    u16 id;
    u8 pad02[6];
    f32 f08;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    OverlayAssetVector v0;
    OverlayAssetVector v1;
    u8 active;
    u8 pad41[15];
} OverlayAssetEntry;

extern OverlayAssetEntry D_0034CF60[];

static inline OverlayAssetEntry *find_overlay_asset_entry(u32 id)
{
    u32 index = id >> 16;
    OverlayAssetEntry *entry = NULL;

    if (index < 12) {
        OverlayAssetEntry *candidate = &D_0034CF60[index];
        if (candidate->active != 0 && candidate->id == (id & 0xFFFF)) {
            entry = candidate;
        }
    }
    return entry;
}

#endif
