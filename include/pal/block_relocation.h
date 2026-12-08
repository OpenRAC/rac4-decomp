#ifndef PAL_BLOCK_RELOCATION_H
#define PAL_BLOCK_RELOCATION_H

#include "common.h"

typedef void PalRelocationLookup(u32 id, s32 *origin, s32 *count, const void **payload);
typedef s32 PalRelocationHandler(u32 source, u32 destination, u32 offset, u32 mode,
                                 s32 count, const void *payload);

extern void func_00126E20(s32 mode);

static inline void pal_relocate_block(u32 base, u32 key, u32 mode, u32 entry,
                                      PalRelocationLookup *lookup,
                                      PalRelocationHandler *forward,
                                      PalRelocationHandler *reverse)
{
    s32 origin;
    s32 count;
    const void *payload;
    u32 delta = key ^ mode;
    u32 id = entry >> 1;
    s32 odd = entry & 1;
    u32 *marker;

    if (!odd) {
        marker = (u32 *)(base - 0x14);
    } else {
        marker = (u32 *)(base - delta - 0x14);
    }

    if (!odd) {
        *marker = (u32)marker;
        lookup(id, &origin, &count, &payload);
        forward(base, base + delta, base - origin, mode, count, payload);
    } else {
        *marker = 0;
        lookup(id, &origin, &count, &payload);
        reverse(base - delta, base, base - delta - origin, mode, count, payload);
    }
    func_00126E20(0);
    func_00126E20(2);
}

#endif
