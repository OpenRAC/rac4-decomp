#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    u8 fA0;
    u8 pad1[0x4F];
    u8 fF0;
    u8 padF1[9];
    u8 slot_teams;
} MatchSetup;

typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[8];
    s32 f14;
    u8 pad18[0xC];
    s32 f24;
    u8 pad28[0x121];
    char player_name[0x4F];
    s32 level_id;
    u8 pad19C[0x8C];
    s32 f228;
    u8 pad22C[0x2C];
    s32 local_match;
    s32 f25C;
    u8 pad260[0x3D4];
    u8 f634;
    u8 pad635[0x94];
    u8 client_slots;
    u8 pad6CA[0x12E];
    u8 send_flags;
} OnlineSessionState;

s32 D_L00_00220F6C = 0;
extern s32 mp_selected_game_mode;
extern s32 mp_selected_level;
extern s32 D_0021DBC8[2];
extern s32 *hero_count_ptr;
extern s32 current_level;
extern void *lobby_player_pads;
extern u8 net_game_settings[];
extern OnlineSessionState online_session_state;
extern u8 main_pad[];
extern char mp_lobby_list_empty_label_l00[];
extern void net_game_settings_apply_preset(s32);
extern s32 net_open_connection(void *);
extern s32 net_join_session_blocking(void);
extern s32 rand_below(s32);
extern char *libc_strcpy(char *, char *);
extern MatchSetup *match_setup;
extern void voice_timer_start(s32);
extern void voice_set_team_channel(s32);

/* Resets the menu session's state, copies the session's name to the shared screen block and starts the menu. */
void lobby_list_menu_host_with_setup(void) {
    mp_selected_game_mode = D_L00_00220F6C;
    mp_selected_level = 0;
    D_0021DBC8[0] = 0;
    D_0021DBC8[1] = 1;
    net_game_settings_apply_preset(mp_selected_game_mode);
    if (mp_selected_game_mode == 2) {
        net_game_settings[0x2F] = 1;
        net_game_settings[0x1F] = 1;
        net_game_settings[0x21] = 1;
    }
    *hero_count_ptr = 1;
    online_session_state.f24 = 10;
    online_session_state.level_id = current_level;
    online_session_state.local_match = 0;
    online_session_state.f25C = 0;
    online_session_state.f228 = 0;
    online_session_state.client_slots = 0;
    net_open_connection(0);
    net_join_session_blocking();
    match_setup->slot_teams = 0;
    match_setup->fF0 = rand_below(0x16);
    libc_strcpy((char *)match_setup, online_session_state.player_name);
    match_setup->fA0 = mp_lobby_list_empty_label_l00[0];
    lobby_player_pads = main_pad;
    voice_timer_start(6);
    voice_set_team_channel(1);
}
