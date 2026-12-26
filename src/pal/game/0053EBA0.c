/* cflags: -ffast-math -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

struct Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
} Moby;

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0x98 - 0x38];
    void (*f98)(Moby *);
} Type4;

typedef struct {
    /* Its id in the events. */
    s32 f0;
    u8 pad4[0x210 - 4];
    vu0_q net_position;
    u8 pad220[0x290 - 0x220];
    vu0_q blend_start;
    vu0_q blend_offset;
    Moby *moby;
    u8 pad2B4[4];
    /* The players in the first and the second seat. */
    struct Player *driver;
    struct Player *passenger;
    u8 pad2C0[8];
    /* How long the state of the moby lasts. */
    s32 detonate_time;
    u8 pad2CC[0x2D8 - 0x2CC];
    s32 flags;
    u8 pad2DC[0x2E4 - 0x2DC];
    /* Its number in the game. */
    s16 uid;
    /* Its health, and the most it can have. */
    f32 health;
    f32 max_health;
    u8 pad2F0[4];
    /* How long the camera still moves over to the second seat. */
    s32 blend_frames;
    /* How long the first seat stays promised to a player. */
    s32 driver_claim_timer;
    u8 pad2FC[4];
    /* The same for the second seat. */
    s32 passenger_claim_timer;
    u8 pad304[0x314 - 0x304];
    /* The latest time it was hit. */
    s32 last_damage_time;
    u8 pad318[0x324 - 0x318];
    Type4 *vehicle_class;
    /* The players who last left a seat for the other one. */
    struct Player *f328;
    struct Player *f32C;
    u8 pad330[0x10];
} Vehicle;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_player_index)(struct Player *);
} HeroMethods;

typedef struct Player {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2F18 - 0x266E];
    s32 seat_state;
    u8 pad2F1C[0x2F28 - 0x2F1C];
    s32 *net_player;
} Player;

typedef struct {
    s32 type;
    s32 time;
    s32 id;
} VehicleEvent;

typedef struct {
    u8 pad0[0x218];
    s32 time;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    s32 f254;
} OnlineSessionState;

/* How many vehicles there are, and the waiting times of event 6: high up, and below the height `level_death_height`. */
s32 vehicle_count = 0;
s32 D_00220E50 = 0x9C4;
s32 D_00220E54 = 0x1F4;
extern Vehicle vehicle_list[];
extern OnlineSessionState online_session_state_pal;
extern f32 level_death_height[2];
extern s32 is_online_game[1];

