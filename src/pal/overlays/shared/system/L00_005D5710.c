#include "common.h"

typedef struct {
    u32 offset;
    u32 size;
} AssetSpan;

typedef struct {
    u8 pad00[0x1C];
    s32 reference;
} AssetBounds;

extern u32 D_L00_002221D0;
extern s32 D_L00_002221D4;
extern void func_00453FE8(void *, const void *, u32);

/* Copy the referenced asset spans and replace their indices with destination addresses. */
void func_L00_005D5710(AssetSpan *table, const u8 *source, u32 *position) {
    s32 i = 0;
    AssetBounds *base;

    if (D_L00_002221D4 > 0) {
        base = (AssetBounds *)D_L00_002221D0;
        do {
            AssetBounds *row = (AssetBounds *)((u32)(i * sizeof(*base)) + (u32)base);
            s32 ref = row->reference;

            if (ref < 0) {
                row->reference = 0;
            } else {
                AssetSpan *entry = (AssetSpan *)((u32)(ref * sizeof(*table)) + (u32)table);
                u32 size = entry->size;
                const u8 *input = source + entry->offset;
                row->reference = *position;
                func_00453FE8((void *)*position, input, size);
                entry->offset = *position;
                *position += size;
            }
            i++;
            base = (AssetBounds *)D_L00_002221D0;
        } while (i < D_L00_002221D4);
    }
}
