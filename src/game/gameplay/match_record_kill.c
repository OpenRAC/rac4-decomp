#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* What everybody has done in the match. */
typedef struct {
    u8 pad0[0x64];
    s32 end_time;
    u8 pad68[0x40];
    u16 weapon_kills[10][9];
    u16 weapon_deaths[10][9];
    u8 pad210[0x1B8];
    u16 f3C8[10];
    u16 f3DC[10];
    u8 pad3F0[0x28];
    u16 kills[10];
    u16 deaths[10];
    u16 f440[10];
    u16 f454[10];
    u16 f468[10];
    u16 f47C[10];
    u8 pad490[0xA];
    u8 f49A[10];
    u8 f4A4[10];
} Match;

/* The same counts for the round. */
typedef struct {
    u8 pad0[0x528];
    u16 weapon_kills[10][9];
    u16 weapon_deaths[10][9];
    u16 f690[10];
    u16 kills[10];
    u16 deaths[10];
    u16 f6CC[10];
    u16 f6E0[10];
    u16 f6F4[10];
    u16 f708[10];
    u8 pad71C[0xA];
    u8 f726[10];
    u8 f730[10];
} Round;

typedef struct {
    s8 killer;
    u8 pad1;
    s8 victim;
    s8 weapon_id;
    s8 feed_weapon;
    u8 pad5[3];
    s32 f8;
    s32 flags;
    s16 f10;
    s16 f12;
    s32 time;
} Kill;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x9D];
    u8 is_local;
    u8 pad266E[0x76];
    void *inventory;
    u8 pad26E8[0x738];
    f32 health;
    u8 pad2E24[0xF0];
    s32 team;
    u8 pad2F18[0xD2];
    u8 net_slot;
} Player;

typedef struct {
    u8 pad0[0x1A6];
    u8 f1A6;
    u8 pad1A7[2];
    u8 game_mode;
} Setup;

typedef struct {
    u8 pad0[0x1E];
    s8 is_last_one_alive;
    u8 pad1F[0x13];
    u8 is_juggernaut;
    s8 juggernaut_heal_step;
    s8 f34;
} Rules;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[0x87];
} __attribute__((aligned(16))) Item;

extern Setup *match_setup;
extern Rules *match_rules;
extern s32 is_online_game;
extern s32 object_id_none;
extern s32 juggernaut_player;
extern u8 local_is_host[];
extern Player *hero_list[];
extern Match match_stats;
extern Round match_results;

extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern s32 message_request_once(s16 a, s16 b, s32 c);
extern void hud_kill_feed_push_forward(s32, s32, s32);
extern Player *hero_if_local(Player *player);
extern void hero_heal(void *, f32);
extern void juggernaut_send_player(Player *);
extern void hero_score_weapon_hit(Player *, Kill *);
extern s32 hero_vehicle_is_wrecked(Player *);
extern void juggernaut_player_clear(void);
extern void kill_feed_add(s32, s32, s32);
extern s32 weapon_get_stat_column(s32);
extern void weapon_set_ammo(void *, s32, s16);
extern s16 weapon_get_ammo(void *, s32);
extern s16 weapon_get_max_ammo(void *, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 weapon_is_owned(void *, s32);

/* Tells whether a player is dead or in one of the states in which he takes no part. */
#define IS_OUT(player)                                                                                   \
    ((player)->health <= 0.0f || (player)->state == 0x39 || (player)->state == 0x68 ||                    \
     (player)->state == 0x6A || (player)->state == 0x76 || (player)->state == 0x7A ||                    \
     (player)->state == 0x7B || (player)->state == 0x7E || (player)->state == 0x7F ||                    \
     (player)->state == 0x94 || (player)->state == 0x99 || func_0053F550(player))

/* Counts a kill for the one who made it and the one who died, plays its sounds and gives the reward. */
void match_record_kill(Kill *kill) {
    s32 weapon;
    u8 quiet;

    if (kill->weapon_id >= 0) {
        weapon = weapon_get_stat_column(kill->weapon_id);
    } else {
        weapon = -1;
    }
    quiet = match_setup->game_mode;
    if (match_stats.end_time != 0) {
        if (match_rules->is_last_one_alive != 0) {
            if (kill->killer >= 0) {
                match_stats.kills[kill->killer]++;
                match_results.kills[kill->killer]++;
                if (kill->flags & 2) {
                    match_stats.f49A[kill->killer]++;
                    match_results.f726[kill->killer]++;
                }
                if (kill->flags & 4) {
                    match_stats.f3C8[kill->killer]++;
                    match_results.f690[kill->killer]++;
                }
                if (kill->flags & 1) {
                    match_stats.f4A4[kill->killer]++;
                    match_results.f730[kill->killer]++;
                }
                if (kill->flags & 0x10) {
                    match_stats.f468[kill->killer]++;
                    match_results.f6F4[kill->killer]++;
                }
                if (kill->flags & 8) {
                    match_stats.f47C[kill->killer]++;
                    match_results.f708[kill->killer]++;
                }
                if (kill->flags & 0x20) {
                    match_stats.f454[kill->killer]++;
                    match_results.f6E0[kill->killer]++;
                }
                if ((u32)weapon < 9) {
                    match_stats.weapon_kills[kill->killer][weapon]++;
                    match_results.weapon_kills[kill->killer][weapon]++;
                }
            }
            if (kill->victim >= 0) {
                match_stats.deaths[kill->victim]++;
                match_results.deaths[kill->victim]++;
                if (kill->flags & 4) {
                    match_stats.f3DC[kill->victim]++;
                }
                if ((u32)weapon < 9) {
                    match_stats.weapon_deaths[kill->victim][weapon]++;
                    match_results.weapon_deaths[kill->victim][weapon]++;
                }
                if (kill->f8 == object_id_none) {
                    match_stats.f440[kill->victim]++;
                    match_results.f6CC[kill->victim]++;
                }
            }
        }
        if (match_stats.end_time != 0 && match_stats.end_time < kill->time) {
            return;
        }
    }
    if (kill->killer >= 0) {
        Player *player;

        match_stats.kills[kill->killer]++;
        player = hero_list[kill->killer];
        if (kill->flags & 2) {
            match_stats.f49A[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7596, 1);
            }
        }
        if (kill->flags & 4) {
            match_stats.f3C8[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7597, 1);
            }
        }
        if (kill->flags & 1) {
            match_stats.f4A4[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7592, 1);
            }
        }
        if (kill->flags & 0x10) {
            match_stats.f468[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7598, 1);
            }
        }
        if (kill->flags & 8) {
            match_stats.f47C[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7594, 1);
            }
        }
        if (kill->flags & 0x20) {
            match_stats.f454[kill->killer]++;
            if (!quiet && player->is_local) {
                hud_kill_feed_push_forward(hero_if_local(player)->net_slot, 0x7595, 1);
            }
        }
        if (player != NULL) {
            hero_score_weapon_hit(player, kill);
            if (is_online_game == 1) {
                if (!quiet && player->is_local && kill->f10 >= 0 && kill->f12 >= 0) {
                    message_request(kill->f10, kill->f12, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    message_request_once(0x2F61, 0x642, 2);
                }
                if (match_rules->is_juggernaut) {
                    if (player->team != 1) {
                        if (local_is_host[0]) {
                            if (!IS_OUT(player)) {
                                juggernaut_send_player(player);
                            } else {
                                Player *leader = hero_list[juggernaut_player];

                                if (leader != NULL && IS_OUT(leader)) {
                                    juggernaut_player_clear();
                                }
                            }
                        }
                    } else {
                        s32 bonus = (match_setup->f1A6 + 3) * match_rules->juggernaut_heal_step;
                        s32 i;

                        hero_heal(player, bonus);
                        for (i = 0; i < 20; i++) {
                            Item item = *weapon_def_get(i, 0);

                            if (item.f28 && weapon_is_owned(player->inventory, i)) {
                                s32 most = weapon_get_max_ammo(player->inventory, i);
                                s16 count = weapon_get_ammo(player->inventory, i) + most / 2;

                                weapon_set_ammo(player->inventory, i, most < count ? most : count);
                            }
                        }
                        if (player->is_local && bonus > 0) {
                            message_request_once(0x2F6F, 0x650, 2);
                        }
                    }
                }
            }
        }
        if ((u32)weapon < 9) {
            match_stats.weapon_kills[kill->killer][weapon]++;
        }
    }
    if (is_online_game == 1) {
        Player *player = hero_list[kill->victim];

        if (player != NULL) {
            if (kill->killer >= 0) {
                if (!quiet && player->is_local && kill->f10 >= 0 && kill->f12 >= 0) {
                    message_request(kill->f10, kill->f12, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                }
            } else if (match_rules->is_juggernaut && player->team == 1 && local_is_host[0]) {
                Player *leader = hero_list[juggernaut_player];

                if (leader != NULL && IS_OUT(leader)) {
                    juggernaut_player_clear();
                }
            }
            if (match_rules->is_juggernaut && player->team != 1 && match_rules->f34 && player->is_local) {
                message_request_once(0x2F72, 0x653, 2);
            }
        }
    }
    if (kill->victim >= 0) {
        match_stats.deaths[kill->victim]++;
        if (kill->flags & 4) {
            match_stats.f3DC[kill->victim]++;
        }
        if ((u32)weapon < 9) {
            match_stats.weapon_deaths[kill->victim][weapon]++;
        }
        if (kill->f8 == object_id_none) {
            match_stats.f440[kill->victim]++;
        }
    }
    kill_feed_add(kill->killer, kill->victim, kill->feed_weapon);
}
