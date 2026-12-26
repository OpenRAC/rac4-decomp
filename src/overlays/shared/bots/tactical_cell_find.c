#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct { u8 pad0[0x20]; s32 key; u8 pad1[2]; u16 next; u8 pad2[0x8]; } Ent;
extern u16 tactical_buckets[];
extern Ent tactical_cells[];
/* Looks up the tactical map cell of a place in its hash bucket. Returns 1 with the cell's index
   when found (or for a bucket out of range, without writing), else 0. */
s32 tactical_cell_find(u16 bucket, s32 key, u16 *found)
{
    u16 cell;
    if (bucket >= 0x1000) {
        return 1;
    }
    cell = tactical_buckets[bucket];
    while (cell != 0x801) {
        if (tactical_cells[cell].key == key) {
            if (found != 0) {
                *found = cell;
            }
            return 1;
        }
        cell = tactical_cells[cell].next;
    }
    return 0;
}
