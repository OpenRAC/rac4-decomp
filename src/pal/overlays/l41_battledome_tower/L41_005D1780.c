/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0061BF68. */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x2FEA];
    u8 slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} HeroRecord;

extern s32 *hero_count_ptr;
extern HeroRecord D_00347AA0[];

/* Returns the player slot of the given hero record, or -1 when it is not in the active hero
   list. */
s32 func_L41_005D1780(const HeroRecord *hero)
{
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        const HeroRecord *other = &D_00347AA0[i];
        if (hero == other) {
            return other->slot;
        }
    }
    return -1;
}
