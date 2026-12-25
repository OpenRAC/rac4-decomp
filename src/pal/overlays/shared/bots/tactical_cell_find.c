#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

enum {
    BUCKET_COUNT = 0x1000,
    END_OF_CHAIN = 0x801,
    ENTRY_SIZE = 0x30,
    ENTRY_KEY_OFFSET = 0x20,
    ENTRY_NEXT_OFFSET = 0x26
};

extern u16 tactical_buckets[];
extern u8 D_24F120[];

/* Looks up the tactical map cell of a place in its hash bucket. Returns 1 with the cell's index
   when found (or for a bucket out of range, without writing), else 0. */
s32 tactical_cell_find(u16 bucket, s32 key, u16 *found)
{
    u16 entry;

    if (bucket >= BUCKET_COUNT)
        return 1;

    entry = tactical_buckets[bucket];
    if (entry != END_OF_CHAIN) {
        u32 table = (u32)D_24F120;
        u32 keys = table + ENTRY_KEY_OFFSET;
        do {
            s32 offset = entry * ENTRY_SIZE;

            if (*(const s32 *)(offset + keys) == key) {
                if (found != NULL)
                    *found = entry;
                return 1;
            }
            entry = *(const u16 *)(offset + table + ENTRY_NEXT_OFFSET);
        } while (entry != END_OF_CHAIN);
    }

    return 0;
}

/* Returns 1 when a cell is in a bucket's chain, writing its place key if asked; also 1 for a
   bucket out of range. */
s32 tactical_bucket_contains(u16 bucket, u16 index, s32 *key)
{
    u16 entry;

    if (bucket >= BUCKET_COUNT)
        return 1;
    if (index == END_OF_CHAIN)
        return 0;

    entry = tactical_buckets[bucket];
    if (entry != END_OF_CHAIN) {
        u32 table = (u32)D_24F120;
        u32 keys = table + ENTRY_KEY_OFFSET;

        do {
            if (entry == index) {
                if (key != NULL)
                    *key = *(const s32 *)(entry * ENTRY_SIZE + keys);
                return 1;
            }
            entry = *(const u16 *)(entry * ENTRY_SIZE + table + ENTRY_NEXT_OFFSET);
        } while (entry != END_OF_CHAIN);
    }

    return 0;
}
