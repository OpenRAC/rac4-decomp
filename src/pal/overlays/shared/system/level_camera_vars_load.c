#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u32 offset;
    u32 size;
} AssetSpan;

typedef struct {
    u8 pad00[0x1C];
    s32 reference;
} AssetBounds;

extern u32 gameplay_camera_table_l00;
extern s32 level_camera_count;
extern void mem_copy_quadword_pairs(void *, const void *, u32);

/* Copy the referenced asset spans and replace their indices with destination addresses. */
void level_camera_vars_load(AssetSpan *table, const u8 *source, u32 *position) {
    s32 i = 0;
    AssetBounds *base;

    if (level_camera_count > 0) {
        base = (AssetBounds *)gameplay_camera_table_l00;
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
                mem_copy_quadword_pairs((void *)*position, input, size);
                entry->offset = *position;
                *position += size;
            }
            i++;
            base = (AssetBounds *)gameplay_camera_table_l00;
        } while (i < level_camera_count);
    }
}
