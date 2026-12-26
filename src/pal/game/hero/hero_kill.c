/* cflags: @divpad -mvu0-use-vf0-vf6 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x1C];
    s32 (*sameTeam)(Hero *, s32);
    u8 pad20[0x3C - 0x20];
    s32 (*setState)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*pad)(Hero *);
} HeroOps;

typedef struct {
    u8 pad0[0x2E4];
    u8 team;
} NodeVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[8];
    Moby *next;
    u8 pad2C[0xAC - 0x2C];
    NodeVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
};

struct Hero {
    u32 id;
    u8 pad4[0x14 - 4];
    HeroOps *ops;
    u8 pad18[0xA0 - 0x18];
    vu0_q pos;
    u8 padB0[0x3B2 - 0xB0];
    s16 respawnTime;
    u8 pad3B4[0x406 - 0x3B4];
    s16 h406;
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[0x420 - 0x40C];
    s16 invulnerable_timer;
    u8 pad422[0x640 - 0x422];
    s32 f640;
    u8 pad644[0x25CC - 0x644];
    s32 state;
    u8 pad25D0[0x25DC - 0x25D0];
    s32 type;
    u8 pad25E0[0x266C - 0x25E0];
    u8 stowed_for_hook;
    u8 local;
    u8 pad266E[0x26E0 - 0x266E];
    s32 beam_hit_time;
    u8 pad26E4[0x2E20 - 0x26E4];
    s32 health;
    u8 pad2E24[0x2E78 - 0x2E24];
    s32 killer;
    s32 weapon;
    u8 pad2E80[0x2ED1 - 0x2E80];
    u8 quiet_death;
    u8 pad2ED2[0x2ED7 - 0x2ED2];
    u8 b2ED7;
    u8 pad2ED8[0x2F10 - 0x2ED8];
    s32 index;
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    s32 net_player;
    u8 pad2F2C[0x2FB0 - 0x2F2C];
    f32 damage_multiplier;
    s32 f2FB4;
    u8 pad2FB8[0x3A80 - 0x2FB8];
    s32 anim;
};

typedef struct {
    s8 killer;
    u8 state;
    u8 index;
    u8 weapon;
    u8 variant;
    u8 pad5[3];
    s32 killerId;
    s32 flags;
    s16 text;
    s16 voice;
    s32 time;
} DeathMsg;

typedef struct {
    u8 pad0[0x24];
    s8 respawn;
    u8 pad25[0x32 - 0x25];
    u8 friendlyFire;
} Rules;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 time;
    u8 pad21C[0x258 - 0x21C];
    s32 offline;
    u8 pad25C[0x7F8 - 0x25C];
    u8 channel;
} OnlineSessionState;

typedef struct {
    u8 pad0[0x1E];
    u8 multiplier_level;
    u8 f1F;
} PlayerProgress;

typedef struct {
    u8 pad0[0x10];
    s32 deaths;
    u8 pad14[0x2A0 - 0x14];
} PlayerStat;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 current_level;
extern s32 challenge_death_count;
extern s32 D_0021DAF4;
extern s32 level_death_counts[];
extern PlayerProgress player_progress;
extern s32 D_003392A8[];
extern u32 object_id_type_mask;
extern s32 object_id_type_shift;
extern Rules *match_rules;
extern OnlineSessionState online_session_state_pal;
extern Moby *D_L01_00222E34;
extern Hero *hero_list[];
extern s32 hero_kill_message_id[];
extern s32 D_00354694[];
extern PlayerStat hero_stats[];
extern u8 D_0047F4F0[];
extern u8 D_0047F538[];
s32 D_00220CE8[2] = {0x2C4B, 0x2C4C};
s32 D_00220CF0[2] = {0x590, 0x591};
s32 node_death_taunt_text_ids[2] = {0x2C52, 0x2C53};
s32 node_death_taunt_voice_ids[2] = {0x597, 0x598};
s32 hero_kill_weapon_five_messages[2] = {0x2C49, 0x2C4A};
s32 hero_kill_weapon_five_voices[2] = {0x58E, 0x58F};
s32 hero_kill_recent_action_messages[2] = {0x2C54, 0};
s32 hero_kill_recent_action_voices[2] = {0x599, 0};
extern s32 hero_death_message_text_ids[], hero_death_voice_ids[];
s32 D_00220D28[4] = {0x2C4F, 0x2C50, 0x2C51, 0};
s32 D_00220D38[3] = {0x594, 0x595, 0x596};

extern void message_records_clear_recent(void);
extern s32 ui_player_get_mode_forward(s32);
extern s32 func_004985D0(s32);
extern void screen_fade_to_black(s32, s32);
extern s32 game_is_challenge_mode(void);
extern s32 rand_below_pal(s32);
extern void hud_multiplier_set_forward(s32, s32);
extern Hero *hero_get_local_array(void);
extern Hero *guber_find_by_id(s32);
extern s32 hero_had_recent_action(Hero *, s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void match_queue_kill(const void *);
extern void match_flush_kill_queue(void);
extern void hero_clear_last_attacker(Hero *);
extern void hero_send_item_masks(Hero *);
extern s32 match_get_team_lives_left(s32);
extern void map_selection_begin_forward(s32, s32, void *, void *, s32, s32);

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

/* Whether the hero is one of this console. */
static __inline__ s32 is_local(Hero *hero) {
    return hero->local != 0;
}

