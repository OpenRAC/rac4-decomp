#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range(f32, f32);
extern void moby_joint_world_position_pal(u8 *object, s32 bone, u8 *out);
typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Wait until private state exists, then seed its aim and pose once +0x20 is clear. */
s32 moby_sheet_init(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    f32 rate;
    u8 *out;

    if (!state) {
        if (object[0x20] == 0)
            object[0x20]++;
        return 1;
    }
    if (object[0x20])
        return 0;
    rate = rand_range(0.01f, 0.14f);
    out = state + 0x30;
    *(s32 *)(state + 0x18) = 0x7C;
    *(s32 *)(state + 4) = -1;
    *(f32 *)(state + 0xC) = rate;
    moby_joint_world_position_pal(object, 0, out);
    moby_set_state((Obj *)object, 1, -1);
    return 1;
}
