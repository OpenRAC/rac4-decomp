#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct LobbyState {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 error_code;
    u8 pad18[4];
    u8 x1C;
} LobbyState;

typedef struct Blk9C {
    s32 w[0x27];
} Blk9C;

typedef struct WorldConnectParams {
    Blk9C world_info;
    u8 x9C[0x10C - 0x9C];
    s32 x10C;
    void *x110;
    void *x114;
    void *x118;
} WorldConnectParams;

typedef struct Req2 {
    u8 pad0[0x14];
    s32 x14;
    u8 pad18[0x8];
} Req2;

char *libc_strcpy(void *, void *);
void *libc_memset(void *, s32, s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_connect(void *, void *, s32);
s32 net_send_request_1_49(void *);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
void func_0015B2C8();
void func_0015B2D0();
void voice_stream_params_init(void *);
void voice_timer_start(s32);
s32 dme_configure_voice(s32, s32);
s32 net_request_check_timeout_pal(LobbyState *c, s32 a);
void func_L00_0077F1A0(u8 *);
void mp_session_connect_reply();
extern s32 D_00212164[];

/* Connects to the world described by the 0x9C bytes of info, trying up to four times, then
   reports presence. With flag set it also starts voice. Returns 0 and records a menu error on
   failure. */
s32 mp_session_connect_world(u8 *session, Blk9C *info, s32 use_voice)
{
    WorldConnectParams params;
    s32 out[4];
    Req2 presence;
    LobbyState *lobby;
    u8 *net;
    u8 *p;
    s32 success;
    s32 tries;

    lobby = mp_session_pal;
    lobby->x1C = 1;
    net_run_wait_update_callback_pal();
    lobby->x1C = 0;
    libc_memset(&params, 0, 0x11C);
    params.world_info = *info;
    params.x10C = 0xFF;
    params.x110 = mp_session_connect_reply;
    params.x114 = func_0015B2C8;
    params.x118 = func_0015B2D0;
    if (use_voice != 0) {
        voice_stream_params_init(params.x9C);
    }
    success = 1;
    tries = 1;
    if (session[0x11E] == 0) {
        do {
            net = (u8 *)&online_session_state_pal;
            session[0x11D] = 1;
            lobby->x0 = 1;
            lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
            net_set_last_result_pal(net_connect(&params, out, 0));
            while (session[0x11D] != 0) {
                if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
                    success = 0;
                    break;
                }
                lobby->x1C = 1;
                net_run_wait_update_callback_pal();
                lobby->x1C = 0;
                if (net_request_check_timeout_pal(lobby, 1) == 0) {
                    success = 0;
                    break;
                }
            }
            lobby->x0 = 0;
            session[0x11D] = 0;
        } while (tries++ < 4 && session[0x11E] == 0);
    }
    if (success != 0) {
        if (session[0x11E] == 0) {
            lobby->x10 = 0x59;
            if (lobby->error_code == 0) {
                lobby->error_code = 0x59;
            }
            success = 0;
        } else {
            lobby->x10 = 0;
            lobby->error_code = 0;
            func_L00_0077F1A0(session);
        }
        if (success != 0) {
            libc_strcpy(&presence, session);
            presence.x14 = 1;
            net_set_last_result_pal(net_send_request_1_49(&presence));
            if (net_get_last_result() != 0) {
                lobby->x10 = 4;
                if (lobby->error_code == 0) {
                    lobby->error_code = 4;
                }
                success = 0;
            }
            if (success != 0 && use_voice != 0) {
                voice_timer_start(6);
                D_00212164[0] = 0;
                p = (u8 *)&online_session_state_pal;
                dme_configure_voice(*(s32 *)(p + 0xC), 0);
                p[0x265] = 1;
            }
        }
    }
    return success;
}
