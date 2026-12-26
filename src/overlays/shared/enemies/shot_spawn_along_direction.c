/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/levels.h"

extern u8 *bot_projectile_spawn(u8 *, vu0_q *, vu0_q *, s32, vu0_q *, f32, f32);

/* Passes the point 300 units along dir from pos to the underlying helper. */
u8 *shot_spawn_along_direction(u8 *owner, vu0_q *pos, vu0_q *dir, s32 flag, f32 speed, f32 arg6)
{
    vu0_q target;

    vu0_offset_xyz(&target, pos, dir, 0x43960000); /* 300.0f */
    return bot_projectile_spawn(owner, pos, dir, flag, &target, speed, arg6);
}
