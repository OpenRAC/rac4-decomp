/* cflags: -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u64 f30;
    u8 pad38[0x67 - 0x38];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

typedef struct Vars {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s32 f8;
    s32 fC;
    s32 f10[2];
    u8 pad18[4];
    f32 f1C;
    u8 pad20[0x54 - 0x20];
    s16 f54;
} Vars;

typedef struct Hero {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x266D - 0xB0];
    u8 is_local;
    u8 pad266E[0x2EF4 - 0x266E];
    void *vehicle;
} Hero;

typedef struct Vehicle {
    u8 pad0[0x1F0];
    vu0_q position;
    u8 pad200[0x270 - 0x200];
    vu0_q spawn_position;
    vu0_q spawn_rotation;
    u8 pad290[0x2B0 - 0x290];
    Moby *moby;
    u8 pad2B4[4];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0x2CC - 0x2C0];
    s32 idle_frames;
    s32 respawn_timer;
    u8 pad2D4[4];
    u32 flags;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
    f32 max_health;
    u8 pad2F0[0x30C - 0x2F0];
    s32 team;
    u8 pad310[4];
    s32 last_damage_time;
    u8 pad318[0x330 - 0x318];
    s32 spawn_effect;
    Moby *spawn_pad;
} Vehicle;

typedef struct Hook {
    s32 f0;
    u8 pad4[0x88 - 0x4];
    Vehicle *(*f88)(Moby *);
    u8 pad8C[0xBC - 0x8C];
    void (*fBC)(Moby *, s32);
} Hook;

typedef struct Sound {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct Profile {
    u8 pad0[0x218];
    s32 f218;
} Profile;

typedef struct Colors {
    u32 f0;
    u32 f4;
} Colors;

extern Sound *sound_from_handle(s16);
extern s32 color_mix_pal(s32, s32, f32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void matrix_get_euler_angles_pal(vu0_q *, vu0_q *);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern Vehicle *vehicle_get(s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern s32 vehicle_delivery_start(void *, Moby *, Moby *, s32);
extern void func_L01_005AC970(Moby *, s32, s32);
extern void vehicle_pad_init(Moby *);
extern s32 func_L01_004DDB60(Moby *);
extern s32 vehicle_pad_moby_in_range(Moby *, Moby *);
extern void vehicle_pad_update(Moby *);
extern void pad_store_pulse_color(Moby *, f32 *, s32, s32, f32);
extern s32 func_L02_006619D0(void);
extern Vehicle *vehicle_find_by_moby(Moby *);
extern Profile online_session_state_pal;
extern s32 game_frame_count;
extern s8 *match_rules;
extern s32 multiplayer_match_mode;
extern s32 D_221280;
extern Moby *D_002214F4;
extern Hero *hero_pointers_pal[];
extern f32 vehicle_pad_turn_angles_l01[];
extern f32 vehicle_pad_spawn_heights_l01[];
extern Colors D_L01_003BDDC8[];

f32 vehicle_spawn_pad_offset_distance = 4.0f;

/* Whether a sound still plays for an object. */
static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->f1C) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

/* Shows on a vehicle which team's pad it stands on. */
static __inline__ void mark_team(Vehicle *vehicle, Vars *vars) {
    vehicle->flags |= 0x400;
    if (vars->f8 == 0) {
        vehicle->flags = (vehicle->flags & 0xFFFFFDFF) | 0x100;
    } else if (vars->f8 == 1) {
        vehicle->flags = (vehicle->flags & 0xFFFFFEFF) | 0x200;
    }
}

/* A number as a flag of one byte. */
static __inline__ u8 as_flag(s32 on) {
    return on;
}


