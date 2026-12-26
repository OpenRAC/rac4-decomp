#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct { u8 pad0[0x20]; s32 key; u8 pad1[2]; u16 next; u8 pad2[0x8]; } Ent;
extern u16 tactical_buckets[];
extern Ent tactical_cells[];
/* Returns 1 when a cell is in a bucket's chain, writing its place key if asked; also 1 for a
   bucket out of range. */
s32 tactical_bucket_contains(u16 bucket, u16 cell, s32 *key)
{
    u16 i;
    if (bucket >= 0x1000) {
        return 1;
    }
    if (cell == 0x801) {
        return 0;
    }
    i = tactical_buckets[bucket];
    while (i != 0x801) {
        if (i == cell) {
            if (key != 0) {
                *key = tactical_cells[cell].key;
            }
            return 1;
        }
        i = tactical_cells[i].next;
    }
    return 0;
}
