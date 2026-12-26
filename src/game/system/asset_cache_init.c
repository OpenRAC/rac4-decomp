#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct AssetCacheEntry {
    s32 f0;
    s32 unpacker;
    u8 pad8[0xC];
} AssetCacheEntry;

typedef struct Block {
    s32 owner;
    u8 *data;
    s32 count;
    u8 busy;
} Block;

typedef struct MemoryLayout {
    u8 pad0[0xC];
    u8 *packet_buffer_a;
    u8 *packet_buffer_b;
} MemoryLayout;

extern AssetCacheEntry asset_cache_entries[32];
extern Block sound_cache_blocks[32];
extern u8 asset_cache_block_memory[];
extern MemoryLayout memory_layout[];
extern s32 current_level[1];

extern s32 fill_words(void *, s32, s32);
extern s32 asset_cache_get_object(s32);

/* Clears the voice and block tables, gives every voice its number's value, and hands out the 28 sound blocks: three in the
 * fixed buffer and 25 in two parts of the heap. A block's count is its size in steps of 0x4C00 bytes. */
void asset_cache_init(void) {
    s32 i;
    s32 n;
    u8 *data;
    u8 busy;

    fill_words(asset_cache_entries, 0, sizeof(asset_cache_entries));
    fill_words(sound_cache_blocks, 0, sizeof(sound_cache_blocks));
    for (i = 0; i < 32; i++) {
        asset_cache_entries[i].unpacker = asset_cache_get_object(i);
    }
    n = 0;
    data = asset_cache_block_memory;
    sound_cache_blocks[n].data = data;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = 0;
    n++;
    sound_cache_blocks[n].data = data + 0x9800;
    sound_cache_blocks[n].count = 1;
    sound_cache_blocks[n].busy = 0;
    n++;
    sound_cache_blocks[n].data = data + 0xE400;
    sound_cache_blocks[n].count = 1;
    sound_cache_blocks[n].busy = 0;
    n++;
    data = memory_layout[0].packet_buffer_a + 0x6C000;
    busy = current_level[0] > 0;
    sound_cache_blocks[n].data = data;
    sound_cache_blocks[n].count = 8;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x26000;
    sound_cache_blocks[n].count = 4;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x39000;
    sound_cache_blocks[n].count = 4;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x4C000;
    sound_cache_blocks[n].count = 4;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x5F000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x68800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x72000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x7B800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x85000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x8E800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x98000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xA1800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xAB000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xB4800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xBE000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xC7800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xD1000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xDA800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xE4000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0xED800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    data = memory_layout[0].packet_buffer_b + 0x11C000;
    sound_cache_blocks[n].data = data;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x9800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x13000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x1C800;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
    sound_cache_blocks[n].data = data + 0x26000;
    sound_cache_blocks[n].count = 2;
    sound_cache_blocks[n].busy = busy;
    n++;
}
