#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern void flush_cache(s32);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking_pal(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void level_messages_load(void *, void *);
extern void file_decompress_from_disc_buffer(s32, void *);
extern u8 level_asset_pointers[];
extern u8 disc_file_table_short[];
extern u8 game_settings[];

typedef struct {
    u8 pad0[0xC];
    s32 language_offsets[1];
} LevelMessageTable;

// PAL version of func_L00_00593FD0: draw a table entry selected by the current index,
// then hand its subentry for the language byte to a handler; language 0 takes the
// second subentry on PAL.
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
    disc_read_blocking_pal(0, base, *(s32 *)(s + 0xCC08) + *(s32 *)(s + 0xCBB4),
                  *(s32 *)(s + 0xCC0C), 0, 0, 0);
    flush_cache(0);
    file_decompress_from_disc_buffer(base, entry);
    flush_cache(0);
    if (entry->language_offsets[0] != 0) {
        if (game_settings[0xBD] == 0) {
            level_messages_load((u8 *)entry + entry->language_offsets[1], &local);
        } else {
            level_messages_load((u8 *)entry + entry->language_offsets[game_settings[0xBD]], &local);
        }
    }
}
