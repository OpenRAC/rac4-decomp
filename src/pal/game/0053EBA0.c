/* cflags: -ffast-math -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

struct Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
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
    vu0_q f210;
    u8 pad220[0x290 - 0x220];
    vu0_q f290;
    vu0_q f2A0;
    Moby *moby;
    u8 pad2B4[4];
    /* The players in the first and the second seat. */
    struct Player *driver;
    struct Player *passenger;
    u8 pad2C0[8];
    /* How long the state of the moby lasts. */
    s32 f2C8;
    u8 pad2CC[0x2D8 - 0x2CC];
    s32 f2D8;
    u8 pad2DC[0x2E4 - 0x2DC];
    /* Its number in the game. */
    s16 uid;
    /* Its health, and the most it can have. */
    f32 health;
    f32 max_health;
    u8 pad2F0[4];
    /* How long the camera still moves over to the second seat. */
    s32 f2F4;
    /* How long the first seat stays promised to a player. */
    s32 f2F8;
    u8 pad2FC[4];
    /* The same for the second seat. */
    s32 f300;
    u8 pad304[0x314 - 0x304];
    /* The latest time it was hit. */
    s32 last_damage_time;
    u8 pad318[0x324 - 0x318];
    Type4 *f324;
    /* The players who last left a seat for the other one. */
    struct Player *f328;
    struct Player *f32C;
    u8 pad330[0x10];
} Vehicle;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(struct Player *);
} Methods;

typedef struct Player {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2F18 - 0x266E];
    s32 f2F18;
    u8 pad2F1C[0x2F28 - 0x2F1C];
    s32 *f2F28;
} Player;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Event;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    s32 f254;
} Type1;

/* How many vehicles there are, and the waiting times of event 6: high up, and below the height `level_death_height`. */
s32 vehicle_count = 0;
s32 D_00220E50 = 0x9C4;
s32 D_00220E54 = 0x1F4;
extern Vehicle vehicle_list[];
extern Type1 D_001721E0;
extern f32 level_death_height[2];
extern s32 is_online_game[1];

