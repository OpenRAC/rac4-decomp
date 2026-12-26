/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x30C - 0x260];
    s32 palette;
} Owner;

typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x2E0 - 0x78];
    Owner *owner;
    u8 pad2E4[0x2F1 - 0x2E4];
    u8 spent_barrels;
    u8 pad2F2[2];
    s32 f2F4;
    f32 f2F8;
    u8 pad2FC[0x310 - 0x2FC];
    s32 heat;
    s32 pause;
    u8 pad318[0x324 - 0x318];
    f32 yaw;
    f32 pitch;
    u8 pad32C[0x33D - 0x32C];
    u8 barrel;
    u8 pad33E[2];
    s32 f340;
    u8 pad344[0x352 - 0x344];
    s16 sound;
    u8 pad354[0x370 - 0x354];
    u8 timers[6];
    u8 active;
    u8 pad377[0x4E0 - 0x377];
    vu0_q f4E0;
} WalkerBarrelVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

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
extern void *particle_spawn_class_59(void *, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_class_61(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void walker_validate_targets(Moby *, WalkerBarrelVars *);
extern void walker_clear_targets(Moby *, WalkerBarrelVars *);
extern s32 sound_set_pitch(s16, s32);

/* Whether a sound still plays for an object. */
static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

/* Sets the first lane of a vector in memory. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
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
void walker_update_rocket_barrels(Moby *moby, WalkerBarrelVars *vars, s32 buttons) {
    vu0_q joint[4], muzzle[4];
    vu0_q dir, spot, speed;
    f32 tilt, turn, heat;

    s32 reloads;
    Owner *owner = vars->owner;
    s32 i, fire;

    walker_validate_targets(moby, vars);
    tilt = vars->pitch * (vars->pitch < 0.0f ? 1.25f : 2.5f) + -0.7853982f;
    turn = angle_distance(vars->f2F8, vars->yaw);
    if (turn > 1.5707964f) {
        tilt = lerp_float_pal(-1.5707964f, -3.1415927f - tilt, ratio(turn - 1.5707964f, 1.5707964f));
    } else {
        tilt = lerp_float_pal(tilt, -1.5707964f, ratio(turn, 1.5707964f));
    }
    reloads = vars->f76;
    vars->f4E0 = vu0_axis_quat_of(1, tilt);
    if (reloads != 0) {
        vars->spent_barrels = 0;
    }
    fire = buttons & 0x84;
    for (i = 0; i < 6; i++) {
        timer_tick_byte(&vars->timers[i]);
    }
    if (fire || (vars->spent_barrels == 0 && vars->heat > 0)) {
        if (vars->pause != 0) {
            walker_clear_targets(moby, vars);
            vars->pause = 0;
        }
        if (vars->spent_barrels != 0x3F && vars->active == 0) {
            for (i = 0; i < 6; i++) {
                if (vars->timers[i] == 0 && is_left(vars->spent_barrels, i)) {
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
                vars->spent_barrels |= 1 << i;
                if (vars->spent_barrels == 0x3F) {
                    sound_play_moby_pal(9, 0, moby);
                }
            }
        } else {
            vars->heat = 0;
            vars->active = 0;
        }
    } else {
        vars->heat = 0;
        vars->active = 0;
        if (vars->spent_barrels != 0) {
            if (vars->pause == 0) {
                vars->pause = 7;
            }
            if (timer_tick_pal(&vars->pause)) {
                for (i = 5; i >= 0; i--) {
                    if ((vars->spent_barrels >> i) & 1) {
                        break;
                    }
                }
                if (i < 6) {
                    vars->barrel = i + 1;
                    vars->spent_barrels &= ~(1 << i);
                    vars->timers[i] = 50;
                }
            }
        } else {
            vars->pause = 0;
            if (vars->barrel == 0) {
                walker_clear_targets(moby, vars);
            }
        }
    }
    if (vars->heat != 0) {
        vars->f340 = 0xFF;
    }
    if (vars->spent_barrels != 0 || vars->heat != 0) {
        if (vars->f2F4 != 0) {
            speed = vars->owner->velocity;
            speed = vu0_scale_xyz(speed, vu0_const_x(0x3F000000));
        } else {
            speed = vu0_zero_r();
        }
        for (i = 0; i < 6; i++) {
            if (!is_left(vars->spent_barrels, i) || i + 1 == vars->active) {
                moby_joint_world_matrix_pal(moby, i + 0xD, joint);
                moby_joint_world_matrix_pal(moby, i + 0x13, muzzle);
                if (i + 1 == vars->active) {
                    s32 color;

                    set_x(&dir, rand_range_pal(-0.010000001f, -0.040000003f));
                    dir = vu0_scale_xyz(joint[0], vu0_float_x(vec_x(dir)));
                    heat = ratio(vars->heat, 17.0f);
                    color = color_mix_pal(D_L01_003BDE20[owner->palette][1] | 0x80000000, D_L01_003BDE20[owner->palette][0] | 0x80000000, heat);
                    spot = vu0_join(vu0_pair_mixed(heat * 0.075f + 0.075f, 0.0f), vu0_pair_const(0, 0x3F800000));
                    particle_spawn_class_59(&spot, (s32)moby, color, heat * 105000.0f, i + 0xD, 0, 2, 0, -1, 0, 0, heat * 0.075f, 1.0f);
                    heat += 0.25f;
                    heat = heat < 1.0f ? heat : 1.0f;
                    spot = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_lit_x(-0.1f)), muzzle[3]);
                    dir = vu0_add_xyz(vu0_scale_xyz(dir, vu0_float_x(heat)), speed);
                    particle_spawn_class_61(&spot, &dir, rand_int_pal(5, 8), color, 0, 0x60, 0, heat * 84000.0f, heat * 10500.0f, 0.0012f, 3);
                } else {
                    s32 base, color;

                    set_x(&dir, rand_range_pal(-0.060000002f, -0.120000005f));
                    dir = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_float_x(vec_x(dir))), speed);
                    base = D_L01_003BDE20[owner->palette][0] | 0x60000000;
                    if (vars->spent_barrels == 0x3F) {
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.25f, 0.5f));
                    } else {
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.0f, 0.25f));
                    }
                    spot = vu0_add_xyz(vu0_scale_xyz(joint[0], vu0_lit_x(-0.2f)), muzzle[3]);
                    particle_spawn_class_61(&spot, &dir, rand_int_pal(3, 5), color, 0, 0x70, 0, 105000.0f, 10500.0f, 0.0012f, 3);
                    if (vars->spent_barrels == 0x3F) {
                        heat = rand_range_pal(210000.0f, 262500.0f);
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.2f, 0.3f));
                    } else {
                        heat = rand_range_pal(157500.0f, 210000.0f);
                        color = color_mix_pal(base, 0x60C0C0C0, rand_range_pal(0.1f, 0.2f));
                    }
                    spot = vu0_pack(vu0_pair_const(0x3E19999A, 0), vu0_pair_const(0, 0x3F800000));
                    particle_spawn_class_59(&spot, (s32)moby, color, heat, i + 0xD, 0, 2, 0, -1, 0, 0, 0.075f, 1.0f);
                }
            }
        }
        if (!sound_alive(moby, vars->sound)) {
            vars->sound = sound_play_moby_pal(7, 4, moby);
        }
        if (vars->spent_barrels == 0x3F) {
            sound_set_pitch(vars->sound, 1);
        } else {
            sound_set_pitch(vars->sound, -100);
        }
    } else {
        Sound *sound = sound_from_handle(vars->sound);

        if (sound != 0 && moby == sound->moby && sound->f10) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
    }
}
