#include "common.h"
#include "names/game.h"

s32 func_004259B0(s32, s32, s32);
s32 moby_set_state(s32, s32, s32);

/* When there is an effect object, makes the moby its owner and sets the moby to state 2. */
void func_00420E20(s32 moby, s32 effect) {
    if (effect != 0) {
        func_004259B0(effect, moby, 0);
        moby_set_state(moby, 2, -1);
    }
}
