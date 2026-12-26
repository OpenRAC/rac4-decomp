/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char _p0[0x64];
    s32 end_time;
    char _p68[0x4CC - 0x68];
    f32 shown_hill_time[10];
    f32 hill_time[10];
} MatchStats;

typedef struct {
    s32 f0;
    s32 last_counted_time;
    s32 pad8[2];
} HillHoldTime;

typedef struct {
    char _p0[0x218];
    s32 time_ms;
} OnlineSessionState;

typedef struct {
    char _p0[0x1D];
    u8 hill_time_limit;
} MatchRules;

extern MatchStats match_stats;
extern s32 match_hill_time_records[][4];
extern s32 *hero_list[];
extern OnlineSessionState online_session_state_pal;
extern MatchRules *match_rules;

extern s32 hero_net_is_responsive(void *);
extern void match_reward_hill_holder(s32);
extern f32 math_approach(f32 *value, f32 target, f32 step);

/* Adds up each player's hill time while he holds it, eases the shown value toward it and clamps
   both to the rules' limit. */
void match_update_hill_time(void) {
    s32 player;
    f32 zero = 0.0f;
    f32 ms_per_second = 1000.0f;

    for (player = 0; player < 10; player++) {
        if (match_stats.end_time == 0) {
            if (hero_list[player] == 0) {
                continue;
            }
            if (hero_net_is_responsive(hero_list[player]) != 0 && match_hill_time_records[player][0] > 0) {
                match_stats.hill_time[player] += (f32)(online_session_state_pal.time_ms - match_hill_time_records[player][1]) / ms_per_second;
                match_reward_hill_holder(player);
                match_hill_time_records[player][1] = online_session_state_pal.time_ms;
            }
        }
        if (hero_list[player] != 0) {
            if (match_stats.end_time != 0) {
                match_stats.hill_time[player] = match_stats.shown_hill_time[player];
                match_hill_time_records[player][0] = 0;
            } else {
                math_approach(&match_stats.shown_hill_time[player], match_stats.hill_time[player], 0.020000001f);
            }
            if (match_rules->hill_time_limit != 0) {
                f32 limit = (f32)match_rules->hill_time_limit * 30.0f;

                match_stats.hill_time[player] = fmax_asm(fmin_asm(match_stats.hill_time[player], limit), zero);
                match_stats.shown_hill_time[player] = fmax_asm(fmin_asm(match_stats.shown_hill_time[player], limit), zero);
            }
        }
    }
}
