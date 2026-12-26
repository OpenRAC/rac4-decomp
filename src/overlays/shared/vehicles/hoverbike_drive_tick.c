/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"


extern void hoverbike_probe_ground(u8 *);
extern void hoverbike_spawn_dust(u8 *, u8 *);
extern void hoverbike_update_pitch(u8 *, u8 *);
extern void hoverbike_turn_with_collision(u8 *, u8 *);
extern void hoverbike_update_roll(u8 *, u8 *);
extern void hoverbike_update_axes(u8 *, u8 *);
extern void hoverbike_get_local_velocity(u8 *, u8 *, f32 *, f32 *, f32 *);
extern void hoverbike_update_steer_angle(u8 *, u8 *, s32, f32 *);
extern void hoverbike_update_strafe_speed(u8 *, u8 *, s32, f32 *);
extern void func_L00_0063D200(u8 *, u8 *, s32, f32 *);
extern void hoverbike_set_world_velocity(u8 *, u8 *, f32, f32, f32);
extern void hoverbike_apply_hover_forces(u8 *, u8 *, s32);
extern void hoverbike_collide(u8 *, u8 *);

/* The length of v in x. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

/* Runs one tick of a driven moby: its sub-steps, three tuning values, the move by its velocity, and records the speed. */
void hoverbike_drive_tick(u8 *moby, u8 *owner, s32 arg2)
{
    u8 *vars = *(u8 **)(owner + 0x170);
    f32 x;
    f32 y;
    f32 z;

    hoverbike_probe_ground(moby);
    hoverbike_spawn_dust(moby, owner);
    hoverbike_update_pitch(moby, owner);
    hoverbike_turn_with_collision(moby, owner);
    hoverbike_update_roll(moby, owner);
    hoverbike_update_axes(moby, owner);
    hoverbike_get_local_velocity(moby, owner, &x, &y, &z);
    hoverbike_update_steer_angle(moby, owner, arg2, &x);
    hoverbike_update_strafe_speed(moby, owner, arg2, &y);
    func_L00_0063D200(moby, owner, arg2, &z);
    hoverbike_set_world_velocity(moby, owner, x, y, z);
    hoverbike_apply_hover_forces(moby, owner, arg2);
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(moby + 0x10), *(vu0_q *)(vars + 0x250));
    hoverbike_collide(moby, owner);
    vu0_store_x((f32 *)(vars + 0x2F0), length(*(vu0_q *)(vars + 0x250)));
}
