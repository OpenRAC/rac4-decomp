#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_set_state(void *, u8, s32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);

/* Dispatches actions one and four and returns success. */
s32 shield_boss_action_callback(void *obj, s32 action)
{
    switch (action) {
    case 1:
        moby_jump_sync_anim(obj, 0.0f, 15.0f, 30.0f);
        break;
    case 4:
        moby_set_state(obj, 1, 0);
        break;
    }
    return 1;
}
