/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x225 - 0x78];
    u8 spent;
    u8 pad226[2];
    s32 walker;
    f32 heading;
    u8 pad230[0x244 - 0x230];
    s32 heat;
    s32 pause;
    u8 pad24C[8];
    void *target;
    f32 yaw;
    f32 pitch;
    u8 pad260[8];
    s32 f268;
    u8 pad26C[6];
    s16 sound;
    u8 pad274[4];
    u8 timers[6];
    u8 active;
    u8 pad27F[0x2B0 - 0x27F];
    vu0_q velocity;
    u8 pad2C0[0x3D0 - 0x2C0];
    vu0_q f3D0;
} Vars;

typedef struct {
    u8 pad0[0x20];
    s32 (*get_missile_target)(void *, vu0_q *);
} Info;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 is_playing;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

extern s32 level_shot_color;
extern vu0_q collision_hit_point;
extern s32 D_00223220;
extern s32 D_L01_003BDE20[][4];

extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_byte(u8 *);
extern f32 angle_distance(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void *func_L00_006195F0__pal(void *, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Info *turret_get_target_interface(Moby *);
extern Moby *turret_fire_missile(Moby *, vu0_q, s32, void *);
extern s32 sound_set_pitch(s16, s32);

/* Whether a sound still plays for an object. */
static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->is_playing) {
            alive = 1;
        }
    }
    return alive;
}

/* Sets the first lane of a vector in memory. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

/* Puts a barrel's muzzle into from; whether something stands between it and a point. */
static __inline__ s32 is_blocked(Moby *moby, s32 joint, vu0_q *from, vu0_q *to) {
    moby_joint_world_position_pal(moby, joint, from);
    return coll_test_line(from, to, 0, moby, 0);
}

/* One number as a part of another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Whether a barrel is not spent yet. */
static __inline__ s32 is_left(s32 spent, s32 i) {
    return ((spent >> i) ^ 1) & 1;
}

