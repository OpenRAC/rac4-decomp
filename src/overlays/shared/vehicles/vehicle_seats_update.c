/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef vu0_q u128;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 state;
    u8 pad68[0x58];
    vu0_q qC0;
    vu0_q qD0;
    vu0_q qE0;
    vu0_q rotation;
} Obj;
typedef struct {
    u8 pad0[0x1A4];
    s32 w1A4;
} Pad;
typedef struct {
    u8 pad0[0x27B];
    u8 b27B;
} Cam;
typedef struct {
    u8 pad0[0x34];
    s32 swap_button;
    u8 pad38[0x64];
    void (*f9C)(Obj *);
    u8 padA0[0x14];
    s32 (*can_exit)(Obj *);
} Ops;
typedef struct {
    u8 pad0[0x2B0];
    Obj *moby;
    u8 pad2B4[0x4];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0x18];
    s32 flags;
    s16 h2DC;
    u8 pad2DE[0x2];
    u8 b2E0;
    u8 pad2E1[0x43];
    Ops *methods;
} Veh;
struct Hero {
    s32 id;
    u8 pad4[0x1C];
    vu0_q m[4];
    u8 pad60[0x40];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x230];
    s32 w2F0;
    u8 pad2F4[0x7C];
    s32 state_frames;
    u8 pad374[0x46];
    s16 input_lock_timer;
    u8 pad3BC[0x2210];
    s32 state;
    u8 pad25D0[0x9D];
    u8 is_local;
    u8 pad266E[0x76E];
    s32 w2DDC;
    u8 pad2DE0[0x40];
    f32 health;
    u8 pad2E24[0xC4];
    s32 carried_moby;
    u8 pad2EEC[0x8];
    Veh *vehicle;
    Veh *last_vehicle;
    Cam *camera;
    Pad *pad;
    u8 pad2F04[0x10];
    s32 team;
    s32 seat_state;
    s32 seat_time;
};
typedef struct { u8 pad0[0x32]; u8 b32; u8 pad33[7]; u8 b3A; } Glob;

extern s32 session_host_client_id[];
extern s32 is_multiplayer;
extern Glob *match_rules;
extern Hero *hero_if_local(Hero *);
extern void vehicle_event_send(Veh *, u32, u16, s32);
extern void moby_get_aim_point(void *, void *, s32);
extern void hero_position_history_reset(void *);
extern void vehicle_eject_hero(Veh *, Hero *);

/* Copies the three rows of an orientation and gives it a fourth row without translation. */
static __inline__ void frame(vu0_q *d, vu0_q *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    vu0_store_axis3(d);
}

typedef struct {
    u8 f;
} Flag;

/* Returns whether the hero's camera is linked and his state is 0x31. */
static __inline__ u8 riding(Hero *hero) {
    Flag r;

    r.f = 0;
    if (hero->camera != 0 && hero->camera->b27B != 0) {
        r.f = hero->state == 0x31;
    }
    return r.f;
}

/* Runs the two seats of a vehicle: a hero leaves it or changes seats, and the driver is carried
   along; done is set when one of them has moved. */
/* Runs the two seats of a vehicle: a hero leaves it or changes seats, and the driver is carried along; done is set when one of them has moved. */
void vehicle_seats_update(Veh *vehicle, u8 *done) {
    s32 swap = 0;
    Ops *ops = vehicle->methods;
    Hero *hero = hero_if_local(vehicle->driver);

    if (hero != 0) {
        s32 leave = 0;

        if (is_multiplayer == 1 && match_rules->b32 != 0 && hero->team == 1 && vehicle->moby->state == 9) {
            swap = 1;
        }
        if (is_multiplayer == 1 && hero->carried_moby != 0 && (match_rules->b3A == 0 || vehicle->passenger != 0 || ops->swap_button == 0)) {
            leave = 1;
        }
        if ((*done == 0 && hero->state_frames >= 0x1F && vehicle->moby->state != 0xB && vehicle->b2E0 == 0 && hero->input_lock_timer == 0 &&
             (hero->pad->w1A4 & 0x10) && (ops->can_exit == 0 || ops->can_exit(vehicle->moby) != 0)) ||
            hero->health <= 0.0f || riding(hero) || leave) {
            *done = 1;
            vehicle_eject_hero(vehicle, hero);
        } else {
            if (hero->seat_state == 5 || hero->seat_state == 3) {
                if (ops->f9C != 0) {
                    ops->f9C(vehicle->moby);
                }
                if (!(vehicle->flags & 0x2000000)) {
                    hero->w2DDC = 0x1D;
                }
                if (!(vehicle->flags & 0x10000000)) {
                    hero->position = vehicle->moby->position;
                    hero->rotation = vehicle->moby->rotation;
                    frame(hero->m, &vehicle->moby->qC0);
                    hero_position_history_reset(hero);
                    moby_get_aim_point(vehicle->moby, (u8 *)hero + 0xE0, 0);
                    hero->w2F0 = vehicle->b2E0 == 0;
                }
            }
            if (ops->swap_button != 0 && *done == 0 && vehicle->passenger == 0 && hero->input_lock_timer == 0 &&
                ((hero->pad->w1A4 & ops->swap_button) || hero->carried_moby != 0) && vehicle->moby->state != 0xB &&
                vehicle->moby->state != 0xA && vehicle->moby->state != 9 && hero->seat_state != 3) {
                *done = 1;
                hero->seat_state = 3;
                hero->seat_time = 0;
                hero->last_vehicle = vehicle;
                vehicle_event_send(vehicle, hero->id, 1, session_host_client_id[0]);
                *done = 1;
            }
        }
    }
    hero = hero_if_local(vehicle->passenger);
    if (hero != 0) {
        if (is_multiplayer == 1 && match_rules->b32 != 0 && hero->team == 1 && vehicle->moby->state == 9) {
            swap = 1;
        }
        if (ops->swap_button != 0 && *done == 0 && vehicle->driver == 0 && hero->input_lock_timer == 0 && (hero->pad->w1A4 & ops->swap_button) &&
            vehicle->passenger->carried_moby == 0 && vehicle->moby->state != 0xB && vehicle->moby->state != 0xA &&
            vehicle->moby->state != 9 && hero->seat_state != 4 && (vehicle->h2DC != 0 || hero->seat_time >= 0x1E)) {
            hero->seat_state = 4;
            hero->seat_time = 0;
            hero->last_vehicle = vehicle;
            vehicle_event_send(vehicle, hero->id, 0, session_host_client_id[0]);
            *done = 1;
        }
    }
    if (swap) {
        Hero *driver = hero_if_local(vehicle->driver);
        Hero *passenger = hero_if_local(vehicle->passenger);

        if (driver != 0) {
            vehicle_eject_hero(vehicle, driver);
        }
        if (passenger != 0) {
            vehicle_eject_hero(vehicle, passenger);
        }
    }
}
