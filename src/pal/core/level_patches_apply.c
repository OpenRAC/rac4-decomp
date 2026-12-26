#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 mask[3];
    u32 offset;
} Record;

typedef struct {
    u8 pad0[8];
    s32 active;
    u8 padC[4];
    Record records[100];
} Table;

extern Table *level_patch_table;
extern u8 level_patch_load_address[];
extern s32 overlay_load_sections(u8 *, u32);

/* Visit records selected by the next channel and count calls. */
s32 level_patches_apply(s32 channel)
{
    Table *table = level_patch_table;
    s32 count = 0;

    if (table != NULL && table->active) {
        s32 i;
        s32 word;
        u32 bit;

        channel = (s32)((u32)channel + 1);
        if ((u32)channel >= 82)
            channel = 0;
        word = channel / 32;
        bit = 1U << (channel & 31);
        for (i = 0; i < 100 && table->records[i].offset; i++) {
            if (table->records[i].mask[word] & bit) {
                overlay_load_sections((u8 *)(table->records[i].offset + (u32)level_patch_table), (u32)level_patch_load_address);
                count++;
            }
        }
    }
    return count;
}
