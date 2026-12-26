#include "common.h"
#include "names/game.h"

s32 effect_set_owner(s32, s32, s32);
s32 moby_set_state(s32, s32, s32);

/* When there is an effect object, makes the moby its owner and sets the moby to state 2. */
void effect_attach_owner(s32 moby, s32 effect) {
    if (effect != 0) {
        effect_set_owner(effect, moby, 0);
        moby_set_state(moby, 2, -1);
    }
}
