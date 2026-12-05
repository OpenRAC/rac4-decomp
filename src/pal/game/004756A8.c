#include "pal/moby_hit_lookup.h"

/* Return a matching hit record and clear the object's slot on a rejected hit when requested. */
u8 *func_004756A8__pal(u8 *moby, s32 mask, s32 preserve)
{
    PalMobyHitRecord *record = &D_002424C0[moby[0x2C]];

    if (record->flags & (u32)mask) {
        return (u8 *)record;
    }
    if (!preserve) {
        moby[0x2C] = 0xFF;
    }
    return NULL;
}
