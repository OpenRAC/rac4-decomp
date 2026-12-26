#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
} Lobby;

typedef struct {
    void (*start_second_reply)(void);
    u32 f4;
    void (*start_reply)(void);
    u32 fC;
    void (*f10)(void);
    u32 f14;
    void (*start_third_reply)(void);
    u32 f1C;
    void (*world_id_reply)(void);
    u32 f24;
    u32 f28;
} MpLobbyStartCallbacks;

typedef struct {
    u8 pad0[0x2D4];
    u8 online;
    u8 pad2D5;
    u8 f2D6;
    u8 pad2D7;
    s32 f2D8;
} Type3;

extern void *libc_memset(void *, s32, s32);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_init(void);
extern void net_forward_lobby_start_reply(void);
extern void net_forward_lobby_start_second_reply(void);
extern void net_forward_lobby_start_second_second_reply(void);
extern void net_on_world_id_reply(void);
extern void net_game_set_world_id(s32 val);
extern s32 net_lobby_state_reset(s32 a0);
extern s32 func_1ED5B90(MpLobbyStartCallbacks *, s32 *);
extern Type3 online_session_state_short[];

/* Starts the network lobby: registers the callbacks, and on success marks the lobby online and
   clears the world id. Returns 0 and records error 5 on failure. */
/* Register callbacks and update the menu state according to the result. */
s32 mp_lobby_start(Lobby *lobby) {
    MpLobbyStartCallbacks callbacks;
    s32 sp30;
    Type3 *profile;

    net_init();
    libc_memset(&callbacks, 0, sizeof(callbacks));
    callbacks.start_second_reply = net_forward_lobby_start_second_reply;
    callbacks.start_reply = net_forward_lobby_start_reply;
    callbacks.f10 = 0;
    callbacks.start_third_reply = net_forward_lobby_start_second_second_reply;
    callbacks.world_id_reply = net_on_world_id_reply;
    net_set_last_result(func_1ED5B90(&callbacks, &sp30));
    if (net_get_last_result() != 0) {
        lobby->error = 5;
        if (lobby->first_error == 0) {
            lobby->first_error = 5;
        }
        return 0;
    }

    profile = online_session_state_short;
    profile->online = 1;
    profile->f2D8 = 0;
    profile->f2D6 = 0;
    net_lobby_state_reset(1);
    net_game_set_world_id(-1);
    return 1;
}
