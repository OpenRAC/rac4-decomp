/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern void projectile_path_follow_ground(s32, u8 *, s32, s32);
extern void up_vector_on_magnetic_surface(s32, u8 *, u8 *);
extern f32 throw_gravity_l01;

/* Moves a shot by its velocity, turning it with the ground below, then adds gravity to the
   velocity along the local up direction. The place before the move is kept at +0x60 of the
   pvars. */
void projectile_apply_motion(u8 *moby) {
    u8 *position;
    u8 *pvars;
    vu0_q old_position;
    vu0_q velocity;
    u8 *velocity_ptr;
    vu0_q current_position;
    vu0_q new_position;
    s32 ground_slot;
    s32 hero;
    u8 *up_ptr;
    f32 gravity;
    vu0_q up;
    f32 gravity_step;
    vu0_q turned_velocity;
    f32 downward_step;
    vu0_q fall;
    vu0_q new_velocity;

    position = (moby + 0x10);
    pvars = *(u8 **)(moby + 0xAC);
    old_position = *(vu0_q *)(moby + 0x10);
    velocity = *(vu0_q *)(pvars + 0x40);
    velocity_ptr = (pvars + 0x40);
    *(vu0_q *)(pvars + 0x60) = old_position;
    current_position = *(vu0_q *)(moby + 0x10);
    new_position = vu0_add_xyz(current_position, velocity);
    *(vu0_q *)(moby + 0x10) = new_position;
    ground_slot = *(s32 *)(pvars + 0xA0);
    projectile_path_follow_ground(ground_slot, velocity_ptr, 0, 0);
    hero = *(s32 *)(pvars + 0x90);
    up_ptr = (pvars + 0x80);
    up_vector_on_magnetic_surface(hero, position, up_ptr);
    gravity = throw_gravity_l01;
    up = *(vu0_q *)(pvars + 0x80);
    gravity_step = (gravity * 0.000400000019f);
    turned_velocity = *(vu0_q *)(pvars + 0x40);
    downward_step = -(gravity_step);
    fall = vu0_scale_f(up, downward_step);
    new_velocity = vu0_add_xyz(turned_velocity, fall);
    *(vu0_q *)(pvars + 0x80) = fall;
    *(vu0_q *)(pvars + 0x40) = new_velocity;
}