extern void guber_event_read(void *, void *, s32);
extern Player *hero_find_by_uid(u32);
extern Vehicle *vehicle_find(s32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern s32 moby_get_random_volume_points(Moby *, vu0_q *, s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern void *particle_spawn_blended(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern void vehicle_clear_seat_requests(s32, s32);
extern s32 vehicle_hero_can_drive(Vehicle *, Player *);
extern s32 vehicle_hero_can_ride_passenger(Vehicle *, Player *);
extern s32 message_request_once_pal(s32, s32, s32);
extern void vehicle_exit_passenger(Vehicle *, Player *, s32, s32);
extern void vehicle_exit_driver(Vehicle *, Player *, s32, s32);
extern void vehicle_enter_driver(Vehicle *, Player *);
extern void vehicle_enter_passenger(Vehicle *, Player *);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);

/* Sets the w lane of the vector at v. */
static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* The number of 50 Hz frames for n frames at 60 Hz. */
static __inline__ s32 frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Whether the moby of the vehicle has a state. */
static __inline__ u8 is_active(Vehicle *vehicle) {
    return vehicle->moby->f67;
}

/* Whether the moby is below the height at which the level ends. */
static __inline__ s32 is_below(Moby *moby) {
    return vu0_lane_z(moby->position) < level_death_height[0];
}

/*
 * Handles an event of a vehicle. f0 holds the type in its low four bits, f4 a time or a weapon, f8 the id of
 * the vehicle; the value sent with the event is read into value and mostly names a player.
 *
 *  0  a player asks for the first seat, answered with event 9 when it is free
 *  1  the same for the second seat, answered with event 10
 *  2  a player takes the first seat, and gives up the second one if he had it
 *  3  a player takes the second seat, and gives up the first one if he had it
 *  4  a player leaves the first seat
 *  5  a player leaves the second seat
 *  6  the vehicle is asked for: it comes back after a time that depends on its height
 *  7  the vehicle goes to state 9 for value frames
 *  8  the vehicle with the number value gets its id
 *  9  the first seat is granted: a local player takes it or gives it back with event 11
 * 10  the second seat is granted: a local player takes it or gives it back with event 12
 * 11  the first seat is given back
 * 12  the second seat is given back
 * 13  the vehicle goes to state 11 for three seconds
 * 14  the vehicle is hit: value is the health it has left
 * 15  the vehicle is repaired, with sparks around it: value is its health in hundredths
 */
void vehicle_handle_event(s32 unused, VehicleEvent *event) {
    u32 value;
    vu0_q velocity;
    vu0_q change;
    s32 id;
    Player *player;
    Vehicle *vehicle;
    Type4 *type;

    id = event->id;
    guber_event_read(event, &value, 4);
    player = hero_find_by_uid(value);
    switch (event->type & 0xF) {
    case 8: {
        s32 i;
        for (i = 0; i < vehicle_count; i++) {
            Vehicle *p = &vehicle_list[i];
            if (p->uid == value) {
                p->f0 = id;
                return;
            }
        }
        break;
    }
    case 14:
        vehicle = vehicle_find(id);
        type = vehicle->vehicle_class;
        if (vehicle != 0) {
            if (vehicle->moby != 0) {
                f32 health = value;
                if (health < vehicle->health) {
                    moby_set_tint(vehicle->moby, 1, 0, 0);
                    if (type->f98 != 0) {
                        type->f98(vehicle->moby);
                    }
                    vehicle->health = health;
                    if (vehicle->last_damage_time < event->time) {
                        vehicle->last_damage_time = event->time;
                    }
                }
            }
        }
        break;
    case 15:
        vehicle = vehicle_find(id);
        if (vehicle != 0 && vehicle->moby != 0) {
            f32 health = value * 0.01f;
            health = health > vehicle->max_health ? vehicle->max_health : health;
            if (vehicle->health < health) {
                vu0_q *points = (vu0_q *)0x70000000;
                moby_set_tint(vehicle->moby, 1, -1, 0);
                if (moby_get_random_volume_points(vehicle->moby, points, 200, -1) != 0) {
                    s32 time = rand_below_pal(10);
                    s32 i;
                    for (i = 0; i < 200; i++) {
                        vu0_q offset = vu0_sub_xyz(points[i], vehicle->moby->position);
                        velocity = vu0_resize_at(&offset, rand_range_pal(2.0f, 4.0f) * 0.020000001f);
                        change = vu0_scale_xyz(velocity, vu0_const_x(0x3E800000));
                        change = vu0_add_z(change, vu0_const_x(0xBD23D70B));
                        set_w(&velocity, rand_range_pal(0.05f, 0.15f));
                        set_w(&change, vec_w(velocity) * 2.0f);
                        if ((i & 7) == 7) {
                            time = rand_below_pal(10);
                        }
                        particle_spawn_blended(&points[i], &velocity, &change, -1, 0xFFFFFF, frames(time + 5), frames(time + 20), frames(time + 10), 0x10019);
                    }
                }
                vehicle->health = health;
            }
        }
        break;
    case 13:
        vehicle = vehicle_find(id);
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->moby->f67 == 0) {
            vehicle->moby->f67 = 11;
            vehicle->detonate_time = 150;
        }
        break;
    case 6:
        if (online_session_state_pal.f250 != 0) {
            vehicle = vehicle_find(id);
            if (!is_active(vehicle)) {
                s32 time;
                u8 below = is_below(vehicle->moby);

                if (below) {
                    time = online_session_state_pal.time + D_00220E54;
                } else {
                    time = online_session_state_pal.time + D_00220E50;
                }
                vehicle_event_send(vehicle, time, 7, -1);
            }
        }
        break;
    case 7:
        vehicle = vehicle_find(id);
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->moby->f67 == 0) {
            vehicle->moby->f67 = 9;
            vehicle->detonate_time = value;
        }
        break;
    case 12:
        if (online_session_state_pal.f250 != 0) {
            vehicle_clear_seat_requests(2, id);
            vehicle = vehicle_find(id);
            vehicle->passenger_claim_timer = 0;
        }
        break;
    case 11:
        if (online_session_state_pal.f250 != 0) {
            vehicle_clear_seat_requests(1, id);
            vehicle = vehicle_find(id);
            vehicle->driver_claim_timer = 0;
        }
        break;
    case 0:
        if (player != 0 && online_session_state_pal.f250 != 0) {
            vehicle = vehicle_find(id);
            if (vehicle->driver_claim_timer <= 0 && vehicle->driver == 0) {
                vehicle->driver_claim_timer = 250;
                vehicle_event_send(vehicle, value, 9, *player->net_player);
            }
        }
        break;
    case 9:
        if (player->is_local != 0) {
            vehicle = vehicle_find(id);
            if ((player->seat_state == 1 || player->seat_state == 4) && vehicle_hero_can_drive(vehicle, player)) {
                vehicle_event_send(vehicle, value, 2, -1);
            } else {
                vehicle_event_send(vehicle, value, 11, online_session_state_pal.f254);
            }
        }
        break;
    case 1:
        if (player != 0 && online_session_state_pal.f250 != 0) {
            vehicle = vehicle_find(id);
            if (vehicle->passenger_claim_timer <= 0 && vehicle->passenger == 0) {
                vehicle->passenger_claim_timer = 250;
                vehicle_event_send(vehicle, value, 10, *player->net_player);
            }
        }
        break;
    case 10:
        if (player != 0 && player->is_local != 0) {
            vehicle = vehicle_find(id);
            if ((player->seat_state == 2 || player->seat_state == 3) && vehicle_hero_can_ride_passenger(vehicle, player)) {
                vehicle_event_send(vehicle, value, 3, -1);
            } else {
                vehicle_event_send(vehicle, value, 12, online_session_state_pal.f254);
            }
        }
        break;
    case 2:
        if (player != 0) {
            vehicle_clear_seat_requests(1, id);
            vehicle = vehicle_find(id);
            if (vehicle != 0) {
                vehicle->driver_claim_timer = 0;
            }
            if (is_online_game[0] == 1 && player->is_local != 0 && vehicle != 0 && vehicle->vehicle_class != 0 && vehicle->vehicle_class->f34 != 0) {
                message_request_once_pal(0x333E, 0x789, 2);
            }
            if (vehicle != 0 && vehicle->driver == 0) {
                if (player == vehicle->passenger) {
                    vehicle_exit_passenger(vehicle, player, 0, 0);
                    vehicle->f328 = player;
                }
                vehicle_enter_driver(vehicle, player);
            }
        }
        break;
    case 3:
        if (player != 0) {
            vehicle_clear_seat_requests(2, id);
            vehicle = vehicle_find(id);
            if (vehicle != 0) {
                vehicle->passenger_claim_timer = 0;
                if (vehicle->passenger == 0) {
                    if (vehicle->driver == player) {
                        if (player->is_local != 0) {
                            camera_set_fov(player->methods->get_player_index(player), 30, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                            vehicle->blend_frames = 25;
                            vehicle->blend_start = vehicle->moby->position;
                            vehicle->blend_offset = vu0_sub_xyz(vehicle->net_position, vehicle->moby->position);
                            vehicle->flags |= 2;
                        }
                        vehicle_exit_driver(vehicle, player, 0, 0);
                        vehicle->f32C = player;
                    }
                    vehicle_enter_passenger(vehicle, player);
                }
            }
        }
        break;
    case 4:
        vehicle = vehicle_find(id);
        if (vehicle != 0) {
            vehicle_exit_driver(vehicle, player, 0, 0);
        }
        break;
    case 5:
        vehicle = vehicle_find(id);
        if (vehicle != 0) {
            vehicle_exit_passenger(vehicle, player, 0, 0);
        }
        break;
    }
}