/* Kills the hero: counts the death, reports it to the other players with a random line that fits its cause, and starts the
 * death state with its respawn time. */
void hero_kill(Hero *hero, s32 quiet) {
    DeathMsg msg;
    Hero *killer;
    Moby *moby;
    s32 again;
    s32 near;
    s32 state;
    s32 *deaths;

    if (hero->invulnerable_timer != 0)
        return;
    if (is_online_game == 0 && D_0021EE58 == 0) {
        deaths = &level_death_counts[(current_level - 1) % 20];
        challenge_death_count++;
        D_0021DAF4++;
        (*deaths)++;
        message_records_clear_recent();
        screen_fade_to_black(0xD, 0);
        if (game_is_challenge_mode()) {
            player_progress.multiplier_level = 0;
            player_progress.f1F = 0;
            hud_multiplier_set_forward(hero->ops->pad(hero), player_progress.multiplier_level + 1);
        }
        D_003392A8[0] = 1;
        return;
    }
    state = hero->state;
    /* FAKEMATCH: the same return in both arms. The disc keeps the whole test, down to the load of f2F28 whose branch is
     * gone, so cross-jumping joined two arms with this one ending; what told them apart in the source has left no trace. */
    if (!hero->local && hero->anim != 0x7E && hero->anim != 0x39 && hero->anim != 0x7A && hero->anim != 0x76
        && hero->anim != 0x94 && hero->anim != 0x8E && hero->anim != 0x99
        && !(hero != 0 && state != 0x9B && hero->net_player != 0)) {
        if (state == 0x99)
            return;
    } else if (state == 0x99)
        return;
    hero->health = 0;
    message_records_clear_recent();
    game_is_challenge_mode();
    if (quiet)
        hero->quiet_death = 1;
    else
        hero->quiet_death = 0;
    again = 0;
    if (hero->type == 0x14)
        again = hero->b2ED7 != 0;
    hero->b2ED7 = 1;
    if (hero->local && !again) {
        msg.flags = 0;
        killer = guber_find_by_id(hero->killer);
        if (killer != 0 && !((killer->id & object_id_type_mask) >> object_id_type_shift)
            && (killer->ops->sameTeam(killer, hero->team) == 0 || match_rules->friendlyFire))
            msg.killer = killer->index;
        else
            msg.killer = -1;
        msg.index = hero->index;
        msg.state = hero->state;
        msg.weapon = hero->weapon;
        msg.killerId = hero->killer;
        near = 0;
        msg.variant = rand_below_pal(0x1A);
        msg.voice = -1;
        msg.text = -1;
        msg.time = online_session_state_pal.time;
        for (moby = D_L01_00222E34; moby != 0; moby = moby->next) {
            if (moby->classId == 0x2075) {
                NodeVars *vars = moby->vars;

                if (hero->ops->sameTeam(hero, vars->team) == 0
                    && distance_xy(moby->pos, (hero != 0 ? hero : hero_get_local_array())->pos) <= 15.0f) {
                    if (vars->team != 10)
                        msg.flags |= 1;
                    near = 1;
                    break;
                }
            }
        }
        if (near) {
            s32 since = online_session_state_pal.time - hero->beam_hit_time;

            if ((hero->beam_hit_time != 0 && since < 0x1B58) || hero_had_recent_action(hero, 0x37, 0x15E))
                msg.flags |= 2;
        }
        if (hero->state == 0x8E)
            msg.flags |= 4;
        if (hero->weapon == 1)
            msg.flags |= 8;
        if (hero->weapon == 5)
            msg.flags |= 0x10;
        if (msg.killer >= 0 && hero_list[msg.killer] != 0 && 0.0f < (f32)hero_list[msg.killer]->h406)
            msg.flags |= 0x20;
        if (is_online_game == 1 && msg.killer != -1) {
            s32 text = -1;
            s32 voice = -1;
            s32 i;

            if (msg.flags & 8) {
                i = rand_below_pal(2);
                text = D_00220CE8[i];
                voice = D_00220CF0[i];
            } else if (msg.flags & 1) {
                i = rand_below_pal(2);
                text = node_death_taunt_text_ids[i];
                voice = node_death_taunt_voice_ids[i];
            } else if (msg.flags & 0x10) {
                i = rand_below_pal(2);
                text = hero_kill_weapon_five_messages[i];
                voice = hero_kill_weapon_five_voices[i];
            } else if (msg.flags & 2) {
                i = rand_below_pal(1);
                text = hero_kill_recent_action_messages[i];
                voice = hero_kill_recent_action_voices[i];
            } else if (msg.flags & 4) {
                i = rand_below_pal(5);
                text = hero_death_message_text_ids[i];
                voice = hero_death_voice_ids[i];
            } else if (msg.flags & 0x20) {
                i = rand_below_pal(3);
                text = D_00220D28[i];
                voice = D_00220D38[i];
            }
            msg.text = text;
            msg.voice = voice;
        }
        if (online_session_state_pal.offline == 0)
            dme_send_app(online_session_state_pal.channel | 0x40, online_session_state_pal.f8, -1, hero_kill_message_id[0], 0x18, &msg);
        match_queue_kill(&msg);
        match_flush_kill_queue();
        hero_clear_last_attacker(hero);
    }
    if (is_online_game == 1) {
        if (!again)
            hero->respawnTime = (f32)(u32)match_rules->respawn * 50.0f;
        hero->ops->setState(hero, 0x99, 0, 1, 1);
        hero->damage_multiplier = 1.0f;
        hero->shield_timer = 0;
        hero->f2FB4 = 0;
        hero->damage_boost_timer = 0;
        if (is_local(hero) && !hero->quiet_death && !again && D_00354694[0] == 0)
            hero_send_item_masks(hero);
    } else {
        hero->respawnTime = 0x12C;
        hero->ops->setState(hero, 0x99, 0, 1, 1);
        if (hero->index < 2)
            hero_stats[hero->index].deaths++;
    }
    if (hero->local)
        hero->f640 = 0;
    hero->stowed_for_hook = 0;
    if (hero->local && is_online_game == 1 && D_00354694[0] == 0 && match_rules->respawn >= 0) {
        s32 pad = hero->ops->pad(hero);
        s32 state = ui_player_get_mode_forward(pad);

        if (state != 2 && func_004985D0(pad) == state && match_get_team_lives_left(hero->ops->pad(hero)) > 0)
            map_selection_begin_forward(hero->ops->pad(hero), 0x10, D_0047F4F0, D_0047F538, 3, 0);
    }
}
