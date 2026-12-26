/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    s32 color;
    s32 target_color;
    f32 f20;
    f32 f24;
    f32 f28;
    s16 team;
    u8 is_round;
    u8 pad2F;
    s32 cuboid_index;
    s32 f34;
    s16 player_sounds[4];
} HillArea;

typedef struct {
    u8 pad0[0x50];
    HillArea area;
} HillVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    HillVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} HeroRide;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x408 - 0xB0];
    s16 shield_timer;
    u8 pad40A[0x25CC - 0x40A];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x2E20 - 0x266E];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    s32 vehicle;
    u8 pad2EF8[4];
    HeroRide *view_camera;
    u8 pad2F00[0x10];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2FB4 - 0x2F18];
    s32 f2FB4;
    u8 pad2FB8[0x32];
    u8 net_slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    u8 pad0[0x22];
    s8 f22;
    u8 pad23[0xA];
    s8 f2D;
    s8 f2E;
} Rules;

typedef struct {
    u8 pad0[0x218];
    s32 time;
} OnlineSessionState;

typedef struct {
    u8 pad0[0x64];
    s32 f64;
} HillSession;

extern OnlineSessionState online_session_state_pal;
extern s32 *hero_count_ptr;
extern Rules *match_rules;
extern Player *hero_list_full[];
extern HillSession match_player_stats;
extern s32 hill_team_colors[];
extern Player local_heroes[];

extern s32 fill_words(void *, s32, s32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 cuboid_contains_point(void *, s32, void *);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 hero_vehicle_is_wrecked(void *);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern s32 func_L41_00444B68(s16);
extern s32 hill_event2_matches(Moby *, s32);
extern void hill_send_event2(Moby *, s32, s32);
extern s32 hill_event3_matches(Moby *, s32);
extern void hill_send_event3(Moby *, s32, s32);
extern s32 hill_hero_can_update(void *);
extern s64 hill_hold_timer_get_remaining(s32);

/* Whether at most one side is inside: by team, or by player. */
static inline s32 isLone(Rules *rules, s32 total, s32 teams) {
    if (rules->f22 != 0) {
        if (teams < 2) return 1;
        return 0;
    }
    if (total < 2) return 1;
    return 0;
}

typedef struct { u8 f; } Flag;

static inline s32 isRiding(Player *player) {
    Flag riding;

    riding.f = 0;
    if (player->view_camera != 0 && player->view_camera->f27B != 0) {
        riding.f = player->state == 0x31;
    }
    return riding.f;
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* Starts the sound of a slot unless it plays already, and stops the one before it. */
static inline void playSound(Moby *moby, HillVars *vars, Player *player, s64 kind) {
    if (vars->area.player_sounds[player->net_slot] == -1 || func_L41_00444B68(vars->area.player_sounds[player->net_slot]) != (s32)kind) {
        if (vars->area.player_sounds[player->net_slot] != -1) {
            sound_stop_handle(vars->area.player_sounds[player->net_slot]);
        }
        vars->area.player_sounds[player->net_slot] = sound_play_moby_pal(kind, 4, moby);
    }
}

/* Notes that a player has left the area, once. */
static inline void noteAway(Moby *moby, s32 index) {
    if (hill_hold_timer_get_remaining(index) > 0 && hill_event3_matches(moby, index) == 0) {
        hill_send_event3(moby, index, online_session_state_pal.time);
    }
}

/* Counts the players inside the area, plays their sounds and blends the colour of the area from their teams. */
void hill_update_occupants(Moby *moby) {
    s32 counts[10];
    f32 times[10];
    vu0_q offset;
    HillVars *vars = moby->pvars;
    s32 total = 0;
    s32 teams = 0;
    s32 only;
    s32 i;
    s32 index;
    s32 color;
    s32 inside;
    s32 *colors;
    Player *player;
    Player **players;

    fill_words(counts, 0, sizeof(counts));
    fill_words(times, 0, sizeof(times));
    for (player = hero_list_full[0], i = 0; i < 10; i++, player = hero_list_full[i]) {
        if (player != 0 && !(player->health <= 0.0f) && player->state != 0x39 && player->state != 0x68
            && player->state != 0x6A && player->state != 0x76 && player->state != 0x7A && player->state != 0x7B
            && player->state != 0x7E && player->state != 0x7F && player->state != 0x94 && player->state != 0x99
            && hero_vehicle_is_wrecked(player) == 0 && player->vehicle == 0 && !isRiding(player)
            && hill_hero_can_update(player) != 0) {
            inside = cuboid_contains_point(&player->position, vars->area.cuboid_index, &offset) != 0;
            if (inside && vars->area.is_round != 0 && lengthSquaredXY(offset) > 1.0f) {
                inside = 0;
            }
            if (inside && moby->state == 4) {
                total++;
                times[i] = 0.020000001f;
                if (counts[player->team] == 0) {
                    teams++;
                }
                counts[player->team]++;
            }
        }
    }
    only = isLone(match_rules, total, teams);
    if (match_rules->f2D != 0 || only) {
        players = hero_list_full;
        for (i = 0, player = players[i]; i < 10; i++, player = players[i]) {
            if (player != 0) {
                index = player->player_index;
                if (match_rules->f2E != 0 && times[index] > 0.0f) {
                    if (player->shield_timer < 2) {
                        s32 level = match_rules->f2E / 25;

                        player->shield_timer = 2;
                        player->f2FB4 = level < 5 ? level : 4;
                    }
                }
                if (player->is_local != 0) {
                    if (times[index] > 0.0f) {
                        if (hill_hold_timer_get_remaining(index) <= 0 && match_player_stats.f64 == 0
                            && hill_event2_matches(moby, index) == 0) {
                            hill_send_event2(moby, index, online_session_state_pal.time);
                        }
                        playSound(moby, vars, player, 4);
                        if (!only) {
                            help_message_show_with_cooldown(0x29AE, 0x325, 0x5dc, 2);
                        }
                    } else {
                        noteAway(moby, index);
                        playSound(moby, vars, player, 5);
                    }
                }
            }
        }
    } else {
        Player *other;
        s32 index;

        player = local_heroes;
        for (i = 0, other = player; i < *hero_count_ptr; i++, other = &player[i]) {
            index = other->player_index;
            if (hill_hold_timer_get_remaining(index) > 0 && hill_event3_matches(moby, index) == 0) {
                hill_send_event3(moby, index, online_session_state_pal.time);
            }
            playSound(moby, vars, other, 5);
        }
        /* FAKEMATCH: a dead store, no code: it is the base's last mention, so that cse2 keeps the base and its two copies apart. */
        other = player;
    }
    colors = hill_team_colors;
    color = colors[10];
    if (teams != 0 && (match_rules->f2D != 0 || only)) {
        s32 team;

        for (team = 0; team < 10; team++) {
            if (counts[team] > 0) {
                f32 share = 1.0f / (f32)teams;

                color = color_mix_pal(color, colors[team], share);
                if (teams == 1) {
                    vars->area.team = team;
                }
            }
        }
    }
    vars->area.target_color = color | 0x1F000000;
    vars->area.color = color_mix_pal(vars->area.color, vars->area.target_color, 0.05f);
}