/* Updates a vehicle pad: brings its vehicles in, marks them with the team, repairs those that stand on it and draws its glow. */
void vehicle_spawn_pad_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Moby *spawn = NULL;
    Hook *hook = NULL;
    s32 side;

    if (moby->state == 0) {
        vehicle_pad_init(moby);
        return;
    }
    if ((moby->f30 & (0x8208L << 29)) == (0x8200L << 23) && moby->collision == 0) {
        return;
    }
    for (side = -1; side < 2; side++) {
        s32 id = side < 0 ? vars->f0 : vars->f10[side];

        if (id == -1) {
            continue;
        }
        if (moby->state == 1) {
            if (vars->f4) {
                spawn = &D_002214F4[id];
                hook = class_vtable_get_pal(spawn->class_id, 6, 0xD0);
                if (hook != NULL) {
                    Vehicle *vehicle = hook->f88(spawn);

                    if (vehicle != NULL && vehicle->driver == NULL && vehicle->passenger == NULL) {
                        if (multiplayer_match_mode == 1) {
                            switch (hook->f0) {
                            case 0:
                                if (match_rules[0] == 0) {
                                    spawn = NULL;
                                }
                                break;
                            case 1:
                                if (match_rules[1] == 0) {
                                    spawn = NULL;
                                }
                                break;
                            case 3:
                                if (match_rules[4] == 0) {
                                    spawn = NULL;
                                }
                                break;
                            case 5:
                                if (match_rules[3] == 0) {
                                    spawn = NULL;
                                }
                                break;
                            case 6:
                                if (match_rules[2] == 0) {
                                    spawn = NULL;
                                }
                                break;
                            }
                        }
                    } else {
                        spawn = NULL;
                    }
                } else {
                    spawn = NULL;
                }
                vars->f4 = 0;
            }
        }
        if (multiplayer_match_mode == 0 && vars->fC != -1) {
            if (spawn != NULL) {
                Vehicle *vehicle = hook->f88(spawn);

                if (spawn->f67 != 7) {
                    spawn = NULL;
                } else if (vehicle->spawn_effect) {
                    spawn = NULL;
                } else {
                    s32 wanted;
                    s32 j;
                    Hero *hero;

                    wanted = 1;
                    if (spawn->class_id == 0x2054) {
                        wanted = 0;
                        for (j = 0, hero = hero_pointers_pal[0]; j < 10; hero = hero_pointers_pal[++j]) {
                            if (hero != NULL && hero->vehicle == NULL && cuboid_contains_point(&hero->position, vars->fC, 0)) {
                                wanted = 1;
                                break;
                            }
                        }
                    } else {
                        for (j = 0, hero = hero_pointers_pal[0]; j < 10; hero = hero_pointers_pal[++j]) {
                            if (hero != NULL && !cuboid_contains_point(&hero->position, vars->fC, 0)) {
                                wanted = 0;
                                break;
                            }
                        }
                    }
                    if (!wanted) {
                        spawn = NULL;
                    }
                }
                if (spawn != NULL) {
                    vu0_q turn[3];
                    vu0_q rows[3];
                    Vehicle *vehicle;
                    const vu0_q *m = moby->basis;
                    s32 acc;

                    matrix_make_rotation_z(turn, vehicle_pad_turn_angles_l01[hook->f0]);
                    rows[0] = vu0_turn_row(turn[0], m[0], m[1], m[2], acc);
                    rows[1] = vu0_turn_row(turn[1], m[0], m[1], m[2], acc);
                    rows[2] = vu0_turn_row(turn[2], m[0], m[1], m[2], acc);
                    if (hook != NULL) {
                        hook->fBC(spawn, 0);
                        spawn->f67 = 8;
                    }
                    spawn->position = vu0_add_xyz(moby->position, vu0_scale_xyz(m[2], vu0_load_x(vehicle_pad_spawn_heights_l01[hook->f0])));
                    matrix_get_euler_angles_pal(rows, &spawn->fF0);
                    if (side >= 0) {
                        f32 sign = side == 0 ? 1.0f : -1.0f;
                        vu0_q shift = vu0_scale_xyz(m[0], vu0_load_x(vehicle_spawn_pad_offset_distance));

                        shift = vu0_scale_xyz(shift, vu0_float_x(sign));
                        spawn->position = vu0_add_xyz(spawn->position, shift);
                    }
                    vehicle = vehicle_find_by_moby(spawn);
                    if (vehicle != NULL) {
                        vehicle->spawn_position = spawn->position;
                        vehicle->spawn_rotation = spawn->fF0;
                        vehicle->position = spawn->position;
                    }
                }
            }
            vars->f4 = 1;
        }
        if (spawn != NULL) {
            Vehicle *vehicle = vehicle_find_by_moby(spawn);
            if (vehicle == NULL) {
                return;
            }
            if (vars->f8 != 10) {
                if (spawn->f67 == 8 || spawn->f67 == 10 || spawn->f67 == 7 || vehicle_pad_moby_in_range(moby, spawn)) {
                    mark_team(vehicle, vars);
                }
            }
            if (spawn->f67 == 8) {
                spawn->f67 = 7;
                vehicle->spawn_pad = moby;
                vehicle->spawn_effect = vehicle_delivery_start(&D_221280, spawn, moby, vars->f8);
                if (vehicle->spawn_effect) {
                    vehicle->respawn_timer = 200;
                } else {
                    vehicle->respawn_timer = 1;
                }
            }
        }
        if (multiplayer_match_mode == 1) {
            break;
        }
    }

    if (game_frame_count % 20 == 0 && multiplayer_match_mode == 1) {
        Vehicle *vehicle;
        s32 i;

        for (vehicle = vehicle_get(0), i = 0; i < func_L02_006619D0(); vehicle = vehicle_get(++i)) {
            if (vehicle != NULL && vehicle->moby != NULL && vars->f8 != 10 &&
                (vehicle->team == 10 || vehicle->team == vars->f8) && vehicle->driver == NULL && vehicle->passenger == NULL &&
                vehicle->health > 0.0f && vehicle_pad_moby_in_range(moby, vehicle->moby)) {
                mark_team(vehicle, vars);
                vehicle->idle_frames = 0;
            }
        }
    }

    if ((game_frame_count + 5) % 30 == 0) {
        if (func_L01_004DDB60(moby)) {
            Vehicle *vehicle;
            s32 i;

            vars->f6 = 0;
            for (vehicle = vehicle_get(0), i = 0; i < func_L02_006619D0(); vehicle = vehicle_get(++i)) {
                if (vehicle != NULL && vehicle->moby != NULL &&
                    (multiplayer_match_mode != 1 || vars->f8 == 10 || vehicle->team == vars->f8) && vehicle->health < vehicle->max_health &&
                    vehicle->health > 0.0f && vehicle->moby->f67 != 7 && vehicle->moby->f67 != 8 &&
                    vehicle->moby->f67 != 9 && vehicle->moby->f67 != 11 && vehicle->moby->f67 != 10 &&
                    vehicle_pad_moby_in_range(moby, vehicle->moby)) {
                    vars->f6 = as_flag(1);
                    if (vehicle->driver != NULL && !vehicle->driver->is_local) {
                        continue;
                    }
                    if (vehicle->passenger != NULL &&
                        ((vehicle->driver != NULL && !vehicle->driver->is_local) || !vehicle->passenger->is_local)) {
                        continue;
                    }
                    if (vehicle->last_damage_time + 2083 < online_session_state_pal.f218) {
                        f32 step;

                        if (multiplayer_match_mode == 1) {
                            step = vehicle->max_health;
                            if (vehicle->health < step * 0.3f) {
                                step = step * 0.02f;
                            } else if (vehicle->health < step * 0.6f) {
                                step = step * 0.015f;
                            } else {
                                step = step * 0.01f;
                            }
                            step = MAX(step, 2.0f);
                        } else {
                            step = vehicle->max_health * 0.1f;
                        }
                        vehicle_event_send(vehicle, (s32)(fmin_asm(vehicle->health + step, vehicle->max_health + 1.0f) * 100.0f), 15, -1);
                    }
                }
            }
        }
    }
    if (vars->f6) {
        if (!sound_alive(moby, vars->f54)) {
            sound_stop_handle(vars->f54);
            vars->f54 = sound_play_moby_pal(1, 4, moby);
        }
    } else {
        sound_stop_handle(vars->f54);
    }
    vehicle_pad_update(moby);
    if (vars->f5 == 0) {
        u32 inner;
        u32 outer;
        s32 edge;
        f32 before;

        if (multiplayer_match_mode == 1) {
            inner = D_L01_003BDDC8[vars->f8].f0;
            outer = D_L01_003BDDC8[vars->f8].f4;
        } else {
            inner = D_L01_003BDDC8[0].f0;
            outer = D_L01_003BDDC8[0].f4;
        }
        edge = color_mix_pal(outer & 0xFF000000, outer, 0.6f);
        inner = color_mix_pal(inner & 0xFF000000, inner, 0.6f);
        before = vars->f1C;
        pad_store_pulse_color(moby, &vars->f1C, inner, edge, 0.09424779f);
        if (before > 0.0f && vars->f1C < 0.0f) {
            sound_play_moby_pal(0, 0, moby);
        }
        func_L01_005AC970(moby, 15, 10);
    } else if (vars->f8 == 10) {
        func_L01_005AC970(moby, 15, 10);
    } else {
        func_L01_005AC970(moby, 15, vars->f8);
    }
}
