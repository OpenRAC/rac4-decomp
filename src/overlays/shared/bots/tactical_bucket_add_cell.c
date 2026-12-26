#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 tactical_bucket_contains(u32 a0, u32 a1, s32 a2);
extern u16 tactical_buckets_short[];
extern u8 tactical_cells_short[];

/* Store val at index idx of the u16 table `tactical_buckets_short` and move the old entry into the 0x26 field of the 48-byte entry val in `tactical_cells_short`; always returns 1. */
s32 tactical_bucket_add_cell(u16 idx, u16 val)
{
    u16 old;
    u8 *e;

    if (idx < 0x1000 && val != 0x801) {
        if (tactical_bucket_contains(idx, val, 0) == 0) {
            e = tactical_cells_short + val * 0x30;
            old = tactical_buckets_short[idx];
            tactical_buckets_short[idx] = val;
            *(u16 *)(e + 0x26) = old;
            return 1;
        }
        return 1;
    }
    return 1;
}
