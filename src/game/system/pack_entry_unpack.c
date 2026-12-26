#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 file_decompress_from_disc_buffer(u8 *, s32);
extern u8 *level_pack_buffer[];
extern s32 pack_entry_index_map[];

/* Unpacks entry id of a table in the loaded pack into dest and stores its size; an invalid id
   falls back to entry 0. */
void pack_entry_unpack(s32 id, s32 *out_size, s32 dest)
{
    s32 valid = id < 36;
    u8 *base = level_pack_buffer[0];
    s32 delta = *(s32 *)(base + 0xC);
    u8 *section = base + delta;
    s32 count = *(s32 *)section;
    s32 **entries = (s32 **)(section + 0x10);
    s32 mapped;
    s32 offset;

    if (valid) {
        mapped = pack_entry_index_map[id];
        if (mapped != -1 && mapped < count && entries[mapped] != 0) {
            goto selected;
        }
    }
    id = 0;

selected:
    offset = pack_entry_index_map[id];
    *out_size = file_decompress_from_disc_buffer(section + (s32)entries[offset], dest);
}
