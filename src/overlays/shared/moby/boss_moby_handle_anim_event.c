#include "common.h"
#include "names/levels.h"

void moby_jump_sync_anim(void *object, f32 x, f32 y, f32 z);
void moby_set_state_level(void *object, s32 state, s32 arg);

/* Callback for a moby's events: event 1 calls `moby_jump_sync_anim` with 0, 15 and 30, event 4
   returns the moby to state 1. Always returns 1. */
s32 boss_moby_handle_anim_event(void *moby, s32 event)
{
    switch (event) {
        case 1:
            moby_jump_sync_anim(moby, 0.0f, 15.0f, 30.0f);
            break;

        case 4:
            moby_set_state_level(moby, 1, 0);
            break;
    }

    return 1;
}
