/* cflags: @divpad -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x58 - 0x40];
    s32 (*is_in_state)(Hero *, s32);
} HeroVt;

struct Hero {
    u8 pad0[0x14];
    HeroVt *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x3BA - 0xB0];
    s16 input_lock_timer;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 state;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 f2662;
    u8 pad2663[0x2E20 - 0x2663];
    f32 health;
    u8 pad2E24[0x2F14 - 0x2E24];
    s32 team;
};

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x46 - 0x14];
    u8 kind;
} MobyClass;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} PadVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    MobyClass *class_data;
    u8 pad28[0x2C - 0x28];
    u8 hit_slot;
    u8 pad2D[0x34 - 0x2D];
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x6A - 0x68];
    u16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    PadVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[8];
    f32 radius;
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
    vu0_q net_position;
    vu0_q net_rotation;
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
    s32 driver_claim_timer;
    u8 driver_has_control;
    u8 passenger_has_control;
    u8 f2FE;
    u8 pad2FF;
    s32 passenger_claim_timer;
    s32 f304;
    u8 pad308[0x30C - 0x308];
    s32 team;
    u8 pad310[0x320 - 0x310];
    s32 age_frames;
    Kind *vehicle_class;
    u8 pad328[0x330 - 0x328];
    Moby *spawn_effect;
    Moby *spawn_pad;
    u8 pad338[0x340 - 0x338];
} Vehicle;

typedef struct {
    u8 pad0[0x218];
    s32 network_time;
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

extern Game online_session_state_pal;
extern Vehicle vehicle_list[];
extern Hero *hero_by_player[];
extern Moby *D_L01_00247900[];
s32 vehicle_count = 0;
extern s32 current_level;
extern s32 is_multiplayer;
extern Rules *match_rules;
extern vu0_q D_L00_00222390;
extern s32 D_221280;

extern void vehicle_boarding_update(u8 *);
extern void vehicle_sync_seat_occupants(Vehicle *);
extern s32 timer_tick_pal(s32 *);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern s32 func_00513820(Hero *);
extern void vehicle_set_color(Vehicle *, s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern Moby *vehicle_delivery_start(s32 *, Moby *, Moby *, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, s32);
extern void *class_vtable_get_pal(s32, s32, s32);
extern void vehicle_net_history_reset(vu0_q *, vu0_q *, s32);
extern void vehicle_clear_moby_tint_pal(Vehicle *);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern void moby_update_tint(Moby *, s32);
extern void vehicle_update_damage(Vehicle *);
extern void vehicle_net_move_update(Vehicle *, s32);
extern void vehicle_seats_update(Vehicle *, u8 *);
extern void vehicle_add_map_marker(Vehicle *);
extern void vehicle_exit_driver(Vehicle *, Hero *, s32, s32);
extern void vehicle_exit_passenger(Vehicle *, Hero *, s32, s32);
extern void hero_kill(Hero *, s32);
extern void vehicle_passenger_update(Hero *, s32);

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->health <= 0.0f) && \
     (h)->state != 0x39 && \
     (h)->state != 0x68 && \
     (h)->state != 0x6A && \
     (h)->state != 0x76 && \
     (h)->state != 0x7A && \
     (h)->state != 0x7B && \
     (h)->state != 0x7E && \
     (h)->state != 0x7F && \
     (h)->state != 0x94 && \
     (h)->state != 0x99 && \
     func_00540958(h) == 0)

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
    vehicle->moby->collision = 0;
    vehicle->moby->mode_flags |= 0x41;
}

static __inline__ void set_mark(Hero *hero, s32 mark) {
    hero->f2662 = mark;
}

/* Per-frame update of all vehicles: keeps riders in the seated state, colours by team, sends unused vehicles that strayed back after two minutes, brings wrecks back, runs damage, movement and seats, then updates every player. */
void vehicles_update(void) {
    u8 seat_changed = 0;
    s32 game_time = online_session_state_pal.network_time;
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
        if (vehicle->moby->state == 0xFE) {
            continue;
        }
        if (vehicle->moby->state == 0xFD) {
            continue;
        }
        vehicle_class = vehicle->vehicle_class;
        vehicle->age_frames = vehicle->age_frames + 1 <= 100 ? vehicle->age_frames + 1 : 100;
        vehicle_sync_seat_occupants(vehicle);
        if (vehicle->driver != 0 && (vehicle->driver_has_control == 0 || vehicle->moby->f67 == 0xB)) {
            vehicle->driver->input_lock_timer = 2;
        }
        if (vehicle->passenger != 0 && (vehicle->passenger_has_control == 0 || vehicle->moby->f67 == 0xB)) {
            vehicle->passenger->input_lock_timer = 2;
        }
        if (vehicle->age_frames > 60 && vehicle->health <= 0.0f && vehicle->f304 != 0 && vehicle->moby->f67 != 9 &&
            vehicle->moby->f67 != 10 && vehicle->moby->f67 != 11 && vehicle->moby->f67 != 7 && vehicle->moby->f67 != 8) {
            if (vehicle->driver != 0) {
                vehicle->driver->input_lock_timer = 2;
            }
            if (vehicle->passenger != 0) {
                vehicle->passenger->input_lock_timer = 2;
            }
        }
        if (online_session_state_pal.f250 != 0) {
            timer_tick_pal(&vehicle->driver_claim_timer);
            timer_tick_pal(&vehicle->passenger_claim_timer);
        }
        vehicle->team = 10;
        if (is_arena()) {
            if (vehicle->driver != 0 && vehicle->driver->state != 0x31 && vehicle->moby->class_id != 0x10C2 && CAN_ACT(vehicle->driver)) {
                vehicle->driver->methods->set_state(vehicle->driver, 0x31, 1, 0, 1);
                if (!(vehicle->flags & 0x4800000)) {
                    vehicle->driver->f2662 = 1;
                }
            }
            if (vehicle->passenger != 0 && vehicle->passenger->state != 0x31 && CAN_ACT(vehicle->passenger)) {
                vehicle->passenger->methods->set_state(vehicle->passenger, 0x31, 1, 0, 1);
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
            moby_damage_queue_hit_pal(vehicle->moby, 0, amount, 0x801, vehicle->moby->position, D_L00_00222390);
        }
        if (vehicle->driver != 0 || vehicle->passenger != 0) {
            if (is_multiplayer == 1) {
                s32 team = vehicle->driver != 0 ? vehicle->driver->team : vehicle->passenger->team;

                vehicle_set_color(vehicle, vehicle->driver != 0 ? func_00513820(vehicle->driver) : func_00513820(vehicle->passenger));
                vehicle->team = team;
            } else {
                vehicle_set_color(vehicle, 0);
                vehicle->team = 0;
            }
            vehicle->idle_frames = 0;
        } else {
            if (is_multiplayer == 1) {
                if (vehicle->flags & 0x400) {
                    if (vehicle->flags & 0x100) {
                        vehicle_set_color(vehicle, 0);
                        vehicle->team = 0;
                    } else if (vehicle->flags & 0x200) {
                        vehicle_set_color(vehicle, 1);
                        vehicle->team = 1;
                    } else {
                        vehicle_set_color(vehicle, 10);
                    }
                } else {
                    vehicle_set_color(vehicle, 10);
                }
            } else {
                vehicle_set_color(vehicle, 0);
                if (vehicle->moby->class_id != 0x263E) {
                    vehicle->team = 0;
                } else {
                    vehicle->team = 10;
                }
            }
            if (online_session_state_pal.f63C == 0 && vehicle->moby->f67 == 0 && is_multiplayer == 1 &&
                distance2(vehicle->spawn_position, vehicle->moby->position) > 10.0f) {
                if (++vehicle->idle_frames > 6000) {
                    vehicle->health = 0.0f;
                    vehicle_event_send(vehicle, 0xFFFFFFFF, 6, online_session_state_pal.f254);
                }
            }
        }
        moby = vehicle->moby;
        if (moby->f67 == 7) {
            timer_tick_pal(&vehicle->respawn_timer);
            if (vehicle->respawn_timer <= 0 && !(vehicle->flags & 0x20000000)) {
                if (vehicle->spawn_pad != 0 && vehicle->spawn_effect == 0) {
                    vehicle->spawn_effect = vehicle_delivery_start(&D_221280, vehicle->moby, vehicle->spawn_pad, vehicle->team);
                    if (vehicle->spawn_effect != 0) {
                        vehicle->respawn_timer = 200;
                        if (vehicle_class->f8C != 0) {
                            vehicle_class->f8C(vehicle->moby);
                        } else {
                            hide(vehicle);
                        }
                    }
                }
                if (vehicle->respawn_timer <= 0) {
                    s32 hit = 0;

                    if (vehicle->spawn_effect == 0) {
                        if (is_multiplayer == 1) {
                            hit = coll_test_sphere(&vehicle->spawn_position, vehicle_class->radius + 1.5f, 1, vehicle->spawn_pad, 0);
                        } else {
                            hit = coll_test_sphere(&vehicle->spawn_position, vehicle_class->radius + 1.0f, 1, vehicle->spawn_pad, 0);
                        }
                    }
                    if (hit == 0 || (hit == 1 && (class_vtable_get_pal(D_L01_00247900[0]->class_id, 7, 12) != 0 ||
                                                 (D_L01_00247900[0]->class_data != 0 &&
                                                  (D_L01_00247900[0]->class_data->kind == 0 || D_L01_00247900[0]->class_data->kind == 0x16))))) {
                        vehicle->moby->position = vehicle->spawn_position;
                        vehicle->moby->fF0 = vehicle->spawn_rotation;
                        vehicle->net_position = vehicle->spawn_position;
                        vehicle->net_rotation = vehicle->spawn_rotation;
                        vehicle->moby->collision = vehicle->moby->class_data->collision;
                        vehicle->moby->mode_flags &= 0xFFBE;
                        vehicle->moby->f67 = 0;
                        vehicle->f304 = 0;
                        vehicle->moby->hit_slot = 0xFF;
                        vehicle_net_history_reset(vehicle->f20, &vehicle->moby->position, online_session_state_pal.network_time);
                        vehicle->flags |= 8;
                        vehicle_clear_moby_tint_pal(vehicle);
                        if (vehicle_class->f90 != 0) {
                            vehicle_class->f90(vehicle->moby);
                        }
                        if (vehicle->flags & 0x300) {
                            vehicle->flags |= 0x400;
                        }
                        if (vehicle->spawn_effect != 0) {
                            moby_set_tint(vehicle->moby, 6, vehicle->spawn_effect->pvars->f1C, 0);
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
                moby->collision = 0;
                vehicle->moby->mode_flags |= 0x41;
            }
        } else if (moby->f67 != 10) {
            vehicle_update_damage(vehicle);
            if (vehicle->moby->f67 != 10) {
                vehicle_net_move_update(vehicle, game_time);
                vehicle_seats_update(vehicle, &seat_changed);
                vehicle_add_map_marker(vehicle);
                if (vehicle_class->fA8 != 0) {
                    vehicle_class->fA8(vehicle->moby);
                }
                moby_update_tint(vehicle->moby, 0);
            }
        } else {
            s32 wreck_frames = 150;

            if (is_multiplayer == 1) {
                wreck_frames = 50;
            }
            if (wreck_frames >= moby->state_frames) {
                goto next;
            }
            moby->f67 = 7;
            vehicle->respawn_timer = vehicle->respawn_delay;
            vehicle->moby->state_frames = 0;
            rider = vehicle->driver;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->flags & 0x4800000)) {
                    if (hero->methods->is_in_state(hero, 0x94)) {
                        hero->methods->set_state(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->methods->set_state(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                vehicle_exit_driver(vehicle, rider, 0, 0);
                if (!(vehicle->flags & 0x4800000)) {
                    if (rider->methods->is_in_state(rider, 0x94)) {
                        hero_kill(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->methods->set_state(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                    if (vehicle->f2FE != 0) {
                        rider->position = vu0_add_z(rider->position, vu0_float_x(vehicle_class->f2C * 0.9f));
                        vehicle->f2FE = 0;
                    }
                }
            }
            rider = vehicle->passenger;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->flags & 0x4000000)) {
                    if (hero->methods->is_in_state(hero, 0x94)) {
                        hero->methods->set_state(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->methods->set_state(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                vehicle_exit_passenger(vehicle, rider, 0, 0);
                if (!(vehicle->flags & 0x4000000)) {
                    if (rider->methods->is_in_state(rider, 0x94)) {
                        hero_kill(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->methods->set_state(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                }
            }
        }
    next:
        if (vec_z(vehicle->moby->position) <= 0.1f) {
            vehicle->moby->position = vu0_set_z(vehicle->moby->position, vu0_const_x(0x3DCCCCCD));
        }
        vehicle->moby->state_frames++;
    }
    for (k = 0, hero = hero_by_player[0]; k < 10; hero = hero_by_player[++k]) {
        if (hero != 0) {
            vehicle_passenger_update(hero, seat_changed);
        }
    }
}
