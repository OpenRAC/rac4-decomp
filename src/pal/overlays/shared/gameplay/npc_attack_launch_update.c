/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 moby_compute_anim_time(u8 *);
extern f32 angle_add_pal(f32, f32);
extern s32 moby_motion_move(u8 *, vu0_q, f32);
extern s32 moby_mover_hold_position(u8 *);
extern s32 rand_int_pal(s32, s32);
extern s32 moby_start_action_pal(u8 *, s32, s32, s32, s32, s32, f32);

/* Tells whether a point is more than limit above the ground. */
static __inline__ s32 is_above(const vu0_q *pos, f32 ground, f32 limit) {
    return vu0_lane_z(*pos) - ground > limit;
}

/* Runs a moby's thrown state: in one frame window it launches it and may put it back, otherwise it starts a timer.
   speed is read before it is set, as on the disc: only its w is left over. */
s32 npc_attack_launch_update(u8 *moby, s32 state) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (state) {
    case 1:
        if (moby_compute_anim_time(moby) >= 11.0f && moby_compute_anim_time(moby) < 20.0f) {
            vu0_q speed;
            vu0_q old;
            f32 sc[2];
            f32 angle;
            s32 vf15;

            old = *(vu0_q *)(moby + 0x10);
            angle = angle_add_pal(*(f32 *)(moby + 0xF8), 3.1415927f);
            vu0_sin_cos(angle, sc, vf15);
            speed = vu0_set_xyz(speed, vu0_join(vu0_quad_floats(sc[1] * 0.20000002f, sc[0] * 0.20000002f), vu0_pair_const(0, 0)));
            moby_motion_move(moby, speed, *(f32 *)(moby + 0xF8));
            if (*(s32 *)(vars + 0xF0) & 2) {
                if ((u8)is_above((vu0_q *)(moby + 0x10), *(f32 *)(vars + 0x104), *(f32 *)(vars + 0x1D4))) {
                    *(vu0_q *)(moby + 0x10) = old;
                }
            }
            *(s32 *)(vars + 0x1AC) = 0;
            *(vu0_q *)(vars + 0x210) = 0;
        } else {
            moby_mover_hold_position(moby);
        }
        break;
    case 4:
        moby_start_action_pal(moby, rand_int_pal(8, 10), 0, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}