extern void func_0053DED0(void *, void *, s32);
extern Player *func_00511D30(u32);
extern Vehicle *func_0053F4D8(s32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern s32 moby_get_random_volume_points(Moby *, vu0_q *, s32, s32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern void *func_004925B0(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern void func_0053E0A0(Vehicle *, u32, u16, s32);
extern void func_0053EA90(s32, s32);
extern s32 func_00540398(Vehicle *, Player *);
extern s32 func_00540660(Vehicle *, Player *);
extern s32 func_0045E168(s32, s32, s32);
extern void func_0053E310(Vehicle *, Player *, s32, s32);
extern void func_0053E800(Vehicle *, Player *, s32, s32);
extern void func_0053E580(Vehicle *, Player *);
extern void func_0053E158(Vehicle *, Player *);
extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);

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
    return vu0_lane_z(moby->f10) < level_death_height[0];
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
void vehicle_handle_event(s32 unused, Event *event) {
    u32 value;
    vu0_q velocity;
    vu0_q change;
    s32 id;
    Player *player;
    Vehicle *vehicle;
    Type4 *type;

    id = event->f8;
    func_0053DED0(event, &value, 4);
    player = func_00511D30(value);
    switch (event->f0 & 0xF) {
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
        vehicle = func_0053F4D8(id);
        type = vehicle->f324;
        if (vehicle != 0) {
            if (vehicle->moby != 0) {
                f32 health = value;
                if (health < vehicle->health) {
                    moby_set_tint(vehicle->moby, 1, 0, 0);
                    if (type->f98 != 0) {
                        type->f98(vehicle->moby);
                    }
                    vehicle->health = health;
                    if (vehicle->last_damage_time < event->f4) {
                        vehicle->last_damage_time = event->f4;
                    }
                }
            }
        }
        break;
    case 15:
        vehicle = func_0053F4D8(id);
        if (vehicle != 0 && vehicle->moby != 0) {
            f32 health = value * 0.01f;
            health = health > vehicle->max_health ? vehicle->max_health : health;
            if (vehicle->health < health) {
                vu0_q *points = (vu0_q *)0x70000000;
                moby_set_tint(vehicle->moby, 1, -1, 0);
                if (moby_get_random_volume_points(vehicle->moby, points, 200, -1) != 0) {
                    s32 time = func_00472E40(10);
                    s32 i;
                    for (i = 0; i < 200; i++) {
                        vu0_q offset = vu0_sub_xyz(points[i], vehicle->moby->f10);
                        velocity = vu0_resize_at(&offset, func_00472EB8(2.0f, 4.0f) * 0.020000001f);
                        change = vu0_scale_xyz(velocity, vu0_const_x(0x3E800000));
                        change = vu0_add_z(change, vu0_const_x(0xBD23D70B));
                        set_w(&velocity, func_00472EB8(0.05f, 0.15f));
                        set_w(&change, vec_w(velocity) * 2.0f);
                        if ((i & 7) == 7) {
                            time = func_00472E40(10);
                        }
                        func_004925B0(&points[i], &velocity, &change, -1, 0xFFFFFF, frames(time + 5), frames(time + 20), frames(time + 10), 0x10019);
                    }
                }
                vehicle->health = health;
            }
        }
        break;
    case 13:
        vehicle = func_0053F4D8(id);
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->moby->f67 == 0) {
            vehicle->moby->f67 = 11;
            vehicle->f2C8 = 150;
        }
        break;
    case 6:
        if (D_001721E0.f250 != 0) {
            vehicle = func_0053F4D8(id);
            if (!is_active(vehicle)) {
                s32 time;
                u8 below = is_below(vehicle->moby);

                if (below) {
                    time = D_001721E0.f218 + D_00220E54;
                } else {
                    time = D_001721E0.f218 + D_00220E50;
                }
                func_0053E0A0(vehicle, time, 7, -1);
            }
        }
        break;
    case 7:
        vehicle = func_0053F4D8(id);
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->moby->f67 == 0) {
            vehicle->moby->f67 = 9;
            vehicle->f2C8 = value;
        }
        break;
    case 12:
        if (D_001721E0.f250 != 0) {
            func_0053EA90(2, id);
            vehicle = func_0053F4D8(id);
            vehicle->f300 = 0;
        }
        break;
    case 11:
        if (D_001721E0.f250 != 0) {
            func_0053EA90(1, id);
            vehicle = func_0053F4D8(id);
            vehicle->f2F8 = 0;
        }
        break;
    case 0:
        if (player != 0 && D_001721E0.f250 != 0) {
            vehicle = func_0053F4D8(id);
            if (vehicle->f2F8 <= 0 && vehicle->driver == 0) {
                vehicle->f2F8 = 250;
                func_0053E0A0(vehicle, value, 9, *player->f2F28);
            }
        }
        break;
    case 9:
        if (player->f266D != 0) {
            vehicle = func_0053F4D8(id);
            if ((player->f2F18 == 1 || player->f2F18 == 4) && func_00540398(vehicle, player)) {
                func_0053E0A0(vehicle, value, 2, -1);
            } else {
                func_0053E0A0(vehicle, value, 11, D_001721E0.f254);
            }
        }
        break;
    case 1:
        if (player != 0 && D_001721E0.f250 != 0) {
            vehicle = func_0053F4D8(id);
            if (vehicle->f300 <= 0 && vehicle->passenger == 0) {
                vehicle->f300 = 250;
                func_0053E0A0(vehicle, value, 10, *player->f2F28);
            }
        }
        break;
    case 10:
        if (player != 0 && player->f266D != 0) {
            vehicle = func_0053F4D8(id);
            if ((player->f2F18 == 2 || player->f2F18 == 3) && func_00540660(vehicle, player)) {
                func_0053E0A0(vehicle, value, 3, -1);
            } else {
                func_0053E0A0(vehicle, value, 12, D_001721E0.f254);
            }
        }
        break;
    case 2:
        if (player != 0) {
            func_0053EA90(1, id);
            vehicle = func_0053F4D8(id);
            if (vehicle != 0) {
                vehicle->f2F8 = 0;
            }
            if (is_online_game[0] == 1 && player->f266D != 0 && vehicle != 0 && vehicle->f324 != 0 && vehicle->f324->f34 != 0) {
                func_0045E168(0x333E, 0x789, 2);
            }
            if (vehicle != 0 && vehicle->driver == 0) {
                if (player == vehicle->passenger) {
                    func_0053E310(vehicle, player, 0, 0);
                    vehicle->f328 = player;
                }
                func_0053E580(vehicle, player);
            }
        }
        break;
    case 3:
        if (player != 0) {
            func_0053EA90(2, id);
            vehicle = func_0053F4D8(id);
            if (vehicle != 0) {
                vehicle->f300 = 0;
                if (vehicle->passenger == 0) {
                    if (vehicle->driver == player) {
                        if (player->f266D != 0) {
                            func_0043A710(player->f14->f4C(player), 30, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                            vehicle->f2F4 = 25;
                            vehicle->f290 = vehicle->moby->f10;
                            vehicle->f2A0 = vu0_sub_xyz(vehicle->f210, vehicle->moby->f10);
                            vehicle->f2D8 |= 2;
                        }
                        func_0053E800(vehicle, player, 0, 0);
                        vehicle->f32C = player;
                    }
                    func_0053E158(vehicle, player);
                }
            }
        }
        break;
    case 4:
        vehicle = func_0053F4D8(id);
        if (vehicle != 0) {
            func_0053E800(vehicle, player, 0, 0);
        }
        break;
    case 5:
        vehicle = func_0053F4D8(id);
        if (vehicle != 0) {
            func_0053E310(vehicle, player, 0, 0);
        }
        break;
    }
}
