/* cflags: -mvu0-use-vf0-vf2 */
#include "pal/spawn_slot.h"
#include "names/game.h"
#include "names/levels.h"

extern u8 *spawn_wave_create_moby(vu0_q pos, SpawnRotation rotation, SpawnSlot *slot, u8 *target, u8 *owner);

extern f32 math_atan2(f32, f32);

/* Face the owner before spawning or reusing the object. */
u8 *spawn_wave_create_moby_facing_player(vu0_q pos, SpawnSlot *slot, u8 *target, u8 *owner)
{
    SpawnRotation rotation;
    vu0_q delta = vu0_sub_xyz(*(vu0_q *)(owner + 0x180), pos);
    f32 angle = math_atan2(vec_x(delta), vec_y(delta));

    rotation.x[0] = 0.0f;
    rotation.x[1] = 0.0f;
    rotation.x[2] = angle;
    rotation.x[3] = 0.0f;
    return spawn_wave_create_moby(pos, rotation, slot, target, owner);
}
