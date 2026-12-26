#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x31];
    u8 failed;
} Run;

typedef struct {
    u8 pad0[0x2654];
    f32 time;
    u8 pad2658[0x266D - 0x2658];
    u8 skip_time;
    u8 pad266E[0x2EF0 - 0x266E];
    Run *run;
} Score;

extern f32 D_00222B8C;
extern f32 D_00222B88;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern f32 hero_get_nearest_distance(Run *);

/* Updates the elapsed value of the player's record and returns a rating from 1 to 5, which drops
   as two load fractions, the mode and that value rise. */
s32 effect_detail_rate_for_player(Score *player) {
    s32 failed = 0;
    s32 rating;

    if (player->run == 0 || player->run->failed != 0) {
        failed = 1;
    }
    if (player->run != 0) {
        if (player->skip_time) {
            *(s32 *)&player->time = 0;
        } else {
            player->time = hero_get_nearest_distance(player->run);
        }
    }
    rating = 5;
    if (0.99f <= D_00222B8C || 0.99f <= D_00222B88 || (!failed && 5.0f < player->time)) {
        return 1;
    }
    if (0.93f <= D_00222B8C) {
        rating = 4;
    }
    if (0.98f <= D_00222B8C) {
        rating--;
    }
    if (multiplayer_match_mode == 1) {
        rating--;
    }
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        rating -= 2;
    }
    if (10.0f <= player->time) {
        rating--;
    }
    if (25.0f <= player->time) {
        rating--;
    }
    return rating > 0 ? rating : 1;
}
