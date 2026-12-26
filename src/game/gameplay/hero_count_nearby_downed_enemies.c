/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 action;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2F10 - 0x2E24];
    s32 player_index;
} Player;

extern Player *hero_list[];
extern struct {
    u8 pad00[0x544];
    u16 nearby[10];
} match_stats;
extern s32 func_00512748(u8 *);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 hero_net_is_responsive(void *);

/* Adds to this hero's nearby counter one for each downed hero of another team within 1.5 units
   that passes `hero_net_is_responsive`, and when there was one also the number of teammates within 2.5
   units. */
void hero_count_nearby_downed_enemies(Player *hero) {
    union { vu0_q q; f32 x; } distance_sum;
    vu0_q ones = vu0_ones();
    f32 distance_sq;
    Player *other;
    s32 i, action, found_downed, teammates_near;

    found_downed = 0;
    teammates_near = 0;
    for (i = 0; i < 10; i++) {
        other = hero_list[i];
        if (!other || other == hero)
            continue;
        { vu0_q d = vu0_sub_xyz(hero->position, other->position);
        distance_sum.q = vu0_reduce_scheduled_xyz(vu0_square(d), ones); }
        distance_sq = vu0_read_x(distance_sum.q);
        if (func_00512748((u8 *)other) != func_00512748((u8 *)hero)) {
            if (other->health <= 0.f || (action = other->action) == 0x39 || action == 0x68 || action == 0x6a || action == 0x76 ||
                action == 0x7a || action == 0x7b || action == 0x7e || action == 0x7f || action == 0x94 || action == 0x99 ||
                hero_vehicle_is_wrecked(other)) {
                if (hero_net_is_responsive(other) && distance_sq < 2.25f) {
                    match_stats.nearby[hero->player_index]++;
                    found_downed = 1;
                }
            }
        } else if (func_00512748((u8 *)hero_list[i]) == func_00512748((u8 *)hero) && distance_sq < 6.25f)
            teammates_near++;
    }
    if (found_downed && teammates_near > 0)
        match_stats.nearby[hero->player_index] += teammates_near;
}
