#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
} Pad;

typedef struct {
    s32 f0;
    u32 f4;
} Link;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xCC];
    void *moby;
    u8 pad2EF4[0xC];
    Pad *pad;
    u8 pad2F04[0x10];
    s32 team;
    u8 pad2F18[0x10];
    Link *net_player;
} Player;

/* A line of the list of the last kills. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 frames_left;
    s32 delay_frames;
} Line;

/* What everybody has done in the match. */
typedef struct {
    s32 time_limit_ms;
    s32 start_time;
    s32 state;
    s32 match_team_count;
    s32 winning_team;
    s32 winning_player;
    s32 f18;
    s32 kill_feed_count;
    Line kill_feed_lines[3];
    u8 pad5C[8];
    s32 end_time;
    s32 f68;
    s32 hero_count;
    s32 present_team_count;
    u8 pad74[0x3A4];
    s16 kills[10];
    s16 deaths[10];
    s16 f440[10];
    u8 pad454[0x78];
    f32 shown_hill_time[10];
    f32 hill_time[10];
    u8 pad51C[0x64];
    s16 node_points[10];
    u8 pad594[0x5C];
    u8 f5F0[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
} Match;

typedef struct {
    u8 name_start;
    u8 pad1[15];
} Seat;

typedef struct {
    u8 pad0[0x194];
    u8 f194;
    u8 pad195[0x83];
    s32 time_ms;
    u8 pad21C[0x34];
    u8 f250;
    u8 pad251[7];
    s32 f258;
    u8 pad25C[0x79];
    u8 f2D5;
    u8 pad2D6[0x52D];
    Seat bot_names[10];
    u8 bot_teams[10];
    u8 pad8AD[0xD57];
    s16 f1604;
} Game;

typedef struct {
    u8 pad0[0xFA];
    u8 player_teams[10];
    u8 player_slots[10];
    u8 pad10E[0x9B];
    u8 game_mode;
} Setup;

typedef struct {
    u8 pad0[0xA];
    u8 fA;
    u8 padB[0xE];
    u8 kill_limit;
    u8 f1A;
    u8 node_point_limit;
    u8 f1C;
    u8 hill_time_limit;
    s8 is_last_one_alive;
    u8 pad1F[3];
    u8 has_teams;
    u8 f23;
    s8 f24;
    u8 pad25[0xD];
    u8 is_juggernaut;
} Rules;

typedef struct {
    u8 v;
} Flag;

typedef struct {
    char f0[0x30];
} Text;

extern s32 *hero_count_ptr;
extern s32 saved_local_player_count;
extern s32 frontend_return_screen;
extern Setup *match_setup;
extern Rules *match_rules;
extern s32 level_change_pending;
extern s32 split_screen_mode;
extern s32 is_online_game;
extern s32 match_message_count;
extern s32 D_00221220;
extern Player *hero_list[];
extern Match match_stats;
extern Game online_session_state;
extern Text match_message_lines[];
extern s32 match_message_frames[];

u8 match_end_forced = 0;

extern void libc_strcpy(void *, void *);
extern void rumble_clear_hero_slots(Pad *);
extern void rumble_stop_hero(s32, Pad *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void fill_words(void *, s32, s32);
extern void level_change_request(s32, s32, s32);
extern void player_options_apply_to_controllers(void);
extern s32 message_request_once(s16, s16, s32);
extern void pad_update(Pad *);
extern Player *local_hero_get(s32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 match_get_team_count(void);
extern void match_send_state(s32);
extern void kill_feed_draw(void *);
extern void match_result_banner_draw(void *);
extern void match_messages_draw(void *);
extern void juggernaut_update(void);
extern void net_update_idle_timeout(void);
extern void match_count_players(void);
extern void match_host_end(s32);
extern void match_check_ranked_eligibility(void);
extern void match_update_node_score(void);
extern void match_update_hill_time(void);
extern void func_005471B0(void);
extern void match_hud_init(void);
extern void match_hud_update(void);

/* Tells whether a player is in a state in which he takes no part, alive or not. */
#define IS_OUT(player)                                                                                   \
    ((player)->health <= 0.0f || (player)->state == 0x39 || (player)->state == 0x68 ||                    \
     (player)->state == 0x6A || (player)->state == 0x76 || (player)->state == 0x7A ||                    \
     (player)->state == 0x7B || (player)->state == 0x7E || (player)->state == 0x7F ||                    \
     (player)->state == 0x94 || (player)->state == 0x99 || func_0053F550(player))

/* Tells whether somebody plays a player. */
static inline u8 is_present(Player *player) {
    s32 gone = 0x9B;
    Flag present;

    present.v = 0;
    if (player->state != gone && player->net_player != NULL) {
        present.v = player->net_player->f4 != 0;
    }
    return present.v;
}

/* A switch of the rules. */
static inline s32 is_on(s8 value) {
    return value;
}

/* Lets go of the pads of all local players. */
static inline void release_pads(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        Player *player = local_hero_get(i);

        if (player != NULL) {
            if (player->pad != NULL) {
                rumble_stop_hero(0, player->pad);
                player->pad->f188 = 0;
                player->pad->f189 = 0;
                pad_update(player->pad);
            }
            rumble_clear_hero_slots(player->pad);
        }
    }
}

/* Draws the list of the last kills and lets its lines grow old. */
static inline void update_lines(void) {
    if (match_stats.kill_feed_count != 0 && match_setup != NULL) {
        s32 i;

        callback_list_append(&D_00221220, kill_feed_draw, NULL);
        for (i = 0; i < 3; i++) {
            if (match_stats.kill_feed_lines[i].delay_frames != 0) {
                match_stats.kill_feed_lines[i].delay_frames--;
            } else if (match_stats.kill_feed_lines[i].frames_left != 0) {
                if (--match_stats.kill_feed_lines[i].frames_left == 0) {
                    match_stats.kill_feed_count--;
                }
            }
        }
    }
}

/* Updates the match: the messages, the time, and every rule by which somebody can win it. */
void match_update(void) {
    if (match_stats.end_time != 0) {
        s32 i;

        for (i = 0; i < *hero_count_ptr; i++) {
            Player *player = local_hero_get(i);

            if (player != NULL) {
                if (player->pad != NULL) {
                    rumble_stop_hero(0, player->pad);
                    player->pad->f188 = 0;
                    player->pad->f189 = 0;
                    pad_update(player->pad);
                }
                rumble_clear_hero_slots(player->pad);
            }
            /* FAKEMATCH: a statement that does nothing. Its loop note stands in front of the end label of the loop, so the
             * compiler aligns that label to 8 bytes, as on the disc. */
            do { } while (0);
        }
        callback_list_append(&D_00221220, match_result_banner_draw, local_hero_get(0)->moby);
        update_lines();
        match_update_hill_time();
        match_hud_update();
        if (online_session_state.time_ms - match_stats.end_time < 5000) {
            return;
        }
        if (level_change_pending != 0) {
            return;
        }
        if (online_session_state.f2D5 != 0) {
            if (online_session_state.f258 != 0) {
                frontend_return_screen = 1;
            } else {
                frontend_return_screen = 4;
            }
        } else {
            frontend_return_screen = 5;
        }
        player_options_apply_to_controllers();
        split_screen_mode = 0;
        release_pads();
        saved_local_player_count = *hero_count_ptr;
         *hero_count_ptr = 1;
        level_change_request(0, 1, -1);
        return;
    }
    if (match_message_count != 0) {
        s32 i;

        for (i = 0; i < match_message_count; i++) {
            if (--match_message_frames[i] == 0) {
                match_message_count--;
                if (i < match_message_count) {
                    match_message_frames[i] = match_message_frames[match_message_count];
                    libc_strcpy(&match_message_lines[i], &match_message_lines[match_message_count]);
                }
            }
        }
        callback_list_append(&D_00221220, match_messages_draw, NULL);
    }
    match_stats.match_team_count = match_get_team_count();
    if (is_on(match_rules->fA)) {
        match_stats.f68 = match_stats.match_team_count;
    }
    if (match_stats.hero_count == 0 || match_stats.present_team_count == 0) {
        match_count_players();
        match_hud_init();
    }
    if (match_setup != NULL) {
        switch (match_setup->game_mode) {
            case 0:
            if (match_rules->fA == 0 && match_rules->f23 == 0) {
                message_request_once(0x2F58, 0x639, 2);
            }
            break;
            case 1:
            message_request_once(0x2F73, 0x654, 2);
            break;
            case 2:
            message_request_once(0x2F77, 0x658, 2);
            break;
            case 3:
            message_request_once(0x2F6B, 0x64C, 2);
            break;
            case 4:
            message_request_once(0x2F6D, 0x64E, 2);
            break;
        }
    }
    if (match_stats.start_time == -1) {
        match_stats.start_time = online_session_state.time_ms;
        match_stats.state = 1;
        if (online_session_state.f250) {
            match_send_state(-1);
        }
    }
    if (is_online_game == 1 && online_session_state.time_ms - match_stats.start_time > 1000) {
        if (match_rules->is_juggernaut) {
            juggernaut_update();
        }
        net_update_idle_timeout();
    }
    if (match_end_forced || (match_stats.time_limit_ms != -1 && online_session_state.time_ms - match_stats.start_time >= match_stats.time_limit_ms)) {
        match_host_end(1);
    }
    {
        s32 time = online_session_state.time_ms - match_stats.start_time;

        if (online_session_state.f194 == 0 && time > 0 && time > online_session_state.f1604 * 1000) {
            match_check_ranked_eligibility();
        }
    }
    if (online_session_state.f250 && match_stats.end_time == 0) {
        if (online_session_state.f258 == 0 && online_session_state.time_ms > 30000) {
            if (is_on(match_rules->has_teams)) {
                if (match_stats.present_team_count >= 2) {
                    s32 counts[10];
                    s32 teams = 0;
                    s32 last = -1;
                    s32 i;

                    fill_words(counts, 0, sizeof(counts));
                    for (i = 0; i < 10; i++) {
                        if (match_setup->player_slots[i] != 0xFF && hero_list[i] != NULL && is_present(hero_list[i])) {
                            s32 team = hero_list[i]->team;

                            if ((u32)team < 10) {
                                if (counts[team] == 0) {
                                    last = team;
                                    teams++;
                                }
                                counts[team]++;
                            }
                        }
                    }
                    if (teams == 1 && last != -1) {
                        match_stats.winning_team = last;
                        match_host_end(9);
                    }
                }
            } else if (match_stats.hero_count >= 2) {
                s32 players = 0;
                s32 last = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (match_setup->player_slots[i] != 0xFF && hero_list[i] != NULL && is_present(hero_list[i])) {
                        players++;
                        last = i;
                    }
                }
                if (players == 1 && last != -1) {
                    match_stats.winning_player = last;
                    match_host_end(9);
                }
            }
        }
        {
            s32 tie = 0;
            s32 best = -1;
            s32 limit = match_rules->node_point_limit * 10;
            if (limit > 0) {
                s32 i;

                for (i = 0; i < match_stats.match_team_count; i++) {
                    if (match_stats.node_points[i] >= limit) {
                        if (best == -1 && tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                if (best != -1 || tie == 1) {
                    match_stats.winning_team = best;
                    match_host_end(4);
                }
            }
        }
        if (match_rules->f1A) {
            s32 tie = 0;
            s32 best = -1;
            s32 i;

            for (i = 0; i < 10; i++) {
                if (match_stats.f64C[i] >= (u32)is_on(match_rules->f1A)) {
                    if (best == -1) {
                        if (tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    } else {
                        best = -1;
                        tie = 1;
                    }
                }
            }
            if (best != -1 || tie == 1) {
                match_stats.winning_team = best;
                match_host_end(5);
            }
        }
        if (match_rules->f1C) {
            s32 best = -1;
            s32 tie = 0;
            s32 i;

            for (i = 0; i < match_stats.match_team_count; i++) {
                s32 most = match_stats.f68;

                if (!(most & 1)) {
                    most--;
                    most = most > -1 ? most : 0;
                }
                if (match_stats.f5F0[i] > most / 2) {
                    if (best == -1 && tie == 0) {
                        best = i;
                    } else {
                        best = -1;
                        tie = 1;
                    }
                }
            }
            if (best != -1 || tie == 1) {
                match_stats.winning_team = best;
                match_host_end(6);
            }
        }
        if (match_rules->kill_limit) {
            s32 teams = is_on(match_rules->has_teams);
            s32 tie = 0;
            s32 team = -1;
            s32 best = -1;
            s32 sum;
            s32 i;

            i = 0;
            /* FAKEMATCH: a test that leaves no code, as the one below: it ends the block of i = 0, so that gcse
             * puts the load of `match_setup` behind it. */
            if (teams) {
                sum = match_rules->f1A;
            }
            /* The disc reads f22 again on every pass and moves nothing out of this loop: a goto loop, which loop.c
             * does not see. The do-while gives its references their weight when registers are given out. */
            do {
next:
                if (teams && !is_on(match_rules->is_juggernaut)) {
                    s32 j;

                    /* The do-while gives sum one reference more when registers are given out. */
                    do {
                        sum = 0;
                    } while (0);
                    /* FAKEMATCH: a test that leaves no code: flow drops the dead load, jump2 the branch. While insns
                     * are scheduled it ends the block of sum = 0, which so stays in front of the addresses that
                     * loop.c moves out of the loop. */
                    if (match_rules != NULL) {
                        teams = match_setup->game_mode;
                    }

                    for (j = 0; j < 10; j++) {
                        if ((match_setup->player_slots[j] != 0xFF && match_setup->player_teams[j] == i) ||
                            (online_session_state.bot_names[j].name_start && online_session_state.bot_teams[j] == i)) {
                            sum += match_stats.kills[j] - match_stats.f440[j];
                        }
                    }
                    if (sum >= (s8)match_rules->kill_limit) {
                        if (team == -1 && tie == 0) {
                            team = i;
                        } else {
                            team = -1;
                            tie = 1;
                        }
                    }
                } else if (match_setup->player_slots[i] != 0xFF) {
                    Player *player = hero_list[i];

                    if (player != NULL && match_stats.kills[i] - match_stats.f440[i] >= (s8)match_rules->kill_limit) {
                        if (best == -1 && tie == 0) {
                            if (!is_on(match_rules->is_juggernaut)) {
                                team = player->team;
                            }
                            best = i;
                        } else {
                            team = -1;
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                i++;
            } while (0);
            if (i < 10) {
                teams = is_on(match_rules->has_teams);
                goto next;
            }

            if (team != -1 || best != -1 || tie == 1) {
                match_stats.winning_team = team;
                match_stats.winning_player = best;
                match_host_end(2);
            }
        }
        if (match_rules->hill_time_limit) {
            f32 limit = match_rules->hill_time_limit * 30.0f;

            if (is_on(match_rules->has_teams)) {
                s32 tie = 0;
                s32 best = -1;
                s32 other_tie = 0;
                s32 other = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    f32 first = 0.0f;
                    f32 second = 0.0f;
                    s32 j;

                    for (j = 0; j < 10; j++) {
                        if ((match_setup->player_slots[j] != 0xFF && match_setup->player_teams[j] == i) ||
                            (online_session_state.bot_names[j].name_start && online_session_state.bot_teams[j] == i)) {
                            first += match_stats.shown_hill_time[j];
                            second += match_stats.hill_time[j];
                        }
                    }
                    if (first >= limit) {
                        if (best == -1 && tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    }
                    if (second >= limit) {
                        if (other == -1 && other_tie == 0) {
                            other = i;
                        } else {
                            other = -1;
                            other_tie = 1;
                        }
                    }
                }
                if ((best != -1 && other_tie == 0) || tie == 1) {
                    match_stats.winning_team = best;
                    match_host_end(7);
                }
            } else {
                s32 tie = 0;
                s32 team = -1;
                s32 best = -1;
                s32 other_tie = 0;
                s32 other = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (match_setup->player_slots[i] != 0xFF && hero_list[i] != NULL) {
                        if (match_stats.shown_hill_time[i] >= limit) {
                            if (best == -1 && tie == 0) {
                                team = hero_list[i]->team;
                                best = i;
                            } else {
                                team = -1;
                                best = -1;
                                tie = 1;
                            }
                        }
                        if (match_stats.hill_time[i] >= limit) {
                            if (other == -1 && other_tie == 0) {
                                other = i;
                            } else {
                                other = -1;
                                other_tie = 1;
                            }
                        }
                    }
                }
                if ((best != -1 && other_tie == 0) || tie == 1) {
                    match_stats.winning_team = team;
                    match_stats.winning_player = best;
                    match_host_end(7);
                }
            }
        }
        if (match_rules->is_last_one_alive || match_rules->f24 < 0) {
            s32 team = -1;
            s32 last = -1;
            s32 alive = 0;
            s32 total = 0;
            s32 teams = 0;
            s32 i;

            for (i = 0; i < 10; i++) {
                s32 nobody = 0xFF;

                if (match_setup->player_slots[i] != nobody && hero_list[i] != NULL && is_present(hero_list[i])) {
                    Player *player = hero_list[i];
                    total++;
                    if (player->health > 0.0f && !IS_OUT(player)) {
                        last = i;
                        alive++;
                        if (team == -1) {
                            teams++;
                            team = hero_list[i]->team;
                        } else if (team != hero_list[i]->team) {
                            teams++;
                        } else {
                            last = -1;
                        }
                    }
                }
            }
            if (is_on(match_rules->has_teams) && teams < 2) {
                if ((match_stats.present_team_count >= 2 || teams == 0) && (match_stats.hero_count < 2 || total >= 2)) {
                    match_stats.winning_team = team;
                    match_host_end(8);
                }
            } else if (!match_rules->has_teams && alive < 2) {
                if ((match_stats.hero_count >= 2 || alive == 0) && (match_stats.hero_count < 2 || total >= 2)) {
                    match_stats.winning_player = last;
                    match_host_end(8);
                }
            }
        }
    }
    update_lines();
    match_hud_update();
    match_update_node_score();
    match_update_hill_time();
    func_005471B0();
}
