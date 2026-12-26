/* cflags: -Wuninitialized */
#include "common.h"
#include "pal/scene_slot.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 cameras[];

/* Returns 1 when the first camera's actor is in mode 0x13 and the slot's state has +0x104 and
   +0x105 set and +0x106 clear, else 0. */
s32 camera_scene_is_running(s32 index)
{
    s32 result;
    SceneSlotState *state;

    if (((SceneSlotPlayer *)cameras)->actor->mode != 0x13)
        return 0;
    state = D_L01_00222A90[index].state;
    result = 0;
    if (state->f104 != 0 && state->f105 != 0)
        result = state->f106 == 0;
    return result;
}

s32 camera_scene_is_showing(s32 index)
{
    SceneSlotBinding *binding;

    if (((SceneSlotPlayer *)cameras)->actor->mode != 0x13)
        return 0;
    binding = &D_L01_00222A90[index].state->object->data->binding;
    if (camera_scene_is_running(index) != 0 && binding->f14 >= 2)
        return 1;
    return 0;
}
