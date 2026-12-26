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
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_connect(void *, void *, s32);
s32 net_send_request_1_49(void *);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
void func_0015B2B8();
void func_0015B2C0();
void voice_stream_params_init(void *);
void voice_timer_start(s32);
s32 dme_configure_voice(s32, s32);
s32 net_request_check_timeout(LobbyState *c, s32 a);
void func_L00_00779DC0(u8 *);
void mp_session_connect_reply();
extern s32 D_002120E4[];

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

    lobby = mp_session;
    lobby->x1C = 1;
    net_run_wait_update_callback();
    lobby->x1C = 0;
    libc_memset(&params, 0, 0x11C);
    params.world_info = *info;
    params.x10C = 0xFF;
    params.x110 = mp_session_connect_reply;
    params.x114 = func_0015B2B8;
    params.x118 = func_0015B2C0;
    if (use_voice != 0) {
        voice_stream_params_init(params.x9C);
    }
    success = 1;
    tries = 1;
    if (session[0x11E] == 0) {
        do {
            net = (u8 *)&online_session_state;
            session[0x11D] = 1;
            lobby->x0 = 1;
            lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
            net_set_last_result(net_connect(&params, out, 0));
            while (session[0x11D] != 0) {
                if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
                    success = 0;
                    break;
                }
                lobby->x1C = 1;
                net_run_wait_update_callback();
                lobby->x1C = 0;
                if (net_request_check_timeout(lobby, 1) == 0) {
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
            func_L00_00779DC0(session);
        }
        if (success != 0) {
            libc_strcpy(&presence, session);
            presence.x14 = 1;
            net_set_last_result(net_send_request_1_49(&presence));
            if (net_get_last_result() != 0) {
                lobby->x10 = 4;
                if (lobby->error_code == 0) {
                    lobby->error_code = 4;
                }
                success = 0;
            }
            if (success != 0 && use_voice != 0) {
                voice_timer_start(6);
                D_002120E4[0] = 0;
                p = (u8 *)&online_session_state;
                dme_configure_voice(*(s32 *)(p + 0xC), 0);
                p[0x265] = 1;
            }
        }
    }
    return success;
}
