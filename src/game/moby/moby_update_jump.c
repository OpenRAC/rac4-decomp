#include "common.h"
#include "names/game.h"

s32 moby_step_jump(void);
void func_00481240(s32);
void func_00484710(s32, s32, s32);

/* Steps a moby's jump and acts on the result: starts the death reaction when the jump ends with
   destroy, otherwise ends the jump. */
void moby_update_jump(s32 moby) {
    s32 result;

    result = moby_step_jump();
    if (result & 1) {
        if (result & 2) {
            func_00484710(moby, -1, 1);
        }
    } else if (result & 2) {
        func_00481240(moby);
    }
}
