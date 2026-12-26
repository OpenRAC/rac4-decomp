/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void sound_play_moby_pal(s32, s32, u8 *);
extern void moby_joint_world_matrix_pal(u8 *, s32, vu0_q *);
extern vu0_q combat_bot_pick_attack_point(u8 *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void func_L01_00498AA0(u8 *, vu0_q, vu0_q, vu0_q, f32);


/* Aims along the second axis of the joint frame and spawns an effect at ground height. */
void combat_bot_spawn_ground_strike(u8 *moby, s32 joint) {
    vu0_q m[4];
    vu0_q dir;
    u8 *vars = *(u8 **)(moby + 0xAC);

    sound_play_moby_pal(0x11, 0, moby);
    moby_joint_world_matrix_pal(moby, joint, m);
    dir = vu0_resize_own_ones(&m[1], 0.6f);
    {
        vu0_q pos = combat_bot_pick_attack_point(moby);
        f32 z = collision_ground_height(pos, 0, 0, 0.5f, 32.0f);
        func_L01_00498AA0(moby, m[3], dir, vu0_set_z(pos, vu0_float_x(z)), (f32)vars[0x288]);
    }
}
