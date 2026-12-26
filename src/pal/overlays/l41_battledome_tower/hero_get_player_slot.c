/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0061BF68. */
#include "common.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x2FEA];
    u8 slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} HeroRecord;

extern s32 *hero_count_ptr;
extern HeroRecord local_heroes[];

/* Returns the player slot of the given hero record, or -1 when it is not in the active hero
   list. */
s32 hero_get_player_slot(const HeroRecord *hero)
{
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        const HeroRecord *other = &local_heroes[i];
        if (hero == other) {
            return other->slot;
        }
    }
    return -1;
}
