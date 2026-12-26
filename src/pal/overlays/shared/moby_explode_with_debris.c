/* cflags: -G16 */
#include "pal/object_effect_0056F370.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_explode_debris(void *, s32);

void moby_explode_with_debris(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        moby_explode_debris(moby, 1);
        finishObjectEffect(moby);
    }
}
