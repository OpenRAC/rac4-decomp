/* cflags: -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u64 f30;
    u8 pad38[0x67 - 0x38];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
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
    vu0_q fA0;
    u8 padB0[0x266D - 0xB0];
    u8 f266D;
    u8 pad266E[0x2EF4 - 0x266E];
    void *f2EF4;
} Hero;

typedef struct Vehicle {
    u8 pad0[0x1F0];
    vu0_q f1F0;
    u8 pad200[0x270 - 0x200];
    vu0_q f270;
    vu0_q f280;
    u8 pad290[0x2B0 - 0x290];
    Moby *f2B0;
    u8 pad2B4[4];
    Hero *f2B8;
    Hero *f2BC;
    u8 pad2C0[0x2CC - 0x2C0];
    s32 f2CC;
    s32 f2D0;
    u8 pad2D4[4];
    u32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 f2E8;
    f32 f2EC;
    u8 pad2F0[0x30C - 0x2F0];
    s32 f30C;
    u8 pad310[4];
    s32 f314;
    u8 pad318[0x330 - 0x318];
    s32 f330;
    Moby *f334;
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
extern s32 color_mix(s32, s32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004FE1F0(vu0_q *, f32);
extern Vehicle *func_0053CC58(s32);
extern void func_0053CCF0(Vehicle *, u32, u16, s32);
extern s32 func_L00_005B5F70(void *, Moby *, Moby *, s32);
extern void func_L00_0061E5D0(Moby *, s32, s32);
extern void func_L01_004DB628(Moby *);
extern s32 func_L01_004DBBC0(Moby *);
extern s32 func_L01_004DBC38(Moby *, Moby *);
extern void vehicle_pad_update(Moby *);
extern void func_L01_005A0228(Moby *, f32 *, s32, s32, f32);
extern s32 func_L01_006ACB58(void);
extern Vehicle *func_L01_006AE9E8(Moby *);
extern Profile online_session_state;
extern s32 game_frame_count;
extern s8 *match_rules;
extern s32 D_0021E824;
extern s32 D_00222B20;
extern Moby *moby_array;
extern Hero *hero_pointers[];
extern f32 D_L01_003AB660[];
extern f32 D_L01_003AB680[];
extern Colors D_L01_003BDC08[];

f32 D_0022225C = 4.0f;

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
    vehicle->f2D8 |= 0x400;
    if (vars->f8 == 0) {
        vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFDFF) | 0x100;
    } else if (vars->f8 == 1) {
        vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFEFF) | 0x200;
    }
}

/* A number as a flag of one byte. */
static __inline__ u8 as_flag(s32 on) {
    return on;
}


