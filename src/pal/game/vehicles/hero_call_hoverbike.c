/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Vehicle Vehicle;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    struct { u8 pad00[0x10]; s32 f10; } *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[4];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xBC - 0x9C];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
};

typedef struct {
    u8 pad00[0x90];
    void (*f90)(Moby *);
} Info;

struct Vehicle {
    u8 pad000[0x20];
    vu0_q f20;
    u8 pad030[0x2B0 - 0x30];
    Moby *f2B0;
    u8 pad2B4[4];
    Player *driver;
    Player *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    u32 flags;
    u8 pad2DC[0x304 - 0x2DC];
    s32 f304;
    u8 pad308[0x324 - 0x308];
    Info *vehicle_class;
};

struct Player {
    u8 pad00[0xA0];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x2EF4 - 0xC0];
    Vehicle *vehicle;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    Moby *last_vehicle_moby;
    s32 last_vehicle_frame;
    u8 pad2F54[0x31F0 - 0x2F54];
};

typedef struct {
    void (*f0)(Moby *);
} Handler;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 level_game_time_pal[];
extern Player local_heroes[];

extern s32 vehicle_get_count(void);
extern Vehicle *vehicle_get(s32);
extern void vehicle_clear_moby_tint_pal(Vehicle *);
extern void vehicle_enter_driver(Vehicle *, Player *);
extern void vehicle_net_history_reset(vu0_q *, vu0_q *, s32);
extern Handler *class_vtable_get_pal(s32, s32, s32);

/* The first player that is not p. */
static inline Player *other_player(Player *p) {
    Player *other = local_heroes;
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++, other = &local_heroes[i]) {
        if (other != p) {
            break;
        }
    }
    return other;
}

/* How long a player's use of a vehicle counts as recent, in frames: 45 seconds for the own one, 30 for the other's. */
s32 D_00220E70 = 2250;
s32 hoverbike_recall_retry_delay = 1500;

/* Hands p an unused vehicle of class 0x2054, placed at p, when its own last one or the other player's
 * use of one is recent. Takes a vehicle that is marked free, or else the farthest from the other player. */
s32 func_00540AB0__pal(Player *p) {
    if (is_online_game != 0) {
        return 0;
    }
    if (D_0021EE58 == 1 && p->last_vehicle_moby != NULL && p->last_vehicle_moby->class_id == 0x2054) {
        Player *other = other_player(p);
        s32 recent;

        recent = game_frame_count < p->last_vehicle_frame + D_00220E70 ||
            (other->vehicle != NULL && other->vehicle->f2B0->class_id == 0x2054) ||
            (other->last_vehicle_moby != NULL && other->last_vehicle_moby->class_id == 0x2054 && game_frame_count < other->last_vehicle_frame + hoverbike_recall_retry_delay);
        if (recent) {
            f32 best = 0.0f;
            Vehicle *found = NULL;
            Vehicle *v;
            s32 i;

            for (i = 0, v = vehicle_get(0); i < vehicle_get_count(); i++, v = vehicle_get(i)) {
                if (v != NULL && v->f2B0 != NULL && v->f2B0->class_id == 0x2054 && v->driver == NULL && v->passenger == NULL) {
                    f32 dist;

                    if (v->f2B0->f67 == 7 || v->f2B0->f67 == 8 || (v->f2B0->mode_flags & 1)) {
                        found = v;
                        break;
                    }
                    dist = vu0_stored_x(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(v->f2B0->pos, other->position)), vu0_ones()));
                    if (v->f2B0->f31 == 0) {
                        dist += 25.0f;
                    }
                    if (dist > best) {
                        best = dist;
                        found = v;
                    }
                }
            }
            if (found != NULL) {
                Info *info = found->vehicle_class;

                found->f2B0->pos = p->position;
                found->f2B0->fF0 = p->rotation;
                found->f2B0->collision = found->f2B0->class_data->f10;
                found->f2B0->mode_flags &= 0xFFBE;
                found->f2B0->f67 = 0;
                found->f304 = 0;
                found->f2B0->hit_slot = 0xFF;
                vehicle_net_history_reset(&found->f20, &found->f2B0->pos, level_game_time_pal[0]);
                found->flags |= 8;
                vehicle_clear_moby_tint_pal(found);
                if (info->f90 != NULL) {
                    info->f90(found->f2B0);
                }
                vehicle_enter_driver(found, p);
                class_vtable_get_pal(found->f2B0->class_id, 0, 4)->f0(found->f2B0);
                return 1;
            }
        }
    }
    return 0;
}
