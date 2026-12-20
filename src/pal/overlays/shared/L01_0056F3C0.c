/* cflags: -mvu0-use-vf0-vf2 */
#include "pal/spawn_slot.h"

extern f32 func_00454208(f32, f32);

/* Face the owner before spawning or reusing the object. */
u8 *func_L01_0056F3C0(vu0_q pos, SpawnSlot *slot, u8 *target, u8 *owner)
{
    SpawnRotation rotation;
    vu0_q delta = vu0_sub_xyz(*(vu0_q *)(owner + 0x180), pos);
    f32 angle = func_00454208(vec_x(delta), vec_y(delta));

    rotation.x[0] = 0.0f;
    rotation.x[1] = 0.0f;
    rotation.x[2] = angle;
    rotation.x[3] = 0.0f;
    return func_L01_0056F280(pos, rotation, slot, target, owner);
}
