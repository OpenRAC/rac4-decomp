/* cflags: -G8 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1c;
    u8 pad1d[0x44 - 0x1d];
    void *f44;
    void *f48;
    u8 pad4c[0x60 - 0x4c];
    void *f60;
    char *f64;
} LobbyState;

typedef struct {
    s32 f0;
    u8 pad4[0x2d - 4];
    u8 f2d;
    u8 pad2e[0x12c - 0x2e];
    s32 f12c;
} Arg0;

typedef struct {
    u16 f0;
    u8 pad[0x13];
    u8 f15[0x1b];
} LogoutRequest;

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0x2c4 - 0x38];
    s32 f2c4;
} D172160T;

extern LobbyState *mp_session;
extern u16 mp_account_message_id[];
extern D172160T online_session_state_short;

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_15(void *, void *, s32);
extern void net_forward_account_logout_reply(void);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);

/* Sends the logout request and pumps the network until the reply, then clears the account id and
   cached lists' flags. With ignore_status set, a server error does not count as failure. Returns
   1 on success, else sets error 0xB. */
s32 mp_account_logout(Arg0 *account, s32 ignore_status) {
    LobbyState *lobby = mp_session;
    LogoutRequest request;
    s32 success;

    request.f0 = mp_account_message_id[0];
    libc_strcpy((char *)request.f15, lobby->f64);
    account->f2d = 1;
    lobby->f0 = 1;
    success = 1;
    lobby->f8 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_15(&request, (void *)net_forward_account_logout_reply, 0));

    while (account->f2d != 0) {
        if (net_get_last_result() != 0 || online_session_state_short.f2c4 != 0) {
            lobby->f10 = 0xB;
            if (lobby->f14 == 0)
                lobby->f14 = 0xB;
            success = 0;
            break;
        }
        lobby->f1c = 1;
        net_run_wait_update_callback();
        lobby->f1c = 0;
        if (net_request_check_timeout((u8 *)lobby, 1) == 0) {
            success = 0;
            break;
        }
    }

    lobby->f0 = 0;
    account->f2d = 0;
    if (success != 0) {
        if (account->f12c != 0) {
            if (ignore_status == 0) {
                lobby->f10 = 0xB;
                if (lobby->f14 == 0)
                    lobby->f14 = 0xB;
                success = 0;
            }
        }
        if (ignore_status != 0)
            net_set_last_result(0);
        if (success != 0) {
            lobby->f10 = 0;
            lobby->f14 = 0;
        }
    }

    lobby->f60 = lobby->f60;
    ((u8 *)lobby->f60)[0x168] = 0;
    ((u8 *)lobby->f44)[0x14] = 0;
    ((u8 *)lobby->f48)[0x5] = 0;
    account->f0 = -1;
    online_session_state_short.f34 = -1;
    return success;
}
