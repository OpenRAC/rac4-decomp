/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u32 f4;
    s32 start_time;
    u8 padC[0x38 - 0xC];
    s32 f38;
} RespawnPickupVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    RespawnPickupVars *vars;
    u8 padB0[0xE];
    u8 fBE;
} PickupMoby;

typedef struct {
    s32 id;
    u8 pad4[0x9C];
    vu0_q position;
} Player;

extern s32 level_game_time[];
extern Player *hero_pointers[];
extern void moby_set_state(void *, s32, s32);
extern s32 weapon_pickup_event1_pending(PickupMoby *);
extern s32 moby_has_event_2(PickupMoby *);
extern void weapon_pickup_send_taken(PickupMoby *, s32);
extern void weapon_pickup_send_contents(PickupMoby *);
extern void weapon_pickup_send_expire(PickupMoby *);
extern s32 weapon_pickup_has_new_weapon(Player *, PickupMoby *);
extern s32 weapon_pickup_can_be_taken(Player *, PickupMoby *, s32);

s32 respawn_pickup_respawn_delay = 0x7530;
f32 respawn_pickup_reach_distance_squared = 4.0f;

/* The squared length of a vector. */
static __inline__ f32 length2(vu0_q v)
{
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a player is within reach of a pickup. */
static __inline__ s32 in_reach(Player *player, PickupMoby *pickup)
{
    s32 near = length2(vu0_sub_xyz(player->position, pickup->position)) < respawn_pickup_reach_distance_squared;

    return (u8)near;
}

/* Marks the pickup's state as entered; 1 the first time. */
static __inline__ s32 state_entered(PickupMoby *pickup)
{
    if ((pickup->fBE ^ 1) & 1) {
        pickup->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Updates a weapon pickup. With init set it clears its variables and notes the time. Later it expires after a time limit,
   sends a take event for a near player who may have it, and in state 3 sends its contents. */
s32 respawn_pickup_contents_update(PickupMoby *pickup, s32 init)
{
    RespawnPickupVars *vars = pickup->vars;
    s32 i;

    if (init != 0) {
        vars->f0 = -1;
        vars->f4 = 0xFFFFFFFF;
        vars->start_time = level_game_time[0];
        return 0;
    }
    switch (pickup->state) {
    case 0:
        return 0;
    case 1:
    case 2:
        if (vars->start_time + respawn_pickup_respawn_delay < level_game_time[0]) {
            moby_set_state(pickup, 4, -1);
            if (moby_has_event_2(pickup) == 0) {
                weapon_pickup_send_expire(pickup);
            }
            return 0;
        }
        for (i = 0; i < 10; i++) {
            Player *player = hero_pointers[i];

            if (player != 0 && in_reach(player, pickup) &&
                (weapon_pickup_can_be_taken(player, pickup, 1) != 0 || weapon_pickup_has_new_weapon(player, pickup) != 0)) {
                weapon_pickup_send_taken(pickup, player->id);
                break;
            }
        }
        return 0;
    case 3:
        if (vars->f38 == 0 && state_entered(pickup)) {
            if (weapon_pickup_event1_pending(pickup) == 0) {
                weapon_pickup_send_contents(pickup);
            }
        }
        return 0;
    }
    return 0;
}
