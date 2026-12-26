/* cflags: -G16 */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/game_data.h"

extern PalEffectQuad D_002212B0;
extern s32 is_online_game;
#define OBJECT_EFFECT_QUAD D_002212B0
#define OBJECT_EFFECT_MODE D_0021EDD4
#include "object_effect.h"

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
