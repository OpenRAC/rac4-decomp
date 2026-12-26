#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 staging_buffer_pool_short[];

typedef struct {
    s32 address;
    s32 size_qwords;
    s32 tag;
    s32 unkC;
} StagingBlock;

extern StagingBlock staging_buffer_entries[];
extern void copy_aligned(void *, const void *, u32);

/* Appends data to a staging buffer and records an entry with its address, size and tag. Copies
   count qwords but reserves size qwords; returns the entry index, -1 when the buffer lacks room
   or -2 when 64 entries are used. */
s32 staging_buffer_add_block(s32 source, s32 copy_qwords, s32 size_qwords, s32 tag)
{
    s32 next_count;
    s32 index;
    s32 size_bytes;

    size_bytes = size_qwords << 4;
    if (staging_buffer_pool_short[1] - (staging_buffer_pool_short[12] - staging_buffer_pool_short[0]) < size_bytes) {
        return -1;
    }
    if (staging_buffer_pool_short[13] == 0x40) {
        return -2;
    }
    copy_aligned((void *)staging_buffer_pool_short[12], (const void *)source, (u32)(copy_qwords << 4));
    next_count = staging_buffer_pool_short[13];
    index = next_count;
    next_count++;
    staging_buffer_entries[index].address = staging_buffer_pool_short[12];
    staging_buffer_entries[index].size_qwords = size_qwords;
    staging_buffer_entries[index].tag = tag;
    staging_buffer_pool_short[13] = next_count;
    staging_buffer_pool_short[12] += size_bytes;
    return index;
}
