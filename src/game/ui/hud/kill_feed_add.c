#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 killer;
    s32 *victim;
    s32 weapon;
    s32 frames_left;
    s32 f10;
} KillFeedLine;

typedef struct {
    u8 pad[0x1C];
    s32 kill_line_count;
    KillFeedLine kill_lines[3];
} MatchStats;

extern void *local_hero_get(s32 arg0);
extern s32 *hero_count_ptr;
extern MatchStats match_stats;

/* Adds a kill to the three-line kill feed, replacing the line with the least time left; lines
   about the local player stay 180 frames, others 120. */
void kill_feed_add(s32 killer, s32 *victim, s32 weapon) {
    s32 slot = 0;
    s32 least_time;
    s32 i;
    s32 local_team;
    void *hero;

    least_time = match_stats.kill_lines[0].frames_left;
    match_stats.kill_line_count++;
    if (*hero_count_ptr < 3) {
        if (match_stats.kill_line_count > 3) {
            match_stats.kill_line_count = 3;
        }
    } else if (match_stats.kill_line_count > 2) {
        match_stats.kill_line_count = 2;
    }
    if (least_time > 0) {
        for (i = 0; (*hero_count_ptr < 3) ? (i < 3) : (i < 2); i++) {
            if (match_stats.kill_lines[i].frames_left < least_time) {
                least_time = match_stats.kill_lines[i].frames_left;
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
        match_stats.kill_lines[slot].f10 = 0;
        match_stats.kill_lines[slot].frames_left = 180;
    } else {
        match_stats.kill_lines[slot].f10 = 0;
        match_stats.kill_lines[slot].frames_left = 120;
    }
    match_stats.kill_lines[slot].killer = killer;
    match_stats.kill_lines[slot].victim = victim;
    match_stats.kill_lines[slot].weapon = weapon;
}
