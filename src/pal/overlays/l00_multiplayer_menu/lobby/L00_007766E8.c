#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct MpIgnoreRemoveLobby {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *connection;
    void *x68;
} MpIgnoreRemoveLobby;

typedef struct MpIgnoreRemoveRequest {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 account_id;
    u8 pad2C[0x4];
} MpIgnoreRemoveRequest;

extern u16 mp_ignore_message_header[];
extern u8 mp_ignore_remove_callback[];

char *libc_strcpy(void *, void *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_c4(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(MpIgnoreRemoveLobby *c, s32 a);
s32 mp_ignore_wait_request(u8 *st);
s32 mp_ignore_request(u8 *arg0);

s32 func_L00_007766E8__pal(u8 *st, s32 account_id)
{
    MpIgnoreRemoveRequest request;
    MpIgnoreRemoveLobby *lobby;
    u8 *g;
    s32 ok;
    s32 status;
    char *p;

    lobby = mp_session_pal;
    p = lobby->connection;
    request.header = mp_ignore_message_header[0];
    libc_strcpy(request.session_key, p);
    request.account_id = account_id;
    st[0x24] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_c4(&request, mp_ignore_remove_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (st[0x24] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback_pal();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout_pal(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    st[0x24] = 0;
    if (ok != 0) {
        status = *(s32 *)(st + 0x28);
        if (status == -0x3DD) {
            ok = 0;
        } else if (status == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
        }
        if (ok != 0) {
            ok = mp_ignore_wait_request(st);
            if (ok != 0) {
                ok = mp_ignore_request(st);
            }
        }
    }
    return ok;
}
