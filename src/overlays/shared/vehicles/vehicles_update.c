/* cflags: @divpad -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x58 - 0x40];
    s32 (*f58)(Hero *, s32);
} HeroVt;

struct Hero {
    u8 pad0[0x14];
    HeroVt *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x3BA - 0xB0];
    s16 f3BA;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 f25CC;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 f2662;
    u8 pad2663[0x2E20 - 0x2663];
    f32 f2E20;
    u8 pad2E24[0x2F14 - 0x2E24];
    s32 team;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x46 - 0x14];
    u8 f46;
} MobyClass;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} PadVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    MobyClass *f24;
    u8 pad28[0x2C - 0x28];
    u8 f2C;
    u8 pad2D[0x34 - 0x2D];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x6A - 0x68];
    u16 f6A;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    PadVars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[0x2C - 0xC];
    f32 f2C;
    u8 pad30[0x8C - 0x30];
    void (*f8C)(Moby *);
    void (*f90)(Moby *);
    u8 pad94[0xA8 - 0x94];
    void (*fA8)(Moby *);
} Kind;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20[(0x210 - 0x20) / 16];
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x270 - 0x230];
    vu0_q spawn_position;
    vu0_q spawn_rotation;
    u8 pad290[0x2B0 - 0x290];
    Moby *moby;
    u8 pad2B4[0x2B8 - 0x2B4];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0x2CC - 0x2C0];
    s32 idle_frames;
    s32 respawn_timer;
    s32 respawn_delay;
    s32 flags;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 f2F8;
    u8 f2FC;
    u8 f2FD;
    u8 f2FE;
    u8 pad2FF;
    s32 f300;
    s32 f304;
    u8 pad308[0x30C - 0x308];
    s32 team;
    u8 pad310[0x320 - 0x310];
    s32 f320;
    Kind *vehicle_class;
    u8 pad328[0x330 - 0x328];
    Moby *f330;
    Moby *f334;
    u8 pad338[0x340 - 0x338];
} Vehicle;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    u8 pad258[0x63C - 0x258];
    s16 f63C;
} Game;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
} Rules;

extern Game online_session_state;
extern Vehicle vehicle_list[];
extern Hero *hero_by_player[];
extern Moby *hit_mobys[];
s32 vehicle_count = 0;
extern s32 current_level;
extern s32 is_multiplayer;
extern Rules *match_rules;
extern vu0_q D_00222290;
extern s32 D_00222260;

extern void vehicle_boarding_update(u8 *);
extern void func_L00_006F4160(Vehicle *);
extern s32 timer_tick(s32 *);
extern s32 func_L00_006F3958(Hero *);
extern void moby_damage_queue_hit(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern s32 func_00512748(Hero *);
extern void func_L00_006F3E60(Vehicle *, s32);
extern void func_0053CCF0(Vehicle *, u32, u16, s32);
extern Moby *func_L00_005B5F70(s32 *, Moby *, Moby *, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, s32);
extern void *class_vtable_get(s32, s32, s32);
extern void func_0054B010(vu0_q *, vu0_q *, s32);
extern void func_0053F590(Vehicle *);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern void moby_update_tint(Moby *, s32);
extern void vehicle_update_damage(Vehicle *);
extern void vehicle_net_move_update(Vehicle *, s32);
extern void vehicle_seats_update(Vehicle *, u8 *);
extern void func_L00_006F4038(Vehicle *);
extern void func_0053D450(Vehicle *, Hero *, s32, s32);
extern void func_0053CF60(Vehicle *, Hero *, s32, s32);
extern void func_00519958(Hero *, s32);
extern void vehicle_passenger_update(Hero *, s32);

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->f2E20 <= 0.0f) && \
     (h)->f25CC != 0x39 && \
     (h)->f25CC != 0x68 && \
     (h)->f25CC != 0x6A && \
     (h)->f25CC != 0x76 && \
     (h)->f25CC != 0x7A && \
     (h)->f25CC != 0x7B && \
     (h)->f25CC != 0x7E && \
     (h)->f25CC != 0x7F && \
     (h)->f25CC != 0x94 && \
     (h)->f25CC != 0x99 && \
     func_L00_006F3958(h) == 0)

/* Whether the level is one that seats its players at once. */
static __inline__ s64 is_arena(void) {
    s32 arena = 0;

    if (current_level == 0 || current_level >= 0x28) {
        arena = 1;
    }
    return arena;
}

/* The distance between two points squared. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Hides a wreck. */
static __inline__ void hide(Vehicle *vehicle) {
    vehicle->moby->f98 = 0;
    vehicle->moby->f34 |= 0x41;
}

static __inline__ void set_mark(Hero *hero, s32 mark) {
    hero->f2662 = mark;
}

