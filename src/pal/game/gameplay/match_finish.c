/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* The rules of the running match. */
typedef struct {
    u8 pad0[0xA];
    s8 fA;
    u8 padB[0xE];
    s8 kill_limit;
    s8 f1A; /* score by kills */
    s8 node_point_limit;
    u8 f1C;
    s8 hill_time_limit;
    s8 is_last_one_alive; /* the last one alive wins */
    u8 pad1F[3];
    s8 has_teams; /* teams */
    s8 f23;
    u8 pad24[0xE];
    s8 is_juggernaut;
} Rules;

/* Who takes part in the match. */
typedef struct {
    u8 player_names[10][16];
    u8 padA0[0x5A];
    u8 player_teams[10]; /* team */
    u8 player_slots[10]; /* slot, 0xFF if there is none */
    u8 pad10E[0x66];
    s32 f174[10];
    u8 pad19C[0xD];
    u8 game_mode; /* mode */
    u8 level;     /* level */
} Setup;

typedef struct {
    u8 pad0[0x80];
    s32 f80;
    u8 pad84[0x7C];
    f32 f100;
    f32 f104;
} Totals;

/* The counters of the running match. */
typedef struct {
    s32 time_limit_ms; /* time limit, -1 for none */
    s32 start_time;    /* when it began */
    s32 state;         /* state */
    s32 match_team_count;
    s32 winning_team;
    s32 winning_player;
    u8 pad18[0x48];
    s32 end_reason; /* why it ended */
    s32 end_time;
    u8 pad68[4];
    s32 hero_count;
    u8 pad70[0x38];
    s16 weapon_kills[10][9];
    s16 weapon_deaths[10][9];
    u8 pad210[0x1B8];
    s16 f3C8[40];
    s16 kills[10];
    s16 deaths[10];
    s16 f440[10];
    s16 f454[10];
    s16 f468[10];
    s16 f47C[10];
    u8 f490[10];
    u8 f49A[10];
    u8 f4A4[10];
    u8 f4AE[10];
    u8 f4B8[10];
    u8 f4C2[10];
    f32 shown_hill_time[10];
    f32 hill_time[10];
    f32 juggernaut_time[10];
    s16 f544[10];
    s16 f558[10];
    u8 pad56C[0x14];
    s16 node_points[10];
    u8 pad594[0x5C];
    u8 f5F0[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
    u8 pad656[2];
    Totals *node_table;
    s32 f65C;
} Counts;

typedef struct {
    s32 member_slots[20];
    s32 member_count;
    u8 pad54[0xC];
    s32 node_points;
} Team;

/* What the result screens show. */
typedef struct {
    s32 f0;
    s32 level;
    s32 game_mode;
    s32 fC;
    s32 duration_ms;
    s32 end_reason;
    s32 has_teams;
    s32 winning_team;   /* the winning team, or -1 */
    s32 winning_player; /* the winning player, or -1 */
    s32 f24;
    Team team_rosters[10];
    u8 player_names[10][16];
    s32 f4B0[10];
    s32 f4D8[10];
    s32 f500[10];
    s16 weapon_kills[10][9];
    s16 weapon_deaths[10][9];
    s16 f690[10];
    s16 kills[10];
    s16 deaths[10];
    s16 f6CC[10];
    s16 f6E0[10];
    s16 f6F4[10];
    s16 f708[10];
    u8 f71C[10];
    u8 f726[10];
    u8 f730[10];
    u8 f73A[10];
    u8 f744[10];
    u8 f74E[10];
    f32 hill_times[10];
    f32 juggernaut_times[10];
    f32 f7A8;
    f32 f7AC;
    u8 pad7B0[0x10];
    s32 scores[10];
    u8 pad7E8[0x28];
    s32 f810[10];
    s32 f838[10];
    s16 f860[10];
    s16 f874[10];
} Results;

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
} Pad;

typedef struct {
    s32 f0;
    s32 f4;
} Holder;

typedef struct {
    u8 pad0[0x41E];
    s16 explode_timer;
    u8 pad420[0x21AC];
    s32 state; /* state */
    u8 pad25D0[0x9D];
    u8 is_local;
    u8 pad266E[0x7B2];
    f32 health; /* health */
    u8 pad2E24[0xCC];
    s32 moby;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 player_index; /* slot */
    s32 team;         /* team */
    u8 pad2F18[0x10];
    Holder *net_player;
} Player;

/* The slots that computer players took over. */
typedef struct {
    u8 pad0[0x218];
    s32 time_ms;
    u8 pad21C[0x5E7];
    u8 bot_names[10][16];
    u8 bot_teams[10];
    u8 pad8AD[3];
    s32 f8B0[10];
} Session;

extern Results match_results;
extern Counts match_stats;
extern Session online_session_state_pal;
extern Player *hero_list[];
extern Setup *D_0021E070__pal;
extern Rules *match_rules;
extern s32 D_00221320;

