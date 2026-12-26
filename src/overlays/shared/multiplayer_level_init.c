#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s8 quick_select_pauses_game[];
extern s32 pad_input_delay_frames;
extern s8 D_00220490;

extern void net_set_player_join_callback(s32 arg);
extern void net_set_player_leave_callback(s32 arg);
extern void hero_net_spawn_remote(void);
extern void hero_net_remove_remote(void);
extern void net_install_game_handlers(void);
extern void autoaim_table_clear(void);
extern void guber_all_pools_reset(void);
extern void vehicle_list_reset(void);
extern void guber_event_pool_init(void);
extern void func_L00_006F5998(void);

/* Sets `pad_input_delay_frames` to 5, installs two callbacks, then runs a series of setup routines and clears
   D_00220490. */
void multiplayer_level_init(void) {
    quick_select_pauses_game[0] = 0;
    pad_input_delay_frames = 5;
    net_set_player_join_callback((s32)hero_net_spawn_remote);
    net_set_player_leave_callback((s32)hero_net_remove_remote);
    net_install_game_handlers();
    autoaim_table_clear();
    guber_all_pools_reset();
    vehicle_list_reset();
    D_00220490 = 0;
    guber_event_pool_init();
    func_L00_006F5998();
}
