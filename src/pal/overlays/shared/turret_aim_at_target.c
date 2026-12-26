/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    void *f1C;
} Entry;

extern f32 fabsf(f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);
extern void moby_joint_world_position_pal(u8 *, s32, vu0_q *);
extern Entry *sound_from_handle(s16);
extern void sound_keep_playing_on_moby(s32 *, s32, s32);
extern void sound_stop_handle(s32);
extern void joint_set_turn_between_angles(void *, vu0_q, void *, void *);
extern vu0_q D_L00_00222390;

void turret_aim_at_target(u8 *moby)
{
    Vec4 local;
    vu0_q saved[2];
    Vec4 a, b;
    vu0_q d, d2;
    f32 angle;
    u8 *vars;
    Entry *entry;

    local.q = *(vu0_q *)(moby + 0xF0);
    vars = *(u8 **)(moby + 0xAC);
    angle = math_atan2_pal(vec_x(*(vu0_q *)(vars + 0x130)) - vec_x(*(vu0_q *)(moby + 0x10)),
                          vec_y(*(vu0_q *)(vars + 0x130)) - vec_y(*(vu0_q *)(moby + 0x10)));
    angle_approach_accel_pal((f32 *)(moby + 0xF8), angle, (f32 *)(vars + 0x250), 0.0033510325f, 0.0050265486f, 0.25132743f, 0);
    moby_joint_world_position_pal(moby, 0, &a.q);
    moby_joint_world_position_pal(moby, 1, &b.q);
    d = vu0_sub_xyz(vu0_lerp_xyz(a.q, b.q, vu0_const_x(0x3F000000)), *(vu0_q *)(vars + 0x130));
    d2 = vu0_sum_xy(vu0_square(d));
    d2 = vu0_sqrt_slot_into(d2, &saved[0], d2);
    saved[1] = d2;
    angle = math_atan2_pal(vu0_read_x(d2), vec_z(d));
    angle_approach_accel_pal((f32 *)(vars + 0x260), angle, (f32 *)(vars + 0x254), 0.0033510325f, 0.0050265486f, 0.25132743f, 0);
    *(f32 *)(vars + 0x238) = *(f32 *)(vars + 0x1B8) = *(f32 *)(vars + 0x260);
    if (moby[0x20] == 3) {
        sound_keep_playing_on_moby((s32 *)(vars + 0x274), (s32)moby, 3);
    } else if (fabsf(*(f32 *)(vars + 0x250)) > 0.0f) {
        sound_keep_playing_on_moby((s32 *)(vars + 0x274), (s32)moby, 4);
    } else {
        entry = sound_from_handle(*(s16 *)(vars + 0x274));
        if (entry != 0 && moby == entry->f1C && entry->f10 != 0) {
            sound_stop_handle(*(s32 *)(vars + 0x274));
            *(s32 *)(vars + 0x274) = -1;
        }
    }
    joint_set_turn_between_angles(vars + 0x50, D_L00_00222390, &local, moby + 0xF0);
}