/* Updates a vehicle pad: brings its vehicles in, marks them with the team, repairs those that stand on it and draws its glow. */
void func_L01_004DABD0(Moby *moby) {
    Vars *vars = moby->fAC;
    Moby *spawn = NULL;
    Hook *hook = NULL;
    s32 side;

    if (moby->f20 == 0) {
        func_L01_004DB628(moby);
        return;
    }
    if ((moby->f30 & (0x8208L << 29)) == (0x8200L << 23) && moby->f98 == 0) {
        return;
    }
    for (side = -1; side < 2; side++) {
        s32 id = side < 0 ? vars->f0 : vars->f10[side];

        if (id == -1) {
            continue;
        }
        if (moby->f20 == 1) {
            if (vars->f4) {
                spawn = &moby_array[id];
                hook = class_vtable_get(spawn->fBC, 6, 0xD0);
                if (hook != NULL) {
                    Vehicle *vehicle = hook->f88(spawn);

                    if (vehicle != NULL && vehicle->f2B8 == NULL && vehicle->f2BC == NULL) {
                        if (D_0021E824 == 1) {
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
        if (D_0021E824 == 0 && vars->fC != -1) {
            if (spawn != NULL) {
                Vehicle *vehicle = hook->f88(spawn);

                if (spawn->f67 != 7) {
                    spawn = NULL;
                } else if (vehicle->f330) {
                    spawn = NULL;
                } else {
                    s32 wanted;
                    s32 j;
                    Hero *hero;

                    wanted = 1;
                    if (spawn->fBC == 0x2054) {
                        wanted = 0;
                        for (j = 0, hero = hero_pointers[0]; j < 10; hero = hero_pointers[++j]) {
                            if (hero != NULL && hero->f2EF4 == NULL && func_00472518(&hero->fA0, vars->fC, 0)) {
                                wanted = 1;
                                break;
                            }
                        }
                    } else {
                        for (j = 0, hero = hero_pointers[0]; j < 10; hero = hero_pointers[++j]) {
                            if (hero != NULL && !func_00472518(&hero->fA0, vars->fC, 0)) {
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
                    const vu0_q *m = moby->fC0;
                    s32 acc;

                    func_004FE1F0(turn, D_L01_003AB660[hook->f0]);
                    rows[0] = vu0_turn_row(turn[0], m[0], m[1], m[2], acc);
                    rows[1] = vu0_turn_row(turn[1], m[0], m[1], m[2], acc);
                    rows[2] = vu0_turn_row(turn[2], m[0], m[1], m[2], acc);
                    if (hook != NULL) {
                        hook->fBC(spawn, 0);
                        spawn->f67 = 8;
                    }
                    spawn->f10 = vu0_add_xyz(moby->f10, vu0_scale_xyz(m[2], vu0_load_x(D_L01_003AB680[hook->f0])));
                    matrix_get_euler_angles(rows, &spawn->fF0);
                    if (side >= 0) {
                        f32 sign = side == 0 ? 1.0f : -1.0f;
                        vu0_q shift = vu0_scale_xyz(m[0], vu0_load_x(D_0022225C));

                        shift = vu0_scale_xyz(shift, vu0_float_x(sign));
                        spawn->f10 = vu0_add_xyz(spawn->f10, shift);
                    }
                    vehicle = func_L01_006AE9E8(spawn);
                    if (vehicle != NULL) {
                        vehicle->f270 = spawn->f10;
                        vehicle->f280 = spawn->fF0;
                        vehicle->f1F0 = spawn->f10;
                    }
                }
            }
            vars->f4 = 1;
        }
        if (spawn != NULL) {
            Vehicle *vehicle = func_L01_006AE9E8(spawn);
            if (vehicle == NULL) {
                return;
            }
            if (vars->f8 != 10) {
                if (spawn->f67 == 8 || spawn->f67 == 10 || spawn->f67 == 7 || func_L01_004DBC38(moby, spawn)) {
                    mark_team(vehicle, vars);
                }
            }
            if (spawn->f67 == 8) {
                spawn->f67 = 7;
                vehicle->f334 = moby;
                vehicle->f330 = func_L00_005B5F70(&D_00222B20, spawn, moby, vars->f8);
                if (vehicle->f330) {
                    vehicle->f2D0 = 240;
                } else {
                    vehicle->f2D0 = 1;
                }
            }
        }
        if (D_0021E824 == 1) {
            break;
        }
    }

    if (game_frame_count % 20 == 0 && D_0021E824 == 1) {
        Vehicle *vehicle;
        s32 i;

        for (vehicle = func_0053CC58(0), i = 0; i < func_L01_006ACB58(); vehicle = func_0053CC58(++i)) {
            if (vehicle != NULL && vehicle->f2B0 != NULL && vars->f8 != 10 &&
                (vehicle->f30C == 10 || vehicle->f30C == vars->f8) && vehicle->f2B8 == NULL && vehicle->f2BC == NULL &&
                vehicle->f2E8 > 0.0f && func_L01_004DBC38(moby, vehicle->f2B0)) {
                mark_team(vehicle, vars);
                vehicle->f2CC = 0;
            }
        }
    }

    if ((game_frame_count + 5) % 30 == 0) {
        if (func_L01_004DBBC0(moby)) {
            Vehicle *vehicle;
            s32 i;

            vars->f6 = 0;
            for (vehicle = func_0053CC58(0), i = 0; i < func_L01_006ACB58(); vehicle = func_0053CC58(++i)) {
                if (vehicle != NULL && vehicle->f2B0 != NULL &&
                    (D_0021E824 != 1 || vars->f8 == 10 || vehicle->f30C == vars->f8) && vehicle->f2E8 < vehicle->f2EC &&
                    vehicle->f2E8 > 0.0f && vehicle->f2B0->f67 != 7 && vehicle->f2B0->f67 != 8 &&
                    vehicle->f2B0->f67 != 9 && vehicle->f2B0->f67 != 11 && vehicle->f2B0->f67 != 10 &&
                    func_L01_004DBC38(moby, vehicle->f2B0)) {
                    vars->f6 = as_flag(1);
                    if (vehicle->f2B8 != NULL && !vehicle->f2B8->f266D) {
                        continue;
                    }
                    if (vehicle->f2BC != NULL &&
                        ((vehicle->f2B8 != NULL && !vehicle->f2B8->f266D) || !vehicle->f2BC->f266D)) {
                        continue;
                    }
                    if (vehicle->f314 + 2500 < online_session_state.f218) {
                        f32 step;

                        if (D_0021E824 == 1) {
                            step = vehicle->f2EC;
                            if (vehicle->f2E8 < step * 0.3f) {
                                step = step * 0.02f;
                            } else if (vehicle->f2E8 < step * 0.6f) {
                                step = step * 0.015f;
                            } else {
                                step = step * 0.01f;
                            }
                            step = MAX(step, 2.0f);
                        } else {
                            step = vehicle->f2EC * 0.1f;
                        }
                        func_0053CCF0(vehicle, (s32)(fmin_asm(vehicle->f2E8 + step, vehicle->f2EC + 1.0f) * 100.0f), 15, -1);
                    }
                }
            }
        }
    }
    if (vars->f6) {
        if (!sound_alive(moby, vars->f54)) {
            sound_stop_handle(vars->f54);
            vars->f54 = sound_play_moby(1, 4, moby);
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

        if (D_0021E824 == 1) {
            inner = D_L01_003BDC08[vars->f8].f0;
            outer = D_L01_003BDC08[vars->f8].f4;
        } else {
            inner = D_L01_003BDC08[0].f0;
            outer = D_L01_003BDC08[0].f4;
        }
        edge = color_mix(outer & 0xFF000000, outer, 0.6f);
        inner = color_mix(inner & 0xFF000000, inner, 0.6f);
        before = vars->f1C;
        func_L01_005A0228(moby, &vars->f1C, inner, edge, 0.07853982f);
        if (before > 0.0f && vars->f1C < 0.0f) {
            sound_play_moby(0, 0, moby);
        }
        func_L00_0061E5D0(moby, 15, 10);
    } else if (vars->f8 == 10) {
        func_L00_0061E5D0(moby, 15, 10);
    } else {
        func_L00_0061E5D0(moby, 15, vars->f8);
    }
}