/* Tilts the six barrels, spends them one after the other while the trigger is held, and draws the flames of those that burn. dir is read before it is set, as on the disc: only its x is set first. */
void turret_update_missile_barrels(Moby *moby, Vars *vars, s32 buttons) {
    vu0_q joint[4], muzzle[4];
    vu0_q aim, from;
    vu0_q dir, spot, speed;
    f32 tilt, turn, heat;
    vu0_q word, lean;
    s32 reloads;
    s32 i, fire;

    tilt = vars->pitch * (vars->pitch < 0.0f ? 1.25f : 2.5f) + -0.7853982f;
    turn = angle_distance(vars->heading, vars->yaw);
    if (turn > 1.5707964f) {
        tilt = lerp_float_pal(-1.5707964f, -3.1415927f - tilt, ratio(turn - 1.5707964f, 1.5707964f));
    } else {
        tilt = lerp_float_pal(tilt, -1.5707964f, ratio(turn, 1.5707964f));
    }
    reloads = vars->f76;
    lean = vu0_axis_turn(1, tilt * 0.5f, word);
    vu0_axis_done(word);
    vars->f3D0 = lean;
    if (reloads != 0) {
        vars->spent = 0;
    }
    fire = buttons & 0x84;
    for (i = 0; i < 6; i++) {
        timer_tick_byte(&vars->timers[i]);
    }
    if (fire || (vars->spent == 0 && vars->heat > 0)) {
        if (vars->pause != 0) {
            vars->pause = 0;
        }
        if (vars->spent != 0x3F && vars->active == 0) {
            for (i = 0; i < 6; i++) {
                if (vars->timers[i] == 0 && is_left(vars->spent, i)) {
                    vars->heat = 0;
                    vars->active = i + 1;
                    break;
                }
            }
        }
        if (vars->active != 0) {
            if (++vars->heat > 17) {
                i = vars->active - 1;
                vars->heat = 0;
                vars->active = 0;
                vars->spent |= 1 << i;
            }
        } else {
            vars->heat = 0;
            vars->active = 0;
        }
    } else {
        vars->heat = 0;
        vars->active = 0;
        if (vars->spent != 0) {
            if (vars->pause == 0) {
                vars->pause = 7;
            }
            if (timer_tick_pal(&vars->pause)) {
                for (i = 5; i >= 0; i--) {
                    if ((vars->spent >> i) & 1) {
                        break;
                    }
                }
                if (i < 6) {
                    s32 hit = 0;
                    Info *info;

                    vars->spent &= ~(1 << i);
                    vars->timers[i] = 100;
                    info = turret_get_target_interface(moby);
                    if (info->get_missile_target != 0) {
                        hit = info->get_missile_target(vars->target, &aim);
                    }
                    if (!hit) {
                        aim = vector_from_angles_pal(&D_00223220, 70.0f, vars->yaw, -vars->pitch);
                        aim = vu0_add_xyz(aim, moby->position);
                        if (is_blocked(moby, i + 0xD, &from, &aim)) {
                            aim = collision_hit_point;
                        }
                    }
                    turret_fire_missile(moby, aim, i, 0);
                }
            }
        } else {
            vars->pause = 0;
        }
    }
    if (vars->heat != 0) {
        vars->f268 = 0xFF;
    }
    if (vars->spent != 0 || vars->heat != 0) {
        if (vars->walker != 0) {
            speed = vars->velocity;
            speed = vu0_scale_xyz(speed, vu0_const_x(0x3F000000));
        } else {
            speed = vu0_zero_r();
        }
        for (i = 0; i < 6; i++) {
            if (!is_left(vars->spent, i) || i + 1 == vars->active) {
                moby_joint_world_matrix_pal(moby, i + 0xD, joint);
                moby_joint_world_matrix_pal(moby, i + 0x13, muzzle);
                if (i + 1 == vars->active) {
                    s32 color;

                    set_x(&dir, rand_range_pal(-0.010000001f, -0.040000003f));
                    dir = vu0_scale_xyz(joint[0], vu0_float_x(vec_x(dir)));
                    heat = ratio(vars->heat, 17.0f);
                    color = color_mix_pal(D_L01_003BDE20[level_shot_color][1] | 0x80000000, D_L01_003BDE20[level_shot_color][0] | 0x80000000, heat);
                    spot = vu0_join(vu0_pair_mixed(heat * 0.075f + 0.075f, 0.0f), vu0_pair_const(0, 0x3F800000));
                    func_L00_006195F0__pal(&spot, (s32)moby, color, heat * 105000.0f, i + 0xD, 0, 2, 0, -1, 0, 0, heat * 0.075f, 1.0f);
                    heat += 0.25f;
                    heat = heat < 1.0f ? heat : 1.0f;
                    spot = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_lit_x(-0.1f)), muzzle[3]);
                    dir = vu0_add_xyz(vu0_scale_xyz(dir, vu0_float_x(heat)), speed);
                    func_L00_0061AB40(&spot, &dir, rand_int_pal(5, 8), color, 0, 0x60, 0, heat * 84000.0f, heat * 10500.0f, 0.0012f, 3);
                } else {
                    s32 base, color;

                    set_x(&dir, rand_range_pal(-0.060000002f, -0.120000005f));
                    dir = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_float_x(vec_x(dir))), speed);
                    base = D_L01_003BDE20[level_shot_color][0] | 0x60000000;
                    if (vars->spent == 0x3F) {
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.25f, 0.5f));
                    } else {
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.0f, 0.25f));
                    }
                    spot = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_lit_x(-0.2f)), muzzle[3]);
                    func_L00_0061AB40(&spot, &dir, rand_int_pal(3, 5), color, 0, 0x70, 0, 105000.0f, 10500.0f, 0.0012f, 3);
                    if (vars->spent == 0x3F) {
                        heat = rand_range_pal(210000.0f, 262500.0f);
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.2f, 0.3f));
                    } else {
                        heat = rand_range_pal(157500.0f, 210000.0f);
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.1f, 0.2f));
                    }
                    spot = vu0_pack(vu0_pair_const(0x3E19999A, 0), vu0_pair_const(0, 0x3F800000));
                    func_L00_006195F0__pal(&spot, (s32)moby, color, heat, i + 0xD, 0, 2, 0, -1, 0, 0, 0.075f, 1.0f);
                }
            }
        }
        if (!sound_alive(moby, vars->sound)) {
            vars->sound = sound_play_moby_pal(7, 4, moby);
        }
        if (vars->spent == 0x3F) {
            sound_set_pitch(vars->sound, 1);
        } else {
            sound_set_pitch(vars->sound, -100);
        }
    } else {
        Sound *sound = sound_from_handle(vars->sound);

        if (sound != 0 && moby == sound->moby && sound->is_playing) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
    }
}
