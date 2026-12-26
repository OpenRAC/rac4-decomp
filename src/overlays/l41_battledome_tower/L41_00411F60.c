/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    s32 respawn_delay;
    s32 taken_time;
    u8 padE8[0xC];
    s32 fF4;
} Vars;

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0xB];
    u8 hit_slot;
    u8 pad2D[0x7F];
    Vars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    u8 pad0[0x20];
    s32 source_moby;
    s32 damage_flags;
    u8 pad28[4];
    f32 damage;
} Hit;

typedef struct {
    s32 id;
    u8 pad4[0x9C];
    vu0_q position;
    u8 padB0[0x25BD];
    u8 is_local;
    u8 pad266E[0x7B2];
    f32 health;
} Player;

extern HitSlot damage_queue[];
extern s32 level_game_time[];
extern Player *hero_list_full[];

extern Hit *moby_damage_get(Moby *, s32, s32);
extern void pickup_play_collect_effects(Moby *, s32, Hit *);
extern void moby_set_state(Moby *, s32, s32);
extern Player *func_00510FB8(s32);
extern s32 pickup_event_pending_open(Moby *);
extern void pickup_event_send_open(Moby *, Player *);
extern s32 pickup_can_collect(Player *, Moby *);
extern void pickup_event_send_player(Moby *, s32);
extern s32 capture_point_event2_pending(Moby *);
extern void weapon_pickup_send_expire(Moby *);

/* The hit the item took, if any. */
static __inline__ Hit *get_hit(Moby *moby) {
    if (moby->hit_slot == 0xFF || (damage_queue + moby->hit_slot)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0x581801, 0);
}

/* The square of the distance. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Looks for a living player near the item who may take it, and tells the others. */
static __inline__ void look_for_player(Moby *moby) {
    s32 i;

    for (i = 0; i < 10; i++) {
        Player *player = hero_list_full[i];

        if (player != 0 && distance2(player->position, moby->position) < 4.5f && pickup_can_collect(player, moby) &&
            player->health > 0.0f) {
            pickup_event_send_player(moby, player->id);
            break;
        }
    }
}

/* Update of an item in the tower. State 1 waits for a hit; 2, 4 and 5 look for a player near; 6 brings the item
 * back after its delay. */
s32 func_L41_00411F60(Moby *moby) {
    Vars *vars = moby->pvars;
    Hit *hit = get_hit(moby);
    Player *player;
    s32 use;

    if (hit != 0 && hit->damage_flags == 0x100000) {
        hit = 0;
    }
    moby->hit_slot = 0xFF;
    switch (moby->state) {
    case 2:
        look_for_player(moby);
        break;
    case 1:
        if (hit != 0 && hit->damage > 0.0f && pickup_event_pending_open(moby) == 0) {
            pickup_play_collect_effects(moby, 0, hit);
            use = 1;
            moby_set_state(moby, 2, -1);
            player = 0;
            if (hit->source_moby != 0) {
                player = func_00510FB8(hit->source_moby);
                if (player != 0 && player->is_local == 0) {
                    use = 0;
                }
            }
            if (use != 0) {
                pickup_event_send_open(moby, player);
            }
        }
        break;
    case 4:
    case 5:
        look_for_player(moby);
        break;
    case 6:
        if (vars->fF4 != 0 && vars->respawn_delay > 0 && vars->respawn_delay < level_game_time[0] - vars->taken_time) {
            if (capture_point_event2_pending(moby) == 0) {
                weapon_pickup_send_expire(moby);
            }
        }
        break;
    }
    return 0;
}