/* Per-frame update of all vehicles: keeps riders in the seated state, colours by team, sends unused vehicles that strayed back after two minutes, brings wrecks back, runs damage, movement and seats, then updates every player. */
void vehicles_update(void) {
    u8 seat_changed = 0;
    s32 game_time = online_session_state.f218;
    Vehicle *vehicle;
    Kind *vehicle_class;
    Hero *hero, *rider;
    Moby *moby;
    s32 i, k;

    vehicle_boarding_update(&seat_changed);
    for (i = 0; i < vehicle_count; i++) {
        vehicle = &vehicle_list[i];
        if (vehicle == 0 || vehicle->moby == 0) {
            continue;
        }
        if (vehicle->moby->f20 == 0xFE) {
            continue;
        }
        if (vehicle->moby->f20 == 0xFD) {
            continue;
        }
        vehicle_class = vehicle->vehicle_class;
        vehicle->f320 = vehicle->f320 + 1 <= 100 ? vehicle->f320 + 1 : 100;
        func_L00_006F4160(vehicle);
        if (vehicle->driver != 0 && (vehicle->f2FC == 0 || vehicle->moby->f67 == 0xB)) {
            vehicle->driver->f3BA = 2;
        }
        if (vehicle->passenger != 0 && (vehicle->f2FD == 0 || vehicle->moby->f67 == 0xB)) {
            vehicle->passenger->f3BA = 2;
        }
        if (vehicle->f320 > 60 && vehicle->health <= 0.0f && vehicle->f304 != 0 && vehicle->moby->f67 != 9 &&
            vehicle->moby->f67 != 10 && vehicle->moby->f67 != 11 && vehicle->moby->f67 != 7 && vehicle->moby->f67 != 8) {
            if (vehicle->driver != 0) {
                vehicle->driver->f3BA = 2;
            }
            if (vehicle->passenger != 0) {
                vehicle->passenger->f3BA = 2;
            }
        }
        if (online_session_state.f250 != 0) {
            timer_tick(&vehicle->f2F8);
            timer_tick(&vehicle->f300);
        }
        vehicle->team = 10;
        if (is_arena()) {
            if (vehicle->driver != 0 && vehicle->driver->f25CC != 0x31 && vehicle->moby->fBC != 0x10C2 && CAN_ACT(vehicle->driver)) {
                vehicle->driver->f14->f3C(vehicle->driver, 0x31, 1, 0, 1);
                if (!(vehicle->flags & 0x4800000)) {
                    vehicle->driver->f2662 = 1;
                }
            }
            if (vehicle->passenger != 0 && vehicle->passenger->f25CC != 0x31 && CAN_ACT(vehicle->passenger)) {
                vehicle->passenger->f14->f3C(vehicle->passenger, 0x31, 1, 0, 1);
                if (!(vehicle->flags & 0x4000000)) {
                    vehicle->passenger->f2662 = 1;
                }
            }
        }
        if (is_multiplayer == 1 && match_rules->f32 != 0 &&
            ((vehicle->driver != 0 && vehicle->driver->team == 1) || (vehicle->passenger != 0 && vehicle->passenger->team == 1))) {
            f32 amount = 1.0f;

            if (vehicle->health > 5.0f) {
                amount = vehicle->health - 5.0f;
            }
            moby_damage_queue_hit(vehicle->moby, 0, amount, 0x801, vehicle->moby->f10, D_00222290);
        }
        if (vehicle->driver != 0 || vehicle->passenger != 0) {
            if (is_multiplayer == 1) {
                s32 team = vehicle->driver != 0 ? vehicle->driver->team : vehicle->passenger->team;

                func_L00_006F3E60(vehicle, vehicle->driver != 0 ? func_00512748(vehicle->driver) : func_00512748(vehicle->passenger));
                vehicle->team = team;
            } else {
                func_L00_006F3E60(vehicle, 0);
                vehicle->team = 0;
            }
            vehicle->idle_frames = 0;
        } else {
            if (is_multiplayer == 1) {
                if (vehicle->flags & 0x400) {
                    if (vehicle->flags & 0x100) {
                        func_L00_006F3E60(vehicle, 0);
                        vehicle->team = 0;
                    } else if (vehicle->flags & 0x200) {
                        func_L00_006F3E60(vehicle, 1);
                        vehicle->team = 1;
                    } else {
                        func_L00_006F3E60(vehicle, 10);
                    }
                } else {
                    func_L00_006F3E60(vehicle, 10);
                }
            } else {
                func_L00_006F3E60(vehicle, 0);
                if (vehicle->moby->fBC != 0x263E) {
                    vehicle->team = 0;
                } else {
                    vehicle->team = 10;
                }
            }
            if (online_session_state.f63C == 0 && vehicle->moby->f67 == 0 && is_multiplayer == 1 &&
                distance2(vehicle->spawn_position, vehicle->moby->f10) > 10.0f) {
                if (++vehicle->idle_frames > 7200) {
                    vehicle->health = 0.0f;
                    func_0053CCF0(vehicle, 0xFFFFFFFF, 6, online_session_state.f254);
                }
            }
        }
        moby = vehicle->moby;
        if (moby->f67 == 7) {
            timer_tick(&vehicle->respawn_timer);
            if (vehicle->respawn_timer <= 0 && !(vehicle->flags & 0x20000000)) {
                if (vehicle->f334 != 0 && vehicle->f330 == 0) {
                    vehicle->f330 = func_L00_005B5F70(&D_00222260, vehicle->moby, vehicle->f334, vehicle->team);
                    if (vehicle->f330 != 0) {
                        vehicle->respawn_timer = 240;
                        if (vehicle_class->f8C != 0) {
                            vehicle_class->f8C(vehicle->moby);
                        } else {
                            hide(vehicle);
                        }
                    }
                }
                if (vehicle->respawn_timer <= 0) {
                    s32 hit = 0;

                    if (vehicle->f330 == 0) {
                        if (is_multiplayer == 1) {
                            hit = coll_test_sphere(&vehicle->spawn_position, vehicle_class->f8 + 1.5f, 1, vehicle->f334, 0);
                        } else {
                            hit = coll_test_sphere(&vehicle->spawn_position, vehicle_class->f8 + 1.0f, 1, vehicle->f334, 0);
                        }
                    }
                    if (hit == 0 || (hit == 1 && (class_vtable_get(hit_mobys[0]->fBC, 7, 12) != 0 ||
                                                 (hit_mobys[0]->f24 != 0 &&
                                                  (hit_mobys[0]->f24->f46 == 0 || hit_mobys[0]->f24->f46 == 0x16))))) {
                        vehicle->moby->f10 = vehicle->spawn_position;
                        vehicle->moby->fF0 = vehicle->spawn_rotation;
                        vehicle->f210 = vehicle->spawn_position;
                        vehicle->f220 = vehicle->spawn_rotation;
                        vehicle->moby->f98 = vehicle->moby->f24->f10;
                        vehicle->moby->f34 &= 0xFFBE;
                        vehicle->moby->f67 = 0;
                        vehicle->f304 = 0;
                        vehicle->moby->f2C = 0xFF;
                        func_0054B010(vehicle->f20, &vehicle->moby->f10, online_session_state.f218);
                        vehicle->flags |= 8;
                        func_0053F590(vehicle);
                        if (vehicle_class->f90 != 0) {
                            vehicle_class->f90(vehicle->moby);
                        }
                        if (vehicle->flags & 0x300) {
                            vehicle->flags |= 0x400;
                        }
                        if (vehicle->f330 != 0) {
                            moby_set_tint(vehicle->moby, 6, vehicle->f330->fAC->f1C, 0);
                            moby_update_tint(vehicle->moby, 0);
                        }
                    } else if (vehicle_class->f8C != 0) {
                        vehicle_class->f8C(vehicle->moby);
                    } else {
                        hide(vehicle);
                    }
                }
            } else if (vehicle_class->f8C != 0) {
                vehicle_class->f8C(vehicle->moby);
            } else {
                hide(vehicle);
            }
        } else if (moby->f67 == 8) {
            if (vehicle_class->f8C != 0) {
                vehicle_class->f8C(moby);
            } else {
                moby->f98 = 0;
                vehicle->moby->f34 |= 0x41;
            }
        } else if (moby->f67 != 10) {
            vehicle_update_damage(vehicle);
            if (vehicle->moby->f67 != 10) {
                vehicle_net_move_update(vehicle, game_time);
                vehicle_seats_update(vehicle, &seat_changed);
                func_L00_006F4038(vehicle);
                if (vehicle_class->fA8 != 0) {
                    vehicle_class->fA8(vehicle->moby);
                }
                moby_update_tint(vehicle->moby, 0);
            }
        } else {
            s32 wreck_frames = 180;

            if (is_multiplayer == 1) {
                wreck_frames = 60;
            }
            if (wreck_frames >= moby->f6A) {
                goto next;
            }
            moby->f67 = 7;
            vehicle->respawn_timer = vehicle->respawn_delay;
            vehicle->moby->f6A = 0;
            rider = vehicle->driver;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->flags & 0x4800000)) {
                    if (hero->f14->f58(hero, 0x94)) {
                        hero->f14->f3C(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->f14->f3C(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                func_0053D450(vehicle, rider, 0, 0);
                if (!(vehicle->flags & 0x4800000)) {
                    if (rider->f14->f58(rider, 0x94)) {
                        func_00519958(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->f14->f3C(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                    if (vehicle->f2FE != 0) {
                        rider->fA0 = vu0_add_z(rider->fA0, vu0_float_x(vehicle_class->f2C * 0.9f));
                        vehicle->f2FE = 0;
                    }
                }
            }
            rider = vehicle->passenger;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->flags & 0x4000000)) {
                    if (hero->f14->f58(hero, 0x94)) {
                        hero->f14->f3C(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->f14->f3C(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                func_0053CF60(vehicle, rider, 0, 0);
                if (!(vehicle->flags & 0x4000000)) {
                    if (rider->f14->f58(rider, 0x94)) {
                        func_00519958(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->f14->f3C(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                }
            }
        }
    next:
        if (vec_z(vehicle->moby->f10) <= 0.1f) {
            vehicle->moby->f10 = vu0_set_z(vehicle->moby->f10, vu0_const_x(0x3DCCCCCD));
        }
        vehicle->moby->f6A++;
    }
    for (k = 0, hero = hero_by_player[0]; k < 10; hero = hero_by_player[++k]) {
        if (hero != 0) {
            vehicle_passenger_update(hero, seat_changed);
        }
    }
}
