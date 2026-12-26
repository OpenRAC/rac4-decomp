/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { s32 item_slot; u8 pad4[6]; s16 hA; s32 respawn_time; s32 taken_time; } PickupVars;
typedef struct { u8 pad0[0xA0]; vu0_q pos; } Player;
typedef struct { u8 pad0[0x10]; vu0_q pos; u8 state; u8 pad21[0x8B]; PickupVars *vars; } Pickup;
extern s32 item_stand_get_weapon_id(s32);
extern s32 match_rules_allow_item(s32);
extern s32 item_stand_pick_random_item(s32);
extern s32 item_stand_event_pending_item(Pickup *);
extern void item_stand_send_item(Pickup *, s32);
extern s32 item_stand_can_hero_take(Player *, Pickup *);
extern void item_stand_send_taken(Pickup *, s32);
extern s32 item_stand_event_pending_renew(Pickup *);
extern void item_stand_send_renew(Pickup *);
extern Player *hero_list_full[];
extern s32 level_game_time[];

static __inline__ f32 dist2(vu0_q d) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(d), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Per-frame item stand logic when reset is 0: sends a new item when the current one is not
   allowed, reports a nearby player who may take it, and brings a taken item back after its time
   limit. Always returns 0. */
s32 item_stand_tick(Pickup *pickup, s32 reset) {
    PickupVars *vars = pickup->vars;
    s32 weapon_id;
    s32 i;
    Player *player;
    f32 range_squared;

    if (reset != 0) {
        return 0;
    }
    weapon_id = item_stand_get_weapon_id(vars->item_slot);
    if (weapon_id == 0 || match_rules_allow_item(weapon_id) == 0) {
        {
            s32 next_item = item_stand_pick_random_item(vars->item_slot);
            if (item_stand_event_pending_item(pickup) == 0) {
                item_stand_send_item(pickup, next_item);
            }
            return 0;
        }
    }
    switch (pickup->state) {
    case 1:
    case 2:
        range_squared = 4.0f;
        for (i = 0; i < 10; i++) {
            player = hero_list_full[i];
            if (player != 0 && dist2(vu0_sub_xyz(player->pos, pickup->pos)) < range_squared && item_stand_can_hero_take(player, pickup) != 0) {
                item_stand_send_taken(pickup, *(s32 *)player);
                return 0;
            }
        }
        break;
    case 3:
        if (vars->hA != 0 && vars->respawn_time > 0 && vars->respawn_time < level_game_time[0] - vars->taken_time) {
            if (item_stand_event_pending_renew(pickup) == 0) {
                item_stand_send_renew(pickup);
            }
        }
        break;
    }
    return 0;
}
