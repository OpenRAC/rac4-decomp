#include "common.h"
#include "names/game.h"

s32 moby_step_jump(void);
void moby_cancel_jump(s32);
void moby_start_death(s32, s32, s32);

/* Steps a moby's jump and acts on the result: starts the death reaction when the jump ends with
   destroy, otherwise ends the jump. */
void moby_update_jump(s32 moby) {
    s32 result;

    result = moby_step_jump();
    if (result & 1) {
        if (result & 2) {
            moby_start_death(moby, -1, 1);
        }
    } else if (result & 2) {
        moby_cancel_jump(moby);
    }
}
