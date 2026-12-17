/* cflags: -Wuninitialized */
#include "common.h"
#include "pal/scene_slot.h"
extern SceneSlot *D_L01_00222990;

extern u8 D_00230280[];

s32 func_L01_00524350(s32 index)
{
    s32 result;
    SceneSlotState *state;

    if (((SceneSlotPlayer *)D_00230280)->actor->mode != 0x13)
        return 0;
    state = D_L01_00222990[index].state;
    result = 0;
    if (state->f104 != 0 && state->f105 != 0)
        result = state->f106 == 0;
    return result;
}

