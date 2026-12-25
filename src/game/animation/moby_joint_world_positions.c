/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 moby_joint_position(u8 *, s32);

/* Writes to out the world positions of count of the moby's joints: scaled, rotated and translated. */
void moby_joint_world_positions(u8 *moby, s32 count, s32 *joints, vu0_q *out)
{
    f32 scale = *(f32 *)(moby + 0x70) * 0.0009765625f;
    s32 i;

    for (i = 0; i < count; i++) {
        out[i] = vu0_scale_xyz(*(vu0_q *)moby_joint_position(moby, joints[i]), vu0_float_x(scale));
        out[i] = vu0_turn(out[i], (vu0_q *)(moby + 0xC0));
        out[i] = vu0_add_xyz(out[i], *(vu0_q *)(moby + 0x10));
    }
}
