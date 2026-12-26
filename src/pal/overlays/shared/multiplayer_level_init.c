#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 quick_select_pauses_game[];
extern s32 pad_input_delay_frames_l00;
extern u8 D_L00_00220548;
extern void net_set_player_join_callback(s32);
extern void net_set_player_leave_callback(s32);
extern s32 net_connect_as_player(u8 *);
extern s32 net_connect_game(void);
extern void hero_net_spawn_remote();
extern void hero_net_remove_remote(s32 *);
extern void func_L00_00702CA8(void);
extern void autoaim_table_clear(void);
extern void func_L00_006AA088(void);
extern void func_L00_006AA0D8(s32, s32);
extern void vehicle_list_reset(void);
extern void guber_event_pool_init(void);
extern void func_L00_006F5998(void);

static inline void initialize_actor_pools(s32 clearFlag) {
    vehicle_list_reset();
    if (clearFlag != 0) {
        D_L00_00220548 = 0;
    }
    guber_event_pool_init();
    func_L00_006F5998();
}

/* Install the overlay callbacks and initialize its tables. */
void multiplayer_level_init(void) {
    quick_select_pauses_game[0] = 0;
    pad_input_delay_frames_l00 = 5;
    net_set_player_join_callback((s32)hero_net_spawn_remote);
    net_set_player_leave_callback((s32)hero_net_remove_remote);
    func_L00_00702CA8();
    autoaim_table_clear();
    func_L00_006AA088();
    initialize_actor_pools(1);
}

/* Reset profile state before initializing the overlay tables. */
void net_level_connect(void) {
    Type4 *profile = &online_session_state_pal;

    profile->f258 = 1;
    profile->f25C = 1;
    profile->f1C = 1;
    profile->f228 = 0;
    profile->f6C9[0] = 0;
    net_connect_as_player(NULL);
    net_connect_game();
    if (*(s32 *)profile->region20.bytes >= 2) {
        quick_select_pauses_game[0] = 0;
    }
    func_L00_00702CA8();
    func_L00_006AA088();
    func_L00_006AA0D8(0, 0);
    initialize_actor_pools(0);
}
