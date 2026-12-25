#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    f32 f00[8];
    f32 f20[8];
    u8 pad40[0x20];
    f32 f60[8];
    u16 f80[8];
    u8 f90;
    u8 count;
} CompactEntries;

/* Removes entry i from a cell list by shifting the later ones down; the third array is not
   shifted. Returns 1. */
s32 cell_list_remove(CompactEntries *entries, s32 index)
{
    if (entries == NULL)
        return 1;
    if (index < 0)
        return 1;
    if (index >= entries->count)
        return 1;

    entries->count--;
    for (; index < entries->count; index++) {
        entries->f00[index] = entries->f00[index + 1];
        entries->f20[index] = entries->f20[index + 1];
        entries->f60[index] = entries->f60[index + 1];
        entries->f80[index] = entries->f80[index + 1];
    }
    return 1;
}
