#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x251 - 0xC];
    u8 f251;
    u8 pad252[0x258 - 0x252];
    s32 f258;
    u8 pad25C[0x7F9 - 0x25C];
    u8 f7F9[10];
    u8 f803[10][16];
} Net;

typedef struct {
    u8 pad0[0xC];
    s32 match_team_count;
    u8 pad10[0x80 - 0x10];
    s32 f80[10];
} Match;

typedef struct {
    u8 pad0[0x1A6];
    u8 player_count;
} Rules;

typedef struct {
    s32 id;
    u8 pad4[0x2F14 - 4];
    s32 team;
} Player;

extern Net online_session_state;
extern Match match_player_stats;
extern Rules *match_setup;
extern Player *hero_list_full[];
extern s32 game_frame_count;
u8 mp_match_player_slots_reset_done = 0;

extern void view_blend_weights_fade_out(f32);
extern void match_flush_kill_queue(void);
extern void guber_type7_node_init(void);
extern void func_L41_005CDA90(void);
extern void checksum_queue_step(void);
extern void guber_events_deliver_pending(void);
extern void vehicles_update(void);
extern void heroes_update_all(void);
extern void shots_update(void);
extern void guber_proxy_pools_update(void);
extern void guber_pools_update_level(void);
extern void match_update(void);
extern void message_queue_add(void *);
extern s32 hero_get_player_slot(Player *);
extern void hero_net_apply_remote_state(Player *);

/* 1 when the word at 0x8 of the net state is 0. */
static __inline__ s32 is_idle(void) {
    return online_session_state.f8 == 0;
}

/* 1 when the match stands still: neither of the two words of the net state is set. */
static __inline__ s8 is_held(void) {
    long held = 0;

    if (online_session_state.f258 == 0) {
        held = is_idle();
    }
    return held;
}

// Run one frame of the multiplayer match: count the players in, step every system, serve each player and give the free slots to the players that wait for them.
void mp_match_run_frame(void) {
    s32 i;
    s32 n;
    s32 k;
    Player *player;

    if ((u8)is_held()) {
        return;
    }
    if (game_frame_count < 0x7D0) {
        view_blend_weights_fade_out(0.2f);
    }
    if (mp_match_player_slots_reset_done == 0) {
        n = 0;
        for (i = 0, player = hero_list_full[0]; i < 10; i++, player = hero_list_full[i]) {
            if (player != 0 && hero_list_full[i] != 0) {
                n++;
            }
        }
        if (n == match_setup->player_count) {
            s32 m;

            mp_match_player_slots_reset_done = 1;
            for (m = 0; m < 10; m++) {
                match_player_stats.f80[m] = -1;
            }
        }
    }
    match_flush_kill_queue();
    if (online_session_state.f251 != 0) {
        guber_type7_node_init();
        online_session_state.f251 = 0;
    }
    func_L41_005CDA90();
    checksum_queue_step();
    guber_events_deliver_pending();
    vehicles_update();
    heroes_update_all();
    shots_update();
    guber_proxy_pools_update();
    guber_pools_update_level();
    match_update();
    for (i = 0, player = hero_list_full[0]; i < 10; i++, player = hero_list_full[i]) {
        if (player != 0) {
            if (online_session_state.f7F9[i] == 1) {
                online_session_state.f7F9[i] = 2;
                message_queue_add(online_session_state.f803[i]);
            }
            if (hero_list_full[i] != 0) {
                if (hero_get_player_slot(hero_list_full[i]) < 0) {
                    hero_net_apply_remote_state(hero_list_full[i]);
                }
            }
        }
    }
    for (k = 0; k < match_player_stats.match_team_count; k++) {
        if (match_player_stats.f80[k] == -1) {
            for (i = 0, player = hero_list_full[0]; i < 10; i++, player = hero_list_full[i]) {
                if (player != 0 && hero_list_full[i] != 0 && hero_list_full[i]->team == k) {
                    match_player_stats.f80[k] = hero_list_full[i]->id;
                    break;
                }
            }
        }
    }
}
