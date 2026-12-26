#include "common.h"
#include "names/levels.h"

s32 encounter_member_get_target_zone(void *object);
void target_list_update(void *object);

/* If the byte at pvars+0x458 is set, stores `encounter_member_get_target_zone`'s result at pvars+0x340, then
   calls `target_list_update`. */
void cannon_boss_update_targeting(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);

    if (vars[0x458] != 0) {
        *(s32 *)(vars + 0x340) = encounter_member_get_target_zone(moby);
    }

    target_list_update(moby);
}
