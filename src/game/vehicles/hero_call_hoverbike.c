/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Class *class_data;
    u8 pad28[0x2C - 0x28];
    u8 hit_slot;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xBC - 0x9C];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad0[0x90];
    void (*f90)(Moby *);
} Methods;

typedef struct {
    u8 pad0[0x20];
    u8 motion_history[0x2B0 - 0x20];
    Moby *moby;
    u8 pad2B4[0x2B8 - 0x2B4];
    s32 driver;
    s32 passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[0x304 - 0x2DC];
    s32 f304;
    u8 pad308[0x324 - 0x308];
    Methods *vehicle_class;
} Vehicle;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x2EF4 - 0xC0];
    Vehicle *vehicle;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    Moby *last_vehicle_moby;
    s32 last_vehicle_frame;
    u8 pad2F54[0x31F0 - 0x2F54];
} Player;

typedef struct {
    void (*f0)(Moby *);
} Hook;

extern s32 level_game_time[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 hoverbike_recall_delay = 2700;
s32 hoverbike_recall_retry_delay = 1800;
extern Player local_heroes[];
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 vehicle_get_count(void);
extern Vehicle *vehicle_get(s32);
extern void vehicle_enter_driver(Vehicle *, Player *);
extern void vehicle_clear_moby_tint(Vehicle *);
extern void vehicle_net_history_reset(u8 *, vu0_q *, s32);

static __inline__ Player *other_player(Player *player) {
    Player *other = local_heroes;
    s32 i;

    for (i = 0; i < *hero_count_ptr; ) {
        if (other != player) {
            break;
        }
        i++;
        other = &local_heroes[i];
    }
    return other;
}

static __inline__ s32 may_call(s32 left, s32 delay, s32 now, Player *other) {
    s32 may = 0;

    if (now < left + delay || (other->vehicle != NULL && other->vehicle->moby->class_id == 0x2054)
        || (other->last_vehicle_moby != NULL && other->last_vehicle_moby->class_id == 0x2054 && now < other->last_vehicle_frame + hoverbike_recall_retry_delay)) {
        may = 1;
    }
    return may;
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_reduce_xyz(vu0_mul(v, v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* Brings the player's hoverbike back to him: takes a free one, the farthest from the other player unless one is hidden, and seats him in it. */
s32 hero_call_hoverbike(Player *hero) {
    Player *other;

    if (is_online_game != 0) {
        return 0;
    }
    if (D_0021EDD8 == 1 && hero->last_vehicle_moby != NULL && hero->last_vehicle_moby->class_id == 0x2054) {
        other = other_player(hero);
        if (may_call(hero->last_vehicle_frame, hoverbike_recall_delay, game_frame_count, other)) {
            f32 farthest = 0.0f;
            Vehicle *vehicle = vehicle_get(0);
            Vehicle *best = NULL;
            s32 i = 0;

            while (i < vehicle_get_count()) {
                if (vehicle != NULL && vehicle->moby != NULL && vehicle->moby->class_id == 0x2054 && vehicle->driver == 0 && vehicle->passenger == 0) {
                    f32 distance;

                    if (vehicle->moby->f67 == 7 || vehicle->moby->f67 == 8 || (vehicle->moby->mode_flags & 1)) {
                        best = vehicle;
                        break;
                    }
                    distance = distance2(vehicle->moby->position, other->position);
                    if (vehicle->moby->f31 == 0) {
                        distance += 25.0f;
                    }
                    if (distance > farthest) {
                        farthest = distance;
                        best = vehicle;
                    }
                }
                i++;
                vehicle = vehicle_get(i);
            }
            if (best != NULL) {
                Methods *methods = best->vehicle_class;

                best->moby->position = hero->position;
                best->moby->fF0 = hero->rotation;
                best->moby->collision = best->moby->class_data->collision;
                best->moby->mode_flags &= ~0x41;
                best->moby->f67 = 0;
                best->f304 = 0;
                best->moby->hit_slot = 0xFF;
                vehicle_net_history_reset(best->motion_history, &best->moby->position, level_game_time[0]);
                best->flags |= 8;
                vehicle_clear_moby_tint(best);
                if (methods->f90 != NULL) {
                    methods->f90(best->moby);
                }
                vehicle_enter_driver(best, hero);
                class_vtable_get(best->moby->class_id, 0, 4)->f0(best->moby);
                return 1;
            }
        }
    }
    return 0;
}
