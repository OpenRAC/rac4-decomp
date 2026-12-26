#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[0x8];
    s32 connection;
    u8 padC[0x14 - 0xC];
    s32 x14;
    u8 pad18[0x20 - 0x18];
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u8 pad30[0x3C - 0x30];
    s32 x3C;
    Pair x40[10];
    s32 x90;
    u8 pad94[0x198 - 0x94];
    s32 x198;
    u8 pad19C[0x1DC - 0x19C];
    u8 x1DC[0x84];
    u8 x260;
    u8 pad261[2];
    u8 x263;
} State172160;

typedef struct {
    u8 x0[0x140];
    u8 x140[0x24];
    s32 x164;
    s32 x168;
    s32 x16C;
    s32 x170;
    s32 x174;
    s32 x178;
    s32 x17C;
    s32 x180;
    s32 x184;
    s32 x188;
    s32 x18C;
    s32 x190;
    s32 x194;
} GameSettings;

typedef struct {
    u16 message_id;
    u8 pad2[0x15 - 0x2];
    u8 x15[0x28 - 0x15];
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    u8 x38[0x40];
    u8 x78[0x40];
    s32 xB8;
    s32 xBC;
    s32 xC0;
    s32 xC4;
    s32 xC8;
    s32 xCC;
    s32 xD0;
    s32 xD4;
    s32 xD8;
    s32 xDC;
    s32 xE0;
    s32 xE4;
} CreateRequest;

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    s32 xC;
    s32 error;
    s32 first_error;
    s32 x18;
    u8 in_wait_update;
    u8 pad1D[0x64 - 0x1D];
    void *x64;
} Lobby;

extern s32 mp_game_drain_queries(u8 *);
extern void net_kicked_ids_clear(void);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_read_for_create(s32, void *);
extern void libc_memset(void *, s32, s32);
extern s32 func_00146D10(void);
extern s32 libc_strlen(void *);
extern void text_to_utf8_n_mp(void *, void *, s32);
extern char *libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 net_send_request_4_2f(void *, void *, s32);
extern void mp_game_create_reply(void);
extern void net_run_wait_update_callback(void);
extern s32 net_request_check_timeout(void *, s32);
extern void net_game_set_status(s32);
extern s32 net_game_get_world_id(void);
extern s32 mp_game_join(u8 *, s32, void *, s32, s32, s32, s32);
extern void net_game_report_init(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void net_request_game_report(void);
extern s32 net_connect_game(void);
extern void dme_get_time(s32, s32 *);
extern s32 net_send_game_report(s32);
extern void mp_game_leave(u8 *);
extern void voice_timer_start(s32);
extern void voice_set_team_channel(s32);

extern Lobby *mp_session;
extern s32 mp_selected_game_mode;
extern State172160 online_session_state;
extern u16 mp_game_request_header[];
extern u8 *match_setup;

/* Creates a multiplayer game from the settings in settings: sends the create request, waits for the
   reply, joins the new game and stores its options in the profile globals. Leaves and returns 0
   on failure. */
s32 mp_game_create(u8 *game, GameSettings *settings, s32 arg2, s32 arg3, s32 arg4) {
    CreateRequest request;
    s32 server_time;
    s32 ok;
    Lobby *lobby;
    void *s2;
    s32 i;

    ok = mp_game_drain_queries(game);
    if (ok == 0) {
        return 0;
    }
    net_kicked_ids_clear();
    game[3] = 0;
    game[0x11] = 0;
    lobby = mp_session;
    s2 = lobby->x64;
    mp_selected_game_mode = mp_game_setting_read_for_create(mp_game_setting_index(5), settings);
    libc_memset(&request, 0, sizeof(request));
    request.x28 = func_00146D10();
    request.x34 = settings->x16C;
    request.xE0 = (online_session_state.x263 != 0) ? 4 : 0;
    text_to_utf8_n_mp(request.x38, settings->x0, libc_strlen(settings->x0));
    text_to_utf8_n_mp(request.x78, settings->x140, libc_strlen(settings->x140));
    request.xC0 = settings->x178;
    request.xC4 = settings->x17C;
    request.xC8 = settings->x180;
    request.xCC = settings->x184;
    request.xD0 = settings->x188;
    request.xD4 = settings->x18C;
    request.xD8 = settings->x190;
    request.xDC = settings->x194;
    request.x30 = settings->x164;
    request.x2C = settings->x168;
    request.xB8 = settings->x170;
    request.xBC = settings->x174;
    libc_strcpy(request.x15, s2);
    request.message_id = mp_game_request_header[0];
    game[1] = 1;
    lobby->busy = 1;
    lobby->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    if (net_send_request_4_2f(&request, (void *)mp_game_create_reply, 0) != 0) {
        game[1] = 0;
        lobby->error = 0x32;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x32;
        }
        return 0;
    }
    while (game[1] != 0) {
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    game[1] = 0;
    if (lobby->error != 0) {
        ok = 0;
    }
    lobby->error = 0;
    if (ok != 0) {
        net_game_set_status(1);
        ok = mp_game_join(game, net_game_get_world_id(), settings->x140, arg2, request.xE0, 0, -1);
        if (ok != 0) {
            net_game_report_init(settings,
                          settings->x168, settings->x164, settings->x16C,
                          settings->x170, settings->x174, settings->x178,
                          settings->x17C, settings->x180, settings->x184,
                          settings->x188, settings->x18C, settings->x190,
                          settings->x194);
            net_request_game_report();
            online_session_state.x20 = online_session_state.x14;
            online_session_state.x24 = settings->x164;
            online_session_state.x2C = arg2;
            online_session_state.x198 = mp_game_setting_read_for_create(mp_game_setting_index(3), settings);
            online_session_state.x3C = arg3;
            for (i = 0; i < arg3; i++) {
                online_session_state.x40[i].a = arg4;
                online_session_state.x40[i].b = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) + 0x2710;
            }
            online_session_state.x90 = arg4;
            libc_strcpy(online_session_state.x1DC, settings->x140);
            if (match_setup != NULL) {
                *(u16 *)(match_setup + 0x1A4) = (u16)online_session_state.x198;
            }
            if (ok != 0) {
                if (online_session_state.x260 != 0) {
                    if (net_connect_game() != 0) {
                        ok = 0;
                    }
                }
            }
            if (ok != 0) {
                dme_get_time(online_session_state.connection, &server_time);
                ok = net_send_game_report(server_time);
            }
        }
    }
    if (ok == 0) {
        mp_game_leave(game);
    } else {
        voice_timer_start(6);
        voice_set_team_channel(1);
    }
    return ok;
}
