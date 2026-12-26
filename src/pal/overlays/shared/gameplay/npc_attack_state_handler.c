#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 moby_compute_anim_time(u8 *);
extern void moby_mover_turn_to_point(u8 *arg0, vu0_q arg1);
extern s32 moby_mover_hold_position_ntsc(void *arg0);
extern s32 anim_passed_frame_mp(u8 *moby, f32 value);
extern int ball_damage_pushed_at_joint_ntsc(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);
extern s32 moby_stop_action_ntsc(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 a, s32 lvl, void (*cb)(s32, s32), s32 fa, s32 fc, s32 fb, f32 f);
extern void npc_attack_launch_update(s32, s32);

// Event 1: calls `moby_mover_turn_to_point` with vars+0x50 if `moby_compute_anim_time` < 9 else `moby_mover_hold_position_ntsc`, then `ball_damage_pushed_at_joint_ntsc`
// if `anim_passed_frame_mp`(9) else `moby_stop_action_ntsc` if `moby_compute_anim_time` > 22; event 4: `moby_start_action` with `npc_attack_launch_update`. Returns 1.
s32 npc_attack_state_handler(u8 *moby, s32 arg1) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (arg1) {
    case 1:
        if (moby_compute_anim_time(moby) < 9.0f) {
            moby_mover_turn_to_point(moby, *(vu0_q *)(vars + 0x50));
        } else {
            moby_mover_hold_position_ntsc(moby);
        }
        if (anim_passed_frame_mp(moby, 9.0f) != 0) {
            ball_damage_pushed_at_joint_ntsc(0.5f, (f32)vars[0x350], 1.0f, moby, 0,
                              (*(u16 *)(vars + 0x6C) & 0x1000) ? 0x800 : 1, 0, 1, 1);
        } else if (moby_compute_anim_time(moby) > 22.0f) {
            moby_stop_action_ntsc(moby, vars[0x123], 0);
        }
        break;
    case 4:
        moby_start_action((s32)moby, 6, npc_attack_launch_update, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}
