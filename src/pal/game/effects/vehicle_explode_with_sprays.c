/* cflags: -G16 */
#include "pal/object_effect_0056F370.h"
#include "names/pal/game.h"

extern void vehicle_explode_sprays(void *, s32);

/* Start the effect and switch the object to its next state. */
void vehicle_explode_with_sprays(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        vehicle_explode_sprays(moby, 1);
        finishObjectEffect(moby);
    }
}
