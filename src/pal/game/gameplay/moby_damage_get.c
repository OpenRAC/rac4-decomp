#include "pal/moby_hit_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* Return a matching hit record and clear the object's slot on a rejected hit when requested. */
u8 *moby_damage_get(u8 *moby, s32 mask, s32 preserve)
{
    PalMobyHitRecord *record = &damage_queue[moby[0x2C]];

    if (record->flags & (u32)mask) {
        return (u8 *)record;
    }
    if (!preserve) {
        moby[0x2C] = 0xFF;
    }
    return NULL;
}
