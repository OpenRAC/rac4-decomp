/* cflags: -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[9];
    s8 f9;
    s8 fA;
    u8 padB[3];
    s8 fE;
    u8 padF[0x26 - 0xF];
    u8 f26;
    u8 f27;
    u8 f28;
    u8 pad29[0x32 - 0x29];
    u8 f32_;
} MatchRules;
typedef struct {
    s32 f0;
    s32 f4;
    u8 x[10];
    u8 y[10];
    u8 z[10];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    s32 vote_start[2];
    s32 last[2];
    u8 pad54[0x6C - 0x54];
    s32 active_since[2];
} Data;
typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Object;
typedef struct {
    u8 pad0[0x594];
    u8 f594[10];
    u8 f59E[10];
    u8 pad5A8[0x5B4 - 0x5A8];
    f32 time[2];
} Board;
typedef struct {
    u8 pad0[0x218];
    s32 time;
} Game;
typedef struct {
    u8 pad0[0x2F10];
    s32 slot;
    s32 side;
} Player;
typedef struct {
    s32 kind;
    s32 voters;
    s32 votes;
    s32 per_item[5];
} Cand;

extern MatchRules *match_rules;
extern s32 game_frame_count;
extern Board match_player_stats_l41;
extern Player *hero_list_l41[10];
extern Game online_session_state;

extern s32 team_upgrade_random_choice(s32);
extern s32 team_upgrade_event3_matches(Object *, s32);
extern void team_upgrade_send_player_upgrade(Object *, s32, s32, s32);
extern s32 team_upgrade_event0_matches(Object *, s32);
extern void team_upgrade_send_event0(Object *, s32, s32);
extern s32 team_upgrade_event2_matches(Object *, s32);
extern void team_upgrade_send_event2(Object *, s32, s32, s32, s32);
extern f32 team_upgrade_get_duration_scale(Object *, s32);
extern s32 team_upgrade_get_time_left(s32);
extern s32 rand_below(s32);

static inline u8 *at(u8 *p, s32 i)
{
    return p + i;
}

/* Updates the team upgrades: when a team's meter reaches 60 it opens a choice and counts the
   players' votes, activates the winner (random on a tie or when the time runs out) and ends it
   after its duration. Returns 0. */
