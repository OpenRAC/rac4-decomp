#include "common.h"
#include "names/game.h"

typedef struct { u8 pad00[0xF8]; f32 angle; } SpinMoby;
extern SpinMoby *func_0046D820(s32 index);
extern f32 angle_add(f32 angle, f32 delta);
extern void func_0046E728(SpinMoby *object);
extern void moby_update_pose(SpinMoby *object);
extern void moby_update_bounds(SpinMoby *object);

/* Turns the moby returned by func_0046D820(0) by 2*pi/256 and updates it. */
void func_0054D3A8(void)
{
    SpinMoby *moby = func_0046D820(0);
    moby->angle = angle_add(moby->angle, 0.02454369328916072845458984375f);
    func_0046E728(moby);
    moby_update_pose(moby);
    moby_update_bounds(moby);
}
