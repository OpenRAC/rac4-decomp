#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern void moby_launch_forward(void *, f32, f32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
/* Action callback: event 0 starts it, event 1 updates it, and event 4 returns the object to the
   state held at +0x68. Returns 1. */
s32 creature_23ff_jump_action(u8 *moby, s32 event) {
    switch (event) {
    case 0: moby_launch_forward(moby, 0.06666667f, 0.13333334f); break;
    case 1: moby_jump_sync_anim(moby, 9.0f, 27.0f, 31.0f); break;
    case 4: moby_set_state(moby, moby[0x68], -1); break;
    }
    return 1;
}
