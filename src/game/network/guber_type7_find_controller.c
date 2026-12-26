/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 client_index;
    s32 f4;
} Link;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x251C];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x91C];
    s32 vehicle;
    u8 pad2EF8[0x1C];
    s32 team;
    u8 pad2F18[0x10];
    Link *net_player;
} Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 f30;
    u8 pad31[0x8D];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x2C];
    s32 f48;
} Item;

extern Player *hero_list[];
f32 guber_type7_team_penalty = 10.0f;
f32 guber_type7_hero_state_penalty = 10.0f;
f32 guber_type7_vehicle_penalty = 5.0f;

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

typedef struct { u8 on; } Linked;

static __inline__ u8 is_linked(Player *player) {
    Linked on;

    on.on = 0;
    if (player->state != 0x9B && player->net_player != 0) {
        on.on = player->net_player->f4 != 0;
    }
    return on.on;
}

/* Returns the client number of the player closest to the guber's moby within its range (255
   means 1024), with penalties added to distances, or -1; also gives the smallest distance and
   the current controller's. */
s32 guber_type7_find_controller(Item *guber, f32 *nearest, f32 *own) {
    f32 range = guber->moby->f30;
    f32 range_squared;
    s32 best = -1;
    s32 i;

    if (guber->moby->f30 == 0xFF) range = 1024.0f;
    range_squared = range * range;
    *own = *nearest = range + 1.0f;
    for (i = 0; i < 10; i++) {
        Player *player = hero_list[i];
        if (player != 0) {
            f32 distance_squared = distance2(player->position, guber->moby->position);
            if (distance_squared < range_squared) {
                f32 root = sqrt_asm(distance_squared);
                f32 distance = root;
                if (player->team == 0 && (guber->moby->fBE & 0x10)) {
                    distance += guber_type7_team_penalty;
                } else if (player->team == 1 && (guber->moby->fBE & 8)) {
                    distance = root + guber_type7_team_penalty;
                }
                if (player->state_type == 0x14) distance += guber_type7_hero_state_penalty;
                if (player->vehicle != 0) distance += guber_type7_vehicle_penalty;
                if (range < distance) distance = range;
                if (i == guber->f48) *own = distance;
                if (distance < *nearest) {
                    *nearest = distance;
                    best = i;
                }
            }
        }
    }
    if ((u32)best < 10 && hero_list[best] != 0 && (u8)is_linked(hero_list[best])) best = hero_list[best]->net_player->client_index;
    else best = -1;
    return best;
}
