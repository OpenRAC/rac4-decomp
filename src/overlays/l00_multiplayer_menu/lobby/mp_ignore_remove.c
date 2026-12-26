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
} MpIgnoreRemoveLobby;

typedef struct MpIgnoreRemoveRequest {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 account_id;
} MpIgnoreRemoveRequest;

extern u16 mp_ignore_message_header[];
extern u8 mp_ignore_remove_callback[];

char *libc_strcpy(char *, char *);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_c4(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
s32 net_request_check_timeout(MpIgnoreRemoveLobby *c, s32 a);
s32 mp_ignore_wait_request(u8 *p);
s32 mp_ignore_request(u8 *p);

// Menu request loop (`net_send_request_1_c4`, flag at +0x24, error 0x13): result -0x3DD fails, -0x3DC only
// reports 0x13; on success runs `mp_ignore_wait_request` then `mp_ignore_request`.
s32 mp_ignore_remove(u8 *ignore, s32 account_id) {
    MpIgnoreRemoveRequest request;
    MpIgnoreRemoveLobby *lobby;
    u8 *g;
    s32 ok;
    s32 status;
    char *name;

    lobby = mp_session;
    name = lobby->connection;
    request.header = mp_ignore_message_header[0];
    libc_strcpy(request.session_key, name);
    request.account_id = account_id;
    ignore[0x24] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_c4(&request, mp_ignore_remove_callback, 0));
    g = (u8 *)&online_session_state;
    ok = 1;
    while (ignore[0x24] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    ignore[0x24] = 0;
    if (ok != 0) {
        status = *(s32 *)(ignore + 0x28);
        if (status == -0x3DD) {
            ok = 0;
        } else if (status == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
        }
        if (ok != 0) {
            ok = mp_ignore_wait_request(ignore);
            if (ok != 0) {
                ok = mp_ignore_request(ignore);
            }
        }
    }
    return ok;
}
