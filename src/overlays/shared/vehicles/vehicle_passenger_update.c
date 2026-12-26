/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef vu0_q u128;
typedef union { vu0_q q; f32 f[4]; } Vec4;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 state;
    u8 pad68[0x58];
    vu0_q axis_x;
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
    u8 pad0[0xA0];
    void (*fA0)(Obj *);
    u8 padA4[0x10];
    s32 (*can_exit)(Obj *);
} Ops;
typedef struct {
    u8 pad0[0x230];
    Vec4 q230;
    Vec4 aim_angles;
    u8 pad250[0x60];
    Obj *moby;
    u8 pad2B4[0x4];
    s32 w2B8;
    u8 pad2BC[0x8];
    s32 last_send_time;
    u8 pad2C8[0x10];
    s32 flags;
    u8 pad2DC[0x4];
    u8 b2E0;
    u8 pad2E1[0x27];
    s32 w308;
    u8 pad30C[0x18];
    Ops *methods;
} Veh;
typedef struct {
    u8 pad0[0x20];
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
    u8 pad2EF8[0x4];
    Cam *camera;
    Pad *pad;
    u8 pad2F04[0x14];
    s32 seat_state;
    u8 pad2F1C[0xCE];
    u8 net_slot;
} Hero;
typedef struct { u8 pad0[0x3A]; u8 b3A; } Glob;

extern s32 level_game_time[];
extern s32 is_multiplayer;
extern Glob *match_rules;
extern s32 D_00222260;
extern void hero_position_history_reset(void *);
extern void moby_get_aim_point(void *, void *, s32);
extern void pad_clear_history(void *);
extern u128 vehicle_find_exit_position(void *, s32);
extern void vehicle_exit_passenger(void *, void *, s32, s32);
extern void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_0044E060(void *, void *, u128, s32);
extern f32 angle_distance(f32, f32);
extern void vehicle_state_send(void *, s32, s32, s32, s32);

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

/* Updates a hero riding in a vehicle's passenger seat: follows the vehicle, handles leaving it and sends the aim. */
void vehicle_passenger_update(Hero *hero, s32 seat_handled) {
    Veh *vehicle;
    s32 now;
    Ops *ops;

    if (hero->seat_state != 6) {
        return;
    }
    vehicle = hero->vehicle;
    if (vehicle == 0) {
        return;
    }
    ops = vehicle->methods;
    if (ops->fA0 != 0) {
        ops->fA0(vehicle->moby);
    }
    if (hero->is_local == 0) {
        return;
    }
    now = level_game_time[0];
    if (!(vehicle->flags & 0x8000000)) {
        hero->w2DDC = 0x1D;
    }
    hero->position = vehicle->moby->position;
    hero->rotation = vehicle->moby->rotation;
    frame(hero->m, &vehicle->moby->axis_x);
    hero_position_history_reset(hero);
    moby_get_aim_point(vehicle->moby, (u8 *)hero + 0xE0, 0);
    hero->w2F0 = vehicle->b2E0 == 0;
    if (seat_handled == 0 && vehicle->moby->state != 0xB) {
        u128 exit_pos;
        if ((is_multiplayer == 1 && match_rules->b3A == 0 && hero->carried_moby != 0) ||
            (!(vehicle->b2E0 != 0 && (vehicle->w2B8 != 0 || hero->carried_moby == 0)) &&
             ((hero->state_frames >= 0x1F && hero->input_lock_timer == 0 && (hero->pad->w1A4 & 0x10)) || hero->health <= 0.0f ||
              riding(hero)))) {
            if (ops->can_exit == 0 || ops->can_exit(vehicle->moby) != 0) {
            pad_clear_history(hero->pad);
            vehicle->w308 = hero->net_slot + 1;
            exit_pos = vehicle_find_exit_position(vehicle, 0);
            vehicle_exit_passenger(vehicle, hero, 1, 0);
            hero_teleport(hero, &exit_pos, &hero->rotation, hero->state, 1, 0, 0, 0);
            func_0044E060(&D_00222260, hero, exit_pos, 1);
            }
        }
    }
    if (now >= vehicle->last_send_time + 0x1A) {
        if (angle_distance(vehicle->aim_angles.f[0], vehicle->q230.f[0]) > 0.02617994f ||
            angle_distance(vehicle->aim_angles.f[1], vehicle->q230.f[1]) > 0.02617994f ||
            angle_distance(vehicle->aim_angles.f[2], vehicle->q230.f[2]) > 0.02617994f) {
            vehicle->last_send_time = now;
            vehicle_state_send(vehicle, now, 0, 0, 1);
            vehicle->aim_angles = vehicle->q230;
        }
    }
}