extern void libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern void rumble_clear_hero_slots(Pad *);
extern void rumble_stop_hero(s32, Pad *);
extern void callback_list_append_pal(void *, void (*)(), s32);
extern void message_reset(void);
extern void message_stop_playback(void);
extern void pad_update(Pad *);
extern Player *local_hero_get_pal(s32);
extern s32 func_00513820(Player *);
extern s32 hero_vehicle_is_wrecked(Player *);
extern void match_result_banner_draw();
extern s32 match_get_player_score(s32);
extern void func_00548100(void);

static inline s32 is_known(u32 mode) {
    return mode == 1 || mode == 2 || mode == 3;
}

/* Whether a player holds something. */
typedef struct {
    u8 on;
} Holds;

static inline u8 is_set(s32 value) {
    s32 on = value != 0;

    return (u8)on;
}

/* Adds a player to a team's list. */
static __inline__ void add_member(Results *results, s32 team, s32 slot) {
    results->team_rosters[team].member_slots[results->team_rosters[team].member_count] = slot;
    results->team_rosters[team].member_count++;
}

/* Ends the match for the given reason: fills the table of the result screens from the counters of the match, works
 * out the winning team or player by the rules in force, and hands the players who lost 150 frames of waiting. */
void match_finish(s32 reason, s32 end_time) {
    const void *cell;
    s32 ta;
    s32 ma;
    s32 mb;
    s32 i;
    s32 j;
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 k4;
    s32 k5;
    s32 k6;
    s32 m;
    s32 t;
    u32 mode;
    Player *player;
    Player *last;

    match_stats.state = 2;
    match_stats.end_time = end_time;
    match_stats.end_reason = reason;
    func_00548100();
    libc_memset(&match_results, 0, sizeof(match_results));
    match_results.f0 = 5;
    match_results.game_mode = D_0021E070__pal->game_mode;
    match_results.level = D_0021E070__pal->level;
    match_results.has_teams = match_rules->has_teams;
    if (D_0021E070__pal->game_mode == 0) {
        match_results.fC = match_rules->f23 != 0 || match_rules->fA != 0;
    }
    match_results.end_reason = reason;
    mode = D_0021E070__pal->game_mode;
    if (match_stats.node_table->f80 == 0) {
        match_results.f7A8 = match_stats.node_table->f100;
        match_results.f7AC = match_stats.node_table->f104;
    } else {
        match_results.f7AC = match_stats.node_table->f100;
        match_results.f7A8 = match_stats.node_table->f104;
    }
    if (match_stats.f65C != 0) {
        match_results.f24 = match_rules->f1A;
    }
    for (i = 0; i < 10; i++) {
        if (D_0021E070__pal != 0 && is_set(D_0021E070__pal->player_names[i][0])) {
            match_results.f810[i] = D_0021E070__pal->f174[i];
            libc_strcpy(match_results.player_names[i], D_0021E070__pal->player_names[i]);
        } else {
            match_results.f810[i] = -1;
            match_results.player_names[i][0] = 0;
        }
        if (is_set(match_results.has_teams) && is_known(mode) && hero_list[i] == 0 &&
            is_set(online_session_state_pal.bot_names[i][0])) {
            u32 team;

            match_results.f810[i] = online_session_state_pal.f8B0[i];
            libc_strcpy(match_results.player_names[i], online_session_state_pal.bot_names[i]);
            /* FAKEMATCH: cell is one variable for this place and for the winner's team below. Set in two blocks, it gets its register from
             * global-alloc; with a pointer of its own local-alloc gives it $v0 before the team, which the disc has in $v0. */
            cell = &online_session_state_pal.bot_teams[i];
            team = *(const u8 *)cell;
            match_results.f500[i] = team;
            add_member(&match_results, team, i);
            match_results.f4D8[i] = 1;
        }
        match_results.f4B0[i] = 0;
        player = hero_list[i];
        if (player != 0) {
            if (is_set(player->is_local)) {
                match_results.f4B0[i] = 1;
                if (player->f2F00 != 0) {
                    rumble_stop_hero(0, player->f2F00);
                    player->f2F00->f188 = 0;
                    player->f2F00->f189 = 0;
                    pad_update(player->f2F00);
                }
                rumble_clear_hero_slots(player->f2F00);
            }
            match_results.f500[i] = func_00513820(hero_list[i]);
            match_results.team_rosters[hero_list[i]->team].member_slots[match_results.team_rosters[hero_list[i]->team].member_count] = i;
            match_results.team_rosters[hero_list[i]->team].member_count++;
        } else if (is_set((u8)match_rules->is_juggernaut)) {
            match_results.f500[i] = i;
        }
        for (j = 0; j < 9; j++) {
            match_results.weapon_kills[i][j] = match_stats.weapon_kills[i][j];
            match_results.weapon_deaths[i][j] = match_stats.weapon_deaths[i][j];
        }
        match_results.f690[i] = match_stats.f3C8[i];
        match_results.kills[i] = match_stats.kills[i];
        match_results.deaths[i] = match_stats.deaths[i];
        match_results.f6CC[i] = match_stats.f440[i];
        match_results.f6E0[i] = match_stats.f454[i];
        match_results.f6F4[i] = match_stats.f468[i];
        match_results.f708[i] = match_stats.f47C[i];
        match_results.f71C[i] = match_stats.f490[i];
        match_results.f726[i] = match_stats.f49A[i];
        match_results.f730[i] = match_stats.f4A4[i];
        match_results.f73A[i] = match_stats.f4AE[i];
        match_results.f744[i] = match_stats.f4B8[i];
        match_results.f74E[i] = match_stats.f4C2[i];
        match_results.hill_times[i] = match_stats.shown_hill_time[i];
        match_results.juggernaut_times[i] = match_stats.juggernaut_time[i];
        match_results.f838[i] = match_stats.f64C[i];
        match_results.f860[i] = match_stats.f544[i];
        match_results.f874[i] = match_stats.f558[i];
        if (i < 10) {
            match_results.team_rosters[i].node_points = match_stats.node_points[i];
        }
    }
    match_results.duration_ms = online_session_state_pal.time_ms - match_stats.start_time;
    if (match_stats.time_limit_ms != -1) {
        match_results.duration_ms = match_stats.time_limit_ms < match_results.duration_ms ? match_stats.time_limit_ms : match_results.duration_ms;
    }
    for (k0 = 0; k0 < 10; k0++) {
        match_results.scores[k0] = match_get_player_score(k0);
        if (match_results.game_mode == 4 && hero_list[k0] != 0) {
            match_results.f500[k0] = func_00513820(hero_list[k0]);
        }
    }
    switch (reason) {
    case 1:
    case 10:
        match_results.winning_team = -1;
        match_results.winning_player = -1;
        if (match_rules->kill_limit != 0 || match_rules->is_last_one_alive != 0 || mode == 2 || mode == 4) {
            if (match_rules->is_last_one_alive != 0) {
                s32 best = -1;
                s32 tie = 0;
                s32 alive = 0;

                for (k1 = 0; k1 < 10; k1++) {
                    s32 slot = D_0021E070__pal->player_slots[k1];

                    if (slot != 0xFF && hero_list[k1] != 0) {
                        Holds held;

                        held.on = 0;
                        if (hero_list[k1]->state != 0x9B && hero_list[k1]->net_player != 0) {
                            held.on = hero_list[k1]->net_player->f4 != 0;
                        }
                        if (held.on) {
                            alive++;
                            if (hero_list[k1]->health > 0.0f && !(hero_list[k1]->health <= 0.0f) &&
                                hero_list[k1]->state != 0x39 &&
                                hero_list[k1]->state != 0x68 &&
                                hero_list[k1]->state != 0x6A &&
                                hero_list[k1]->state != 0x76 &&
                                hero_list[k1]->state != 0x7A &&
                                hero_list[k1]->state != 0x7B &&
                                hero_list[k1]->state != 0x7E &&
                                hero_list[k1]->state != 0x7F &&
                                hero_list[k1]->state != 0x94 &&
                                hero_list[k1]->state != 0x99 &&
                                hero_vehicle_is_wrecked(hero_list[k1]) == 0) {
                                if (best != -1) {
                                    best = -1;
                                    tie = 1;
                                    break;
                                }
                                best = k1;
                                tie = 0;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    match_results.winning_player = best;
                } else {
                    match_results.winning_player = -1;
                    if (match_stats.hero_count >= 2 && alive < 2) {
                        match_stats.end_reason = 1;
                    } else {
                        match_stats.end_reason = 8;
                    }
                }
            } else if (match_rules->has_teams != 0 && match_rules->is_juggernaut == 0) {
                s32 best = -1;
                s32 best1 = -1000;
                s32 best2 = -1000;
                s32 tie = 0;

                for (ta = 0; ta < 10; ta++) {
                    s32 sum1 = 0;
                    s32 sum2 = 0;

                    for (ma = 0; ma < 10; ma++) {
                        if ((D_0021E070__pal->player_slots[ma] != 0xFF && D_0021E070__pal->player_teams[ma] == ta) ||
                            (online_session_state_pal.bot_names[ma][0] != 0 && online_session_state_pal.bot_teams[ma] == ta)) {
                            sum1 += match_results.kills[ma] - match_results.f6CC[ma];
                            sum2 += match_results.deaths[ma];
                        }
                    }
                    if (best1 < sum1 || (sum1 == best1 && sum2 < best2)) {
                        best1 = sum1;
                        best2 = sum2;
                        best = ta;
                        tie = 0;
                    } else if (sum1 == best1 && sum2 == best2) {
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.winning_team = best;
                } else {
                    match_results.winning_team = -1;
                    match_stats.end_reason = 2;
                }
            } else {
                s32 best = -1;
                s32 best1 = -1000;
                s32 tie = 0;

                for (m = 0; m < 10; m++) {
                    if (D_0021E070__pal->player_slots[m] != 0xFF) {
                        s32 score = match_results.kills[m] - match_results.f6CC[m];

                        if (best1 < score) {
                            best1 = score;
                            best = m;
                            tie = 0;
                        } else if (score == best1) {
                            if (match_results.deaths[m] < match_results.deaths[best]) {
                                best1 = score;
                                best = m;
                                tie = 0;
                            } else if (match_results.deaths[m] == match_results.deaths[best]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    if (match_rules->is_juggernaut == 0) {
                        match_results.winning_team = *(const s32 *)(cell = &match_results.f500[best]);
                    }
                    match_results.winning_player = best;
                } else {
                    match_results.winning_team = -1;
                    match_results.winning_player = -1;
                    match_stats.end_reason = 2;
                }
            }
        } else if (match_rules->f1A != 0 || mode == 1) {
            s32 most = 0;
            s32 best = -1;
            s32 tie = 0;

            for (k2 = 0; k2 < 10; k2++) {
                if (most < match_stats.f64C[k2]) {
                    most = match_stats.f64C[k2];
                    best = k2;
                    tie = 0;
                } else if (match_stats.f64C[k2] == most) {
                    best = -1;
                    tie = 1;
                }
            }
            if (tie == 0) {
                match_results.winning_team = best;
            } else {
                match_results.winning_team = -1;
                match_stats.end_reason = 5;
            }
        } else if (match_rules->node_point_limit != 0 || match_rules->f1C != 0 || mode == 0) {
            if (match_rules->f1C != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k3 = 0; k3 < match_stats.match_team_count; k3++) {
                    if (most < match_stats.f5F0[k3]) {
                        most = match_stats.f5F0[k3];
                        best = k3;
                        tie = 0;
                    } else if (match_stats.f5F0[k3] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.winning_team = best;
                } else {
                    match_results.winning_team = -1;
                    match_stats.end_reason = 6;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k4 = 0; k4 < match_stats.match_team_count; k4++) {
                    if (most < match_stats.node_points[k4]) {
                        most = match_stats.node_points[k4];
                        best = k4;
                        tie = 0;
                    } else if (match_stats.node_points[k4] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.winning_team = best;
                } else {
                    match_results.winning_team = -1;
                    match_stats.end_reason = 4;
                }
            }
        } else if (match_rules->hill_time_limit != 0 || mode == 3) {
            if (match_rules->has_teams != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (t = 0; t < 10; t++) {
                    s32 sum = 0;

                    for (mb = 0; mb < 10; mb++) {
                        if ((D_0021E070__pal->player_slots[mb] != 0xFF && D_0021E070__pal->player_teams[mb] == t) ||
                            (online_session_state_pal.bot_names[mb][0] != 0 && online_session_state_pal.bot_teams[mb] == t)) {
                            sum += (s32)match_stats.hill_time[mb];
                        }
                    }
                    if (most < sum) {
                        most = sum;
                        best = t;
                        tie = 0;
                    } else if (sum == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.winning_team = best;
                } else {
                    match_results.winning_team = -1;
                    match_stats.end_reason = 7;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k5 = 0; k5 < 10; k5++) {
                    if (D_0021E070__pal->player_slots[k5] != 0xFF && hero_list[k5] != 0) {
                        s32 score = match_stats.hill_time[k5];

                        if (most < score) {
                            most = score;
                            best = k5;
                            tie = 0;
                        } else if (score == most) {
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                if (tie == 0) {
                    match_results.winning_player = best;
                } else {
                    match_results.winning_player = -1;
                    match_stats.end_reason = 7;
                }
            }
        }
        match_results.end_reason = match_stats.end_reason;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        do {
            match_results.winning_team = match_stats.winning_team;
            match_results.winning_player = match_stats.winning_player;
        } while (0);
        break;
    }
    callback_list_append_pal(&D_00221320, match_result_banner_draw, local_hero_get_pal(0)->moby);
    for (k6 = 0, last = hero_list[0]; k6 < 10; k6++, last = hero_list[k6]) {
        if (last != 0) {
            if (match_results.winning_player != -1) {
                if (last->player_index != match_results.winning_player) {
                    last->explode_timer = 150;
                }
            } else if (match_results.winning_team != -1 && last->team != match_results.winning_team) {
                last->explode_timer = 150;
            }
        }
    }
    message_stop_playback();
    message_reset();
}