s32 team_upgrade_update(Object *moby, s32 mode)
{
    Data *vars = moby->data;
    s32 i;

    if (mode != 0) return 0;
    if (match_rules->f32_ != 0) return 0;
    if (match_rules->fA != 0) return 0;
    if (match_rules->f9 == 0) return 0;
    if (match_rules->fE != 0) {
        if (match_rules->f27 == 3) {
            for (i = 0; i < 2; i++) {
                f32 full_meter = 60.0f;
                s32 *h = &vars->active_since[i];

                if (full_meter <= match_player_stats_l41.time[i] && *h == 0) {
                    u8 *q = &match_player_stats_l41.f59E[i];
                    u8 u = q[-10];
                    u8 w = q[0];
                    s32 kind = 1;
                    s32 item;

                    if (u) kind = 2;
                    if (w) kind = 3;
                    item = team_upgrade_random_choice(kind);
                    if (match_rules->f28 == 0) {
                        if (!team_upgrade_event3_matches(moby, i) && item) {
                            team_upgrade_send_player_upgrade(moby, i, kind, item);
                        }
                    } else {
                        if (!team_upgrade_event2_matches(moby, i) && item) {
                            team_upgrade_send_event2(moby, i, kind, item, online_session_state.time);
                        }
                    }
                }
            }
        } else if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            Cand tally[2];
            s32 m;

            s32 tied[5];
            s32 j;
            s32 k;
            Player *hero;

            for (m = 0; m < 2; m++) {
                u8 u = match_player_stats_l41.f594[m];
                u8 w = match_player_stats_l41.f59E[m];
                s32 kind = 1;

                if (u) kind = 2;
                if (w) kind = 3;
                tally[m].kind = kind;
                tally[m].voters = 0;
                tally[m].votes = 0;
                {
                    s32 q;

                    for (q = 0; q < 5; q++) {
                        tally[m].per_item[q] = 0;
                    }
                }
                if (match_player_stats_l41.time[m] >= 60.0f && vars->active_since[m] == 0) {
                    if (vars->vote_start[m] == 0 && !team_upgrade_event0_matches(moby, m)) {
                        s32 t = team_upgrade_get_time_left(m);

                        vars->vote_start[m] = online_session_state.time + t;
                        vars->last[m] = online_session_state.time + t;
                        team_upgrade_send_event0(moby, m, vars->vote_start[m]);
                    }
                } else {
                    if (vars->vote_start[m] != 0 && !team_upgrade_event0_matches(moby, m)) {
                        vars->vote_start[m] = 0;
                        vars->last[m] = 0;
                        team_upgrade_send_event0(moby, m, vars->vote_start[m]);
                    }
                }
            }
            for (k = 0, hero = hero_list_l41[0]; k < 10; k++, hero = hero_list_l41[k]) {
                if (hero != 0) {
                    s32 slot;

                    m = hero->side;
                    slot = hero->slot;

                    if (match_player_stats_l41.time[m] >= 60.0f && vars->active_since[m] == 0) {
                        tally[m].voters++;
                        switch (tally[m].kind) {
                        case 1: {
                            u8 *p = at(vars->x, slot);
                            if (*p != 0) {
                                tally[m].votes++;
                                tally[m].per_item[*p]++;
                            }
                            break;
                        }
                        case 2: {
                            u8 *p = at(vars->y, slot);
                            if (*p != 0) {
                                tally[m].votes++;
                                tally[m].per_item[*p]++;
                            }
                            break;
                        }
                        case 3: {
                            u8 *p = at(vars->z, slot);
                            if (*p != 0) {
                                tally[m].votes++;
                                tally[m].per_item[*p]++;
                            }
                            break;
                        }
                        default: continue;
                        }
                    }
                }
            }
            for (m = 0; m < 2; m++) {
                s32 go = 0;

                if (match_rules->f28 == 0) {
                    if (match_player_stats_l41.time[m] >= 60.0f) {
                        if (!team_upgrade_event3_matches(moby, m)) go = 1;
                    }
                } else {
                    if (match_player_stats_l41.time[m] >= 60.0f && vars->active_since[m] == 0) {
                        if (!team_upgrade_event2_matches(moby, m)) go = 1;
                    }
                }
                if (go) {
                    s32 winner = 0;
                    s32 max = 0;
                    s32 tie = 0;

                    for (j = 0; j < 5; j++) {
                        s32 v = tally[m].per_item[j];

                        if (v != 0) {
                            if (max < v) {
                                max = v;
                                winner = j;
                                tie = 0;
                            } else if (v == max) {
                                tie = 1;
                            }
                        }
                    }
                    if (tie == 1) {
                        s32 num = 0;

                        for (j = 0; j < 5; j++) {
                            if (tally[m].per_item[j] == max) {
                                tied[num++] = j;
                            }
                        }
                        winner = tied[rand_below(num)];
                    }
                    if (tally[m].voters == tally[m].votes) {
                        if (match_rules->f28 == 0) {
                            if (!team_upgrade_event3_matches(moby, m) && winner) {
                                team_upgrade_send_player_upgrade(moby, m, tally[m].kind, winner);
                            }
                        } else {
                            if (!team_upgrade_event2_matches(moby, m) && winner) {
                                team_upgrade_send_event2(moby, m, tally[m].kind, winner, online_session_state.time);
                            }
                        }
                    } else if (vars->f4 > 0 && vars->f4 < online_session_state.time - vars->vote_start[m]) {
                        if (winner == 0) {
                            winner = team_upgrade_random_choice(tally[m].kind);
                        }
                        if (match_rules->f28 == 0) {
                            if (!team_upgrade_event3_matches(moby, m) && winner) {
                                team_upgrade_send_player_upgrade(moby, m, tally[m].kind, winner);
                            }
                        } else {
                            if (!team_upgrade_event2_matches(moby, m) && winner) {
                                team_upgrade_send_event2(moby, m, tally[m].kind, winner, online_session_state.time);
                            }
                        }
                    }
                }
            }
        }
        if ((s8)match_rules->f28 != 0) {
            s32 *h;

            for (i = 0, h = vars->active_since; i < 2; i++, h++) {
                f32 full_meter = 60.0f;
                s32 unit = 1000;

                if (*h > 0) {
                    if (full_meter <= match_player_stats_l41.time[i]) {
                        s32 elapsed = online_session_state.time - *h;
                        s32 limit = match_rules->f26 * unit;

                        limit = (f32)limit * team_upgrade_get_duration_scale(moby, i);
                        if (limit < elapsed) {
                            s32 kind = 0;
                            s32 item = 0;

                            if (vars->a[i]) { item = vars->a[i]; kind = 1; }
                            if (vars->b[i]) { item = vars->b[i]; kind = 2; }
                            if (vars->c[i]) { item = vars->c[i]; kind = 3; }
                            if (!team_upgrade_event3_matches(moby, i) && item) {
                                team_upgrade_send_player_upgrade(moby, i, kind, item);
                            }
                        }
                    } else {
                        if (!team_upgrade_event2_matches(moby, i)) {
                            team_upgrade_send_event2(moby, i, 0, 0, 0);
                            *h = 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
