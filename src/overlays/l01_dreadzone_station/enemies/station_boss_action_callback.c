#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void moby_jump_sync_anim(void *object, f32 x, f32 y, f32 z);
void moby_set_state(void *object, s32 state, s32 arg);

/* Handles events 1 and 4 for the object; always reports handled. */
s32 station_boss_action_callback(void *object, s32 event)
{
    switch (event) {
        case 1:
            moby_jump_sync_anim(object, 0.0f, 15.0f, 30.0f);
            break;

        case 4:
            moby_set_state(object, 1, 0);
            break;
    }

    return 1;
}
