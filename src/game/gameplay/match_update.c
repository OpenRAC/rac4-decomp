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
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
    u8 pad2E24[0xCC];
    void *f2EF0;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0x10];
    s32 f2F14;
    u8 pad2F18[0x10];
    Link *f2F28;
} Player;

/* A line of the list of the last kills. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Line;

/* What everybody has done in the match. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    Line f20[3];
    u8 pad5C[8];
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    u8 pad74[0x3A4];
    s16 f418[10];
    s16 f42C[10];
    s16 f440[10];
    u8 pad454[0x78];
    f32 f4CC[10];
    f32 f4F4[10];
    u8 pad51C[0x64];
    s16 f580[10];
    u8 pad594[0x5C];
    u8 f5F0[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
} Match;

typedef struct {
    u8 f0;
    u8 pad1[15];
} Seat;

typedef struct {
    u8 pad0[0x194];
    u8 f194;
    u8 pad195[0x83];
    s32 f218;
    u8 pad21C[0x34];
    u8 f250;
    u8 pad251[7];
    s32 f258;
    u8 pad25C[0x79];
    u8 f2D5;
    u8 pad2D6[0x52D];
    Seat f803[10];
    u8 f8A3[10];
    u8 pad8AD[0xD57];
    s16 f1604;
} Game;

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[10];
    u8 f104[10];
    u8 pad10E[0x9B];
    u8 f1A9;
} Setup;

typedef struct {
    u8 pad0[0xA];
    u8 fA;
    u8 padB[0xE];
    u8 f19;
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 f1D;
    s8 f1E;
    u8 pad1F[3];
    u8 f22;
    u8 f23;
    s8 f24;
    u8 pad25[0xD];
    u8 f32;
} Rules;

typedef struct {
    u8 v;
} Flag;

typedef struct {
    char f0[0x30];
} Text;

extern s32 *hero_count_ptr;
extern s32 D_0021DDAC;
extern s32 D_0021DE80;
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
extern s32 D_00354E78[];

u8 D_00220DF8 = 0;

extern void libc_strcpy(void *, void *);
extern void func_00438CD0(Pad *);
extern void func_00438F58(s32, Pad *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void fill_words(void *, s32, s32);
extern void func_0045CA60(s32, s32, s32);
extern void func_0045CC28(void);
extern s32 message_request_once(s16, s16, s32);
extern void pad_update(Pad *);
extern Player *local_hero_get(s32);
extern s32 func_0053F550(Player *);
extern s32 match_get_team_count(void);
extern void match_send_state(s32);
extern void kill_feed_draw(void *);
extern void match_result_banner_draw(void *);
extern void match_messages_draw(void *);
extern void func_00541B68(void);
extern void func_00541E88(void);
extern void match_count_players(void);
extern void match_host_end(s32);
extern void func_00546A68(void);
extern void func_00546C48(void);
extern void func_00546FA8(void);
extern void func_005471B0(void);
extern void func_00547380(void);
extern void match_hud_update(void);

/* Tells whether a player is in a state in which he takes no part, alive or not. */
#define IS_OUT(player)                                                                                   \
    ((player)->f2E20 <= 0.0f || (player)->f25CC == 0x39 || (player)->f25CC == 0x68 ||                    \
     (player)->f25CC == 0x6A || (player)->f25CC == 0x76 || (player)->f25CC == 0x7A ||                    \
     (player)->f25CC == 0x7B || (player)->f25CC == 0x7E || (player)->f25CC == 0x7F ||                    \
     (player)->f25CC == 0x94 || (player)->f25CC == 0x99 || func_0053F550(player))

/* Tells whether somebody plays a player. */
static inline u8 is_present(Player *player) {
    s32 gone = 0x9B;
    Flag present;

    present.v = 0;
    if (player->f25CC != gone && player->f2F28 != NULL) {
        present.v = player->f2F28->f4 != 0;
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
            if (player->f2F00 != NULL) {
                func_00438F58(0, player->f2F00);
                player->f2F00->f188 = 0;
                player->f2F00->f189 = 0;
                pad_update(player->f2F00);
            }
            func_00438CD0(player->f2F00);
        }
    }
}

/* Draws the list of the last kills and lets its lines grow old. */
static inline void update_lines(void) {
    if (match_stats.f1C != 0 && match_setup != NULL) {
        s32 i;

        callback_list_append(&D_00221220, kill_feed_draw, NULL);
        for (i = 0; i < 3; i++) {
            if (match_stats.f20[i].f10 != 0) {
                match_stats.f20[i].f10--;
            } else if (match_stats.f20[i].fC != 0) {
                if (--match_stats.f20[i].fC == 0) {
                    match_stats.f1C--;
                }
            }
        }
    }
}

