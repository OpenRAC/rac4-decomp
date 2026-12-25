#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type2;

typedef struct {
    u8 pad[0x1C];
    s32 f1C;
    Type2 f20[3];
} Type1;

extern void *local_hero_get(s32 arg0);
extern s32 *hero_count_ptr;
extern Type1 match_stats;

/* Adds a kill to the three-line kill feed, replacing the line with the least time left; lines
   about the local player stay 180 frames, others 120. */
void kill_feed_add(s32 killer, s32 *victim, s32 weapon) {
    s32 slot = 0;
    s32 least_time;
    s32 i;
    s32 local_team;
    void *hero;

    least_time = match_stats.f20[0].fC;
    match_stats.f1C++;
    if (*hero_count_ptr < 3) {
        if (match_stats.f1C > 3) {
            match_stats.f1C = 3;
        }
    } else if (match_stats.f1C > 2) {
        match_stats.f1C = 2;
    }
    if (least_time > 0) {
        for (i = 0; (*hero_count_ptr < 3) ? (i < 3) : (i < 2); i++) {
            if (match_stats.f20[i].fC < least_time) {
                least_time = match_stats.f20[i].fC;
                slot = i;
            }
        }
    }
    local_team = -1;
    hero = local_hero_get(0);
    if (hero != NULL) {
        local_team = *(s32 *)((u8 *)hero + 0x2F10);
    }
    if (killer == local_team) {
        match_stats.f20[slot].f10 = 0;
        match_stats.f20[slot].fC = 180;
    } else {
        match_stats.f20[slot].f10 = 0;
        match_stats.f20[slot].fC = 120;
    }
    match_stats.f20[slot].f0 = killer;
    match_stats.f20[slot].f4 = victim;
    match_stats.f20[slot].f8 = weapon;
}
