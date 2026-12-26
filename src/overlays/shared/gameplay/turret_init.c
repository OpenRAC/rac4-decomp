/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q turn;
    vu0_q rows[2];
} Limb;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Shape;

typedef struct {
    u8 pad00[0x24];
    Shape *shape;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x28];
    s32 tint_color;
    u8 pad64[0xC];
    f32 scale;
    u8 pad74[0x4A];
    u8 fBE;
    u8 padBF[0x39];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad000[0x50];
    f32 health;
    s32 max_health;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad05B[9];
    f32 f64;
    u8 pad068[0x24];
    u8 f8C;
    u8 pad08D[0x10B];
    f32 f198;
    s32 f19C;
    u8 pad1A0[4];
    s32 f1A4;
    u8 pad1A8[0xD];
    u8 f1B5;
    u8 pad1B6[0x1E];
    s32 f1D4;
    u8 pad1D8[0x14];
    s32 f1EC;
    u8 pad1F0[0x35];
    u8 spent_missiles;
    u8 pad226[2];
    f32 walker;
    f32 heading;
    f32 pitch;
    union {
        f32 value;
        s32 word;
    } heading_speed;
    f32 pitch_speed;
    f32 barrel_spin;
    f32 f240;
    f32 f244;
    f32 f248;
    f32 f24C;
    f32 f250;
    u8 pad254[4];
    f32 missile_yaw;
    f32 missile_pitch;
    f32 missile_yaw_speed;
    f32 missile_pitch_speed;
    s32 f268;
    u8 pad26C[8];
    f32 f274;
    u8 missile_timers[6];
    u8 active_missile;
    u8 pad27F;
    u8 f280;
    u8 pad281[0x3F];
    Limb arm_joints[2];
    Limb barrel_joints[2];
    Limb head_joint;
} Vars;

/* The bones of the two pairs of limbs. */
s32 turret_first_limb_joints[2] = {0, 2};
s32 turret_second_limb_joints[2] = {1, 3};
extern s32 level_shot_color;

extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_set_target_flags(Moby *, s32);
extern s32 vehicle_color_get(s32);
extern void level_set_shot_color(void);

/* Clears count + 1 bytes, the last one first. */
static __inline__ void clear_back(u8 *p, s32 i) {
    p += i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
}
/* Sets a gun turret up: its size, its default strengths where the level gives none, and its two pairs of limbs and its head. */
s32 turret_init(Moby *moby, Vars *vars) {
    s32 i;
    f32 angle;
    u8 *flags;
    Limb *head;

    level_set_shot_color();
    if (moby->f30 < 9) {
        moby->f30 = 0x88;
    }
    if (moby->f32 < 9) {
        moby->f32 = 0x80;
    }
    vars->f198 = 36.0f;
    vars->f19C = 4;
    moby->f36 |= 0x10;
    moby->scale = moby->shape->scale;
    moby->mode_flags |= 0x5120;
    if (vars->max_health >= 2) {
        vars->health = vars->max_health;
    } else {
        vars->max_health = 400;
        vars->health = 400.0f;
    }
    if (vars->f58 < 2) {
        vars->f58 = 4;
    }
    if (vars->f59 < 2) {
        vars->f59 = 4;
    }
    if (vars->f5A < 2) {
        vars->f5A = 15;
    }
    vars->f64 = 0.95f;
    vars->f1A4 = 0;
    vars->f1B5 = 0;
    vars->f1D4 = 0;
    vars->f8C = 3;
    vars->f1EC = 6;
    moby_set_target_flags(moby, 8);
    moby->fBE &= 0xE7;
    moby->tint_color = vehicle_color_get(level_shot_color);
    vars->heading_speed.word = 0;
    vars->heading = moby->yaw;
    vars->pitch = 0;
    vars->pitch_speed = 0;
    vars->barrel_spin = 0;
    vars->f240 = 0;
    angle = vars->heading_speed.value;
    for (i = 0; i < 2; i++) {
        moby_add_joint_modifier(moby, turret_first_limb_joints[i], &vars->arm_joints[i]);
        vars->arm_joints[i].turn = vu0_axis_quat_half(1, angle);
        moby_add_joint_modifier(moby, turret_second_limb_joints[i], &vars->barrel_joints[i]);
        flags = vars->missile_timers;
        head = &vars->head_joint;
    }
    vars->spent_missiles = 0;
    vars->f244 = 0.0f;
    vars->f248 = 0.0f;
    vars->f24C = 0.0f;
    vars->f250 = 0.0f;
    vars->missile_yaw = moby->yaw;
    vars->missile_pitch = 0.0f;
    vars->missile_yaw_speed = 0.0f;
    vars->missile_pitch_speed = 0.0f;
    clear_back(flags, 5);
    vars->active_missile = 0;
    vars->f268 = 0xFF;
    moby_add_joint_modifier(moby, 10, head);
    vars->f280 = 0;
    vars->walker = 0.0f;
    vars->f274 = 0.0f;
    moby_set_state(moby, 1, -1);
    return 1;
}
