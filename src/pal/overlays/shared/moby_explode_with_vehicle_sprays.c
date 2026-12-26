/* cflags: -G16 */
#include "pal/object_effect_0056F370.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void vehicle_explode_sprays(void *, s32);

void moby_explode_with_vehicle_sprays(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        vehicle_explode_sprays(moby, 1);
        finishObjectEffect(moby);
    }
}
