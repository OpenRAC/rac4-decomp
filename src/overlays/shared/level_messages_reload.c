#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void flush_cache(s32);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void level_messages_load(void *, void *);
extern void func_L00_005DB000(s32, void *);
extern u8 level_asset_pointers[];
extern u8 disc_file_table_short[];
extern u8 language_setting_view[];
#define D_00171DF5 (D_00171DF5_[0])

typedef struct {
    u8 pad0[0xC];
    s32 language_offsets[1];
} LevelMessageTable;

// Draw a table entry selected by the current index, then hand its subentry to a handler.
void level_messages_reload(void) {
    u8 *g = level_asset_pointers;
    u8 *s = disc_file_table_short;
    s32 base;
    LevelMessageTable *entry;
    s32 local;

    base = *(s32 *)(g + 0xC);
    entry = (LevelMessageTable *)(base + (*(s32 *)(s + 0xCC0C) << 11));
    local = *(s32 *)(g + 0x80);
    disc_read_wait(1);
    disc_read_blocking(0, base, *(s32 *)(s + 0xCC08) + *(s32 *)(s + 0xCBB4),
                  *(s32 *)(s + 0xCC0C), 0, 0, 0);
    flush_cache(0);
    func_L00_005DB000(base, entry);
    flush_cache(0);
    if (entry->language_offsets[0] != 0) {
        level_messages_load((u8 *)entry + entry->language_offsets[language_setting], &local);
    }
}
