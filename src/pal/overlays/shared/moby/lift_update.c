/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x50];
    u8 rider_state[0x50];
    s32 top_cuboid;
    s32 bottom_cuboid;
    u8 padA8[8];
    f32 speed;
    s32 sound_handle;
    f32 pulse_angle;
    u8 go_up;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x60 - 0x21];
    s32 color;
    u8 pad64[5];
    u8 call_state;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    vu0_q rotation;
} Moby;

typedef struct {
    vu0_q rows[8];
} Cuboid;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Cuboid *level_cuboids;
extern void lift_init(Moby *);
extern void lift_sync_linked_parts(Moby *);
extern s32 lift_is_hero_on_wanted_side(Moby *);
extern s32 func_L05_003E4730(Moby *);
extern s32 lift_has_player_on(Moby *);
extern f32 lift_lowest_clear_height(Moby *, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern void joint_set_turn_between_angles(void *, vu0_q, vu0_q *, vu0_q *);

static __inline__ void start_sound(Moby *moby) {
    if (moby->class_id == 0x2607) {
        sound_play_moby_pal(0, 0, moby);
    } else if (moby->class_id == 0x2450) {
        sound_play_moby_pal(1, 0, moby);
    }
}

static __inline__ void stop_sound(Moby *moby) {
    if (moby->class_id == 0x2607) {
        sound_play_moby_pal(2, 0, moby);
    } else if (moby->class_id == 0x2450) {
        sound_play_moby_pal(2, 0, moby);
    }
}

static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->owner) {
        alive = sound->playing != 0;
    }
    return alive;
}

static __inline__ s32 is_above(vu0_q place, f32 z) {
    return vec_z(place) >= z;
}

static __inline__ s32 is_below(vu0_q place, f32 z) {
    return vec_z(place) <= z;
}

/* Moves the lift's height towards to. */
static __inline__ void slide(Moby *moby, f32 *speed, f32 to) {
    f32 z = vu0_lane_z(moby->position);

    math_approach_accel(&z, speed, to, 0.004f, 0.004f, 0.32000002f);
    moby->position = vu0_set_z(moby->position, vu0_load_x(z));
}

/* Runs a lift: its light pulses, it calls for the players or lets them go, rides up and down between its two places, and carries what stands on it. */
void lift_update(Moby *moby) {
    vu0_q turn[1];
    vu0_q old;
    Vars *vars;

    if (moby->state == 0) {
        lift_init(moby);
    }
    vars = moby->vars;
    vars->pulse_angle = angle_add_pal(vars->pulse_angle, 0.06283186f);
    moby->color = color_mix_pal(0x80A0A0A0, 0x80404040, fabs_asm(math_sin(vars->pulse_angle)));
    old = moby->position;
    turn[0] = moby->rotation;
    switch (moby->call_state) {
    case 1:
        if (func_L05_003E4730(moby)) {
            if (moby->state == 1 || moby->state == 2) {
                vars->go_up = 1;
                start_sound(moby);
            } else {
                vars->go_up = 0;
                stop_sound(moby);
            }
            moby->call_state = 2;
        } else {
            s32 open = lift_is_hero_on_wanted_side(moby);

            if (vars->go_up != open) {
                vars->go_up = open;
                if (open == 1) {
                    start_sound(moby);
                } else {
                    stop_sound(moby);
                }
            }
        }
        break;
    case 2:
        if ((vars->go_up == 0 && moby->state == 1) || (vars->go_up == 1 && moby->state == 3)) {
            if (!lift_has_player_on(moby)) {
                moby->call_state = 1;
            }
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (vars->go_up == 1) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->go_up == 0) {
            func_00474368(moby, 4, -1);
        } else {
            f32 end = vu0_lane_z(level_cuboids[vars->top_cuboid].rows[3]);

            slide(moby, &vars->speed, end);
            if ((u8)is_above(moby->position, end)) {
                moby->position = vu0_set_z(moby->position, vu0_float_x(end));
                func_00474368(moby, 3, -1);
            }
            lift_sync_linked_parts(moby);
        }
        break;
    case 3:
        if (vars->go_up == 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (vars->go_up == 1) {
            func_00474368(moby, 2, -1);
        } else {
            f32 end = vu0_lane_z(level_cuboids[vars->bottom_cuboid].rows[3]);

            slide(moby, &vars->speed, lift_lowest_clear_height(moby, end));
            if ((u8)is_below(moby->position, end)) {
                moby->position = vu0_set_z(moby->position, vu0_float_x(end));
                func_00474368(moby, 1, -1);
            }
            lift_sync_linked_parts(moby);
        }
        break;
    }
    if (moby->state == 2 || moby->state == 4) {
        if (!sound_alive(moby, vars->sound_handle)) {
            if (moby->class_id == 0x2607) {
                vars->sound_handle = sound_play_moby_pal(1, 4, moby);
            } else if (moby->class_id == 0x2450) {
                vars->sound_handle = sound_play_moby_pal(0, 4, moby);
            }
        }
        func_L05_003E4730(moby);
    } else if (vars->sound_handle != -1) {
        if (moby->class_id == 0x2607) {
            sound_stop_by_index(1, moby);
            vars->sound_handle = -1;
        } else if (moby->class_id == 0x2450) {
            sound_stop_by_index(0, moby);
            vars->sound_handle = -1;
        }
    }
    joint_set_turn_between_angles(vars->rider_state, vu0_sub_xyz(moby->position, old), &turn[0], &moby->rotation);
}
