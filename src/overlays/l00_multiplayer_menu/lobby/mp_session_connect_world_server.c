/* cflags: -fno-thread-jumps */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void *mp_session;
extern Type4 online_session_state;

typedef struct LobbyState {
    u8 x0;
    u8 pad1[7];
    s32 deadline;
    u8 padC[4];
    s32 pending_error;
    s32 error_code;
    u8 pad18[4];
    u8 x1C;
} LobbyState;

typedef struct Bytes64 {
    u8 b[0x40];
} Bytes64;

typedef struct ConnectParams {
    u8 pad0[0x38];
    Bytes64 x38;
    u8 pad78[0x10C - 0x78];
    s32 x10C;
    void (*reply_callback)(u32);
    s32 x114;
    s32 x118;
    u8 pad11C[4];
} ConnectParams;

char *libc_strcpy(void *, void *);
void *libc_memset(void *, s32, s32);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
void net_connect_params_init(void *, s32, void *, s32, s32);
void net_copy_default_key(void *);
s32 net_connect(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
s32 net_request_check_timeout(u8 *c, s32 a);
/* This PAL caller passes the state to the empty completion hook. */
void func_L00_00779DC0(u8 *);
void mp_session_connect_reply(u32);

/* Connects to the server at the stored address and port, trying up to four times. Returns 0 and
   records menu error 0x58 if it does not connect. */
s32 mp_session_connect_world_server(u8 *session, char *address, s32 port)
{
    ConnectParams params;
    Bytes64 key;
    s32 out[4];
    LobbyState *lobby;
    u8 *net;
    s32 success;
    s32 tries;

    if (address != 0) {
        libc_strcpy(session + 0x98, address);
    }
    if (port != -1) {
        *(s32 *)(session + 0x118) = port;
    }
    lobby = (LobbyState *)mp_session;
    net_connect_params_init(&params, 0, session + 0x98, *(s32 *)(session + 0x118), 1);
    params.x10C = 0xFF;
    params.reply_callback = mp_session_connect_reply;
    params.x114 = 0;
    params.x118 = 0;
    if (session[0x11C] != 0) {
        net_copy_default_key(&key);
    } else {
        libc_memset(&key, 0, 0x40);
    }
    params.x38 = key;
    success = 1;
    tries = 1;
    if (session[0x11E] == 0) {
        do {
            net = (u8 *)&online_session_state;
            lobby->x1C = 1;
            net_run_wait_update_callback();
            lobby->x1C = 0;
            session[0x11D] = 1;
            net_set_last_result(net_connect(&params, out, 0));
            lobby->x0 = 1;
            lobby->deadline = func_0012FEB0(timer_get_ticks(), 0x24000);
            while (session[0x11D] != 0) {
                if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
                    lobby->pending_error = 0x58;
                    if (lobby->error_code == 0) {
                        lobby->error_code = 0x58;
                    }
                    success = 0;
                    break;
                }
                lobby->x1C = 1;
                net_run_wait_update_callback();
                lobby->x1C = 0;
                if (session[0x11D] == 0) {
                    goto out;
                }
                if (net_request_check_timeout((u8 *)lobby, 1) == 0) {
                    success = 0;
                    goto out;
                }
            }
        out:
            lobby->x0 = 0;
            session[0x11D] = 0;
        } while (tries++ < 4 && session[0x11E] == 0 && success != 0);
    }
    if (session[0x11E] != 0) {
        lobby->pending_error = 0;
        lobby->error_code = 0;
        func_L00_00779DC0(session);
        success = 1;
    } else {
        lobby->pending_error = 0x58;
        if (lobby->error_code == 0) {
            lobby->error_code = 0x58;
        }
        success = 0;
    }
    return success;
}
