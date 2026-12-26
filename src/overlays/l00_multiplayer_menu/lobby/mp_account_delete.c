#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 mp_account_login(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_1ED6A28(void *, void *, s32);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 mp_account_logout(void *, s32);
extern s32 net_request_check_timeout(void *, s32);
extern void net_forward_account_delete_reply(void);
extern u16 mp_account_message_id[];
extern u8 online_session_state_short[];
void *mp_session = 0;

/* Logs in, sends a request with the password for the logged-in account, waits for the reply,
   then logs out. Returns 1 on success, otherwise sets the lobby error 0xD; probably account
   deletion. */
s32 mp_account_delete(void *account, s32 username, s32 password) {
    u8 request[0x50];
    void *lobby;
    u8 *net;
    s32 success;

    lobby = mp_session;
    success = 1;
    if (mp_account_login(account, username, password) == 0) {
        return 0;
    }
    *(u16 *)request = mp_account_message_id[0];
    libc_strcpy(&request[0x15], *(void **)((u8 *)lobby + 0x64));
    text_to_utf8_n_mp((s32)&request[0x26], password, 0x20);
    *((u8 *)account + 0x2A) = 1;
    *(u8 *)lobby = 1;
    *(s32 *)((u8 *)lobby + 0x8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_1ED6A28(request, (void *)net_forward_account_delete_reply, 0));
    net = online_session_state_short;
    while (*((u8 *)account + 0x2A) != 0) {
        if ((net_get_last_result() != 0) || (*(s32 *)(net + 0x2C4) != 0)) {
            *(s32 *)((u8 *)lobby + 0x10) = 0xD;
            if (*(s32 *)((u8 *)lobby + 0x14) == 0) {
                *(s32 *)((u8 *)lobby + 0x14) = 0xD;
            }
            success = 0;
            break;
        }
        *((u8 *)lobby + 0x1C) = 1;
        net_run_wait_update_callback();
        *((u8 *)lobby + 0x1C) = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    *(u8 *)lobby = 0;
    *((u8 *)account + 0x2A) = 0;
    if (success != 0 && *(s32 *)((u8 *)account + 0x12C) != 0) {
        *(s32 *)((u8 *)lobby + 0x10) = 0xD;
        if (*(s32 *)((u8 *)lobby + 0x14) == 0) {
            *(s32 *)((u8 *)lobby + 0x14) = 0xD;
        }
        success = 0;
    }
    if (mp_account_logout(account, 1) == 0) {
        return 0;
    }
    if (success != 0) {
        *(s32 *)((u8 *)lobby + 0x10) = 0;
        *(s32 *)((u8 *)lobby + 0x14) = 0;
    }
    return success;
}
