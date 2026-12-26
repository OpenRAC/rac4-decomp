#include "common.h"
#include "names/pal/levels.h"

void moby_jump_sync_anim(void *object, f32 x, f32 y, f32 z);
void func_00474368(void *object, s32 state, s32 arg);

s32 station_boss_action_callback(void *object, s32 event)
{
    switch (event) {
        case 1:
            moby_jump_sync_anim(object, 0.0f, 15.0f, 30.0f);
            break;

        case 4:
            func_00474368(object, 1, 0);
            break;
    }

    return 1;
}
