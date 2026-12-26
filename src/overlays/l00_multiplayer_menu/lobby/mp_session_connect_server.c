/* cflags: -fno-thread-jumps */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void *mp_session;
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct OnlineSession {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} OnlineSession;
extern OnlineSession online_session_state;

typedef struct LobbyState {
    u8 x0;
    u8 pad1[7];
    s32 deadline;
    u8 padC[4];
    s32 x10;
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
    void *x110;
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
s32 net_request_check_timeout(LobbyState *c, s32 a);
void func_L00_00779DC0(u8 *);
void mp_session_connect_reply();

/* Connects to the server whose address is at +0x11 of the session and port at +0x94, trying up
   to four times. Returns 0 and records menu error 0x5A if it does not connect. */
s32 mp_session_connect_server(u8 *session, char *address, s32 port)
{
    ConnectParams params;
    Bytes64 key;
    s32 out[4];
    LobbyState *lobby;
    u8 *net;
    s32 success;
    s32 tries;

    if (address != 0) {
        libc_strcpy(session + 0x11, address);
    }
    if (port != -1) {
        *(s32 *)(session + 0x94) = port;
    }
    lobby = mp_session;
    net_connect_params_init(&params, 0, session + 0x11, *(s32 *)(session + 0x94), 1);
    params.x10C = 0xFF;
    params.x110 = mp_session_connect_reply;
    params.x114 = 0;
    params.x118 = 0;
    if (session[0x11C] != 0) {
        net_copy_default_key(&key);
    } else {
        libc_memset(&key, 0, 0x40);
    }
    session[0x120] = 0;
    params.x38 = key;
    net = (u8 *)&online_session_state;
    success = 1;
    tries = 1;
    do {
        lobby->x1C = 1;
        net_run_wait_update_callback();
        lobby->x1C = 0;
        session[0x11F] = 1;
        net_set_last_result(net_connect(&params, out, 0));
        lobby->x0 = 1;
        lobby->deadline = func_0012FEB0(timer_get_ticks(), 0x24000);
        while (session[0x11F] != 0) {
            if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
                lobby->x10 = 0x5A;
                if (lobby->error_code == 0) {
                    lobby->error_code = 0x5A;
                }
                success = 0;
                break;
            }
            lobby->x1C = 1;
            net_run_wait_update_callback();
            lobby->x1C = 0;
            if (session[0x11F] == 0) {
                goto out;
            }
            if (net_request_check_timeout(lobby, 1) == 0) {
                success = 0;
                goto out;
            }
        }
    out:
        lobby->x0 = 0;
        session[0x11F] = 0;
    } while (tries++ < 4 && session[0x120] == 0 && success != 0);
    if (session[0x120] != 0) {
        lobby->x10 = 0;
        lobby->error_code = 0;
        func_L00_00779DC0(session);
        success = 1;
    } else {
        lobby->x10 = 0x5A;
        if (lobby->error_code == 0) {
            lobby->error_code = 0x5A;
        }
        success = 0;
    }
    return success;
}
