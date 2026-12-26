#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_set_state(void *, u8, s32);
extern void moby_launch_forward(f32, f32);
extern void moby_jump_sync_anim(f32, f32, f32);

/* State handler that sets two speeds on event 0, runs `moby_jump_sync_anim` on event 1 and restarts
   the state at +0x68 on event 4. Returns 1. */
s32 roaming_attacker_jump_event(u8 *moby, s32 event) {
    switch (event) {
    case 0:
        moby_launch_forward(0.06666667f, 0.13333334f);
        break;
    case 1:
        moby_jump_sync_anim(7.0f, 19.0f, 31.0f);
        break;
    case 4:
        moby_set_state(moby, moby[0x68], -1);
        break;
    }
    return 1;
}
