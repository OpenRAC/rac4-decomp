#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_07(void *, void *, s32);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_account_message_id[];
extern void *mp_session;
extern s32 online_session_state_short[];
extern s32 mp_local_account_id[];
extern void net_forward_account_login_reply(void);

/* Sends the login request with the name and password and pumps the network until the reply. On
   success stores the account id in the object and network state and returns 1; otherwise sets
   the lobby error 9. */
s32 mp_account_login(u8 *account, char *username, s32 password) {
    u8 request[0x70];
    u8 *net;
    u8 *name_field;
    u8 *lobby;
    s32 success;
    s32 account_id;

    name_field = account + 4;
    lobby = (u8 *)mp_session;
    libc_strncpy((char *)name_field, username, 0x20);
    account[0x23] = 0;
    *(u16 *)request = mp_account_message_id[0];
    libc_strcpy(request + 0x15, *(void **)(lobby + 0x64));
    text_to_utf8_n_mp((s32)(request + 0x26), (s32)name_field, libc_strlen(name_field));
    text_to_utf8_n_mp((s32)(request + 0x46), password, 0x20);
    account[0x2C] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 0x8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_07(request, (void *)net_forward_account_login_reply, 0));
    net = (u8 *)online_session_state_short;
    success = 1;
    while (account[0x2C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 9;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 9;
            }
            success = 0;
            break;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby[0] = 0;
    account[0x2C] = 0;
    if (success != 0) {
        if (*(s32 *)(account + 0x68) != 0) {
            *(s32 *)(lobby + 0x10) = 9;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 9;
            }
            success = 0;
        }
        if (success != 0) {
            account_id = *(s32 *)(account + 0x6C);
            *(s32 *)account = account_id;
            mp_local_account_id[0] = account_id;
            *(s32 *)(lobby + 0x10) = 0;
            *(s32 *)(lobby + 0x14) = 0;
        }
    }
    return success;
}
