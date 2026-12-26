#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x18];
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    char player_name[0x20];
    char f50[4];
    s8 f54;
} JoinRequestMessage;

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
extern s32 net_join_request_message_type;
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
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);

/* Starts a session as its host: resets the session's state, then sends the others the first message. */
void lobby_list_menu_host_and_announce(u8 *menu) {
    JoinRequestMessage message;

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
    net_open_connection(*(void **)(menu + 0x278));
    net_join_session_blocking();
    message.f0 = online_session_state.f14;
    message.f4 = 0;
    message.f28 = 0;
    message.f2A = 0;
    message.f2C = rand_below(0x16);
    message.f2E = rand_below(0x16);
    libc_strcpy(message.player_name, online_session_state.player_name);
    message.f50[0] = mp_lobby_list_empty_label_l00[0];
    message.f8 = -1;
    lobby_player_pads = main_pad;
    online_session_state.f634 = 1;
    message.f54 = 0;
    message.fC = 0;
    if (online_session_state.local_match == 0) {
        dme_send_app(online_session_state.send_flags | 0x50, online_session_state.connection, -1, net_join_request_message_type, sizeof(message), &message);
    }
}
