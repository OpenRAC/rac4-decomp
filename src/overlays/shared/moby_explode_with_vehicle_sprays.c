/* cflags: -G16 */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern PalEffectQuad D_L00_00222290;
extern s32 is_multiplayer;
#define OBJECT_EFFECT_QUAD D_L00_00222290
#define OBJECT_EFFECT_MODE D_0021E6B4
#include "object_effect.h"

extern void vehicle_explode_sprays(void *, s32);

/* Start the effect and switch the object to its next state. */
void moby_explode_with_vehicle_sprays(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        vehicle_explode_sprays(moby, 1);
        finishObjectEffect(moby);
    }
}