/* Updates the match: the messages, the time, and every rule by which somebody can win it. */
void match_update(void) {
    if (match_stats.f64 != 0) {
        s32 i;

        for (i = 0; i < *hero_count_ptr; i++) {
            Player *player = local_hero_get(i);

            if (player != NULL) {
                if (player->f2F00 != NULL) {
                    func_00438F58(0, player->f2F00);
                    player->f2F00->f188 = 0;
                    player->f2F00->f189 = 0;
                    pad_update(player->f2F00);
                }
                func_00438CD0(player->f2F00);
            }
            /* FAKEMATCH: a statement that does nothing. Its loop note stands in front of the end label of the loop, so the
             * compiler aligns that label to 8 bytes, as on the disc. */
            do { } while (0);
        }
        callback_list_append(&D_00221220, match_result_banner_draw, local_hero_get(0)->f2EF0);
        update_lines();
        func_00546FA8();
        match_hud_update();
        if (online_session_state.f218 - match_stats.f64 < 5000) {
            return;
        }
        if (level_change_pending != 0) {
            return;
        }
        if (online_session_state.f2D5 != 0) {
            if (online_session_state.f258 != 0) {
                D_0021DE80 = 1;
            } else {
                D_0021DE80 = 4;
            }
        } else {
            D_0021DE80 = 5;
        }
        func_0045CC28();
        split_screen_mode = 0;
        release_pads();
        D_0021DDAC = *hero_count_ptr;
         *hero_count_ptr = 1;
        func_0045CA60(0, 1, -1);
        return;
    }
    if (match_message_count != 0) {
        s32 i;

        for (i = 0; i < match_message_count; i++) {
            if (--D_00354E78[i] == 0) {
                match_message_count--;
                if (i < match_message_count) {
                    D_00354E78[i] = D_00354E78[match_message_count];
                    libc_strcpy(&match_message_lines[i], &match_message_lines[match_message_count]);
                }
            }
        }
        callback_list_append(&D_00221220, match_messages_draw, NULL);
    }
    match_stats.fC = match_get_team_count();
    if (is_on(match_rules->fA)) {
        match_stats.f68 = match_stats.fC;
    }
    if (match_stats.f6C == 0 || match_stats.f70 == 0) {
        match_count_players();
        func_00547380();
    }
    if (match_setup != NULL) {
        switch (match_setup->f1A9) {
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
    if (match_stats.f4 == -1) {
        match_stats.f4 = online_session_state.f218;
        match_stats.f8 = 1;
        if (online_session_state.f250) {
            match_send_state(-1);
        }
    }
    if (is_online_game == 1 && online_session_state.f218 - match_stats.f4 > 1000) {
        if (match_rules->f32) {
            func_00541B68();
        }
        func_00541E88();
    }
    if (D_00220DF8 || (match_stats.f0 != -1 && online_session_state.f218 - match_stats.f4 >= match_stats.f0)) {
        match_host_end(1);
    }
    {
        s32 time = online_session_state.f218 - match_stats.f4;

        if (online_session_state.f194 == 0 && time > 0 && time > online_session_state.f1604 * 1000) {
            func_00546A68();
        }
    }
    if (online_session_state.f250 && match_stats.f64 == 0) {
        if (online_session_state.f258 == 0 && online_session_state.f218 > 30000) {
            if (is_on(match_rules->f22)) {
                if (match_stats.f70 >= 2) {
                    s32 counts[10];
                    s32 teams = 0;
                    s32 last = -1;
                    s32 i;

                    fill_words(counts, 0, sizeof(counts));
                    for (i = 0; i < 10; i++) {
                        if (match_setup->f104[i] != 0xFF && hero_list[i] != NULL && is_present(hero_list[i])) {
                            s32 team = hero_list[i]->f2F14;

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
                        match_stats.f10 = last;
                        match_host_end(9);
                    }
                }
            } else if (match_stats.f6C >= 2) {
                s32 players = 0;
                s32 last = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (match_setup->f104[i] != 0xFF && hero_list[i] != NULL && is_present(hero_list[i])) {
                        players++;
                        last = i;
                    }
                }
                if (players == 1 && last != -1) {
                    match_stats.f14 = last;
                    match_host_end(9);
                }
            }
        }
        {
            s32 tie = 0;
            s32 best = -1;
            s32 limit = match_rules->f1B * 10;
            if (limit > 0) {
                s32 i;

                for (i = 0; i < match_stats.fC; i++) {
                    if (match_stats.f580[i] >= limit) {
                        if (best == -1 && tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                if (best != -1 || tie == 1) {
                    match_stats.f10 = best;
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
                match_stats.f10 = best;
                match_host_end(5);
            }
        }
        if (match_rules->f1C) {
            s32 best = -1;
            s32 tie = 0;
            s32 i;

            for (i = 0; i < match_stats.fC; i++) {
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
                match_stats.f10 = best;
                match_host_end(6);
            }
        }
        if (match_rules->f19) {
            s32 teams = is_on(match_rules->f22);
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
                if (teams && !is_on(match_rules->f32)) {
                    s32 j;

                    /* The do-while gives sum one reference more when registers are given out. */
                    do {
                        sum = 0;
                    } while (0);
                    /* FAKEMATCH: a test that leaves no code: flow drops the dead load, jump2 the branch. While insns
                     * are scheduled it ends the block of sum = 0, which so stays in front of the addresses that
                     * loop.c moves out of the loop. */
                    if (match_rules != NULL) {
                        teams = match_setup->f1A9;
                    }

                    for (j = 0; j < 10; j++) {
                        if ((match_setup->f104[j] != 0xFF && match_setup->fFA[j] == i) ||
                            (online_session_state.f803[j].f0 && online_session_state.f8A3[j] == i)) {
                            sum += match_stats.f418[j] - match_stats.f440[j];
                        }
                    }
                    if (sum >= (s8)match_rules->f19) {
                        if (team == -1 && tie == 0) {
                            team = i;
                        } else {
                            team = -1;
                            tie = 1;
                        }
                    }
                } else if (match_setup->f104[i] != 0xFF) {
                    Player *player = hero_list[i];

                    if (player != NULL && match_stats.f418[i] - match_stats.f440[i] >= (s8)match_rules->f19) {
                        if (best == -1 && tie == 0) {
                            if (!is_on(match_rules->f32)) {
                                team = player->f2F14;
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
                teams = is_on(match_rules->f22);
                goto next;
            }

            if (team != -1 || best != -1 || tie == 1) {
                match_stats.f10 = team;
                match_stats.f14 = best;
                match_host_end(2);
            }
        }
        if (match_rules->f1D) {
            f32 limit = match_rules->f1D * 30.0f;

            if (is_on(match_rules->f22)) {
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
                        if ((match_setup->f104[j] != 0xFF && match_setup->fFA[j] == i) ||
                            (online_session_state.f803[j].f0 && online_session_state.f8A3[j] == i)) {
                            first += match_stats.f4CC[j];
                            second += match_stats.f4F4[j];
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
                    match_stats.f10 = best;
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
                    if (match_setup->f104[i] != 0xFF && hero_list[i] != NULL) {
                        if (match_stats.f4CC[i] >= limit) {
                            if (best == -1 && tie == 0) {
                                team = hero_list[i]->f2F14;
                                best = i;
                            } else {
                                team = -1;
                                best = -1;
                                tie = 1;
                            }
                        }
                        if (match_stats.f4F4[i] >= limit) {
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
                    match_stats.f10 = team;
                    match_stats.f14 = best;
                    match_host_end(7);
                }
            }
        }
        if (match_rules->f1E || match_rules->f24 < 0) {
            s32 team = -1;
            s32 last = -1;
            s32 alive = 0;
            s32 total = 0;
            s32 teams = 0;
            s32 i;

            for (i = 0; i < 10; i++) {
                s32 nobody = 0xFF;

                if (match_setup->f104[i] != nobody && hero_list[i] != NULL && is_present(hero_list[i])) {
                    Player *player = hero_list[i];
                    total++;
                    if (player->f2E20 > 0.0f && !IS_OUT(player)) {
                        last = i;
                        alive++;
                        if (team == -1) {
                            teams++;
                            team = hero_list[i]->f2F14;
                        } else if (team != hero_list[i]->f2F14) {
                            teams++;
                        } else {
                            last = -1;
                        }
                    }
                }
            }
            if (is_on(match_rules->f22) && teams < 2) {
                if ((match_stats.f70 >= 2 || teams == 0) && (match_stats.f6C < 2 || total >= 2)) {
                    match_stats.f10 = team;
                    match_host_end(8);
                }
            } else if (!match_rules->f22 && alive < 2) {
                if ((match_stats.f6C >= 2 || alive == 0) && (match_stats.f6C < 2 || total >= 2)) {
                    match_stats.f14 = last;
                    match_host_end(8);
                }
            }
        }
    }
    update_lines();
    match_hud_update();
    func_00546C48();
    func_00546FA8();
    func_005471B0();
}
