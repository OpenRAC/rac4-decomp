#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    s32 f20;
    u8 pad24[0x228 - 0x24];
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258;
    s32 f25C;
    u8 pad260[0x6C9 - 0x260];
    u8 f6C9;
} OnlineSessionState;

extern OnlineSessionState online_session_state;
extern s8 quick_select_pauses_game[];

extern void net_connect_as_player(s32);
extern s32 net_connect_game(void);
extern void net_install_game_handlers(void);
extern void guber_all_pools_reset(void);
extern void guber_set_client_indices(s32, s32);
extern void vehicle_list_reset(void);
extern void guber_event_pool_init(void);
extern void func_L00_006F5998(void);
/* Sets flags in the network state, connects to the game session and runs a series of setup
   routines, then clears D_002233A0 and D_0022339C. */
void net_level_connect(void) {
    online_session_state.f258 = 1;
    online_session_state.f25C = 1;
    online_session_state.f1C = 1;
    online_session_state.f228 = 0;
    online_session_state.f6C9 = 0;
    net_connect_as_player(0);
    net_connect_game();
    if (online_session_state.f20 >= 2) {
        quick_select_pauses_game[0] = 0;
    }
    net_install_game_handlers();
    guber_all_pools_reset();
    guber_set_client_indices(0, 0);
    vehicle_list_reset();
    guber_event_pool_init();
    func_L00_006F5998();
}
