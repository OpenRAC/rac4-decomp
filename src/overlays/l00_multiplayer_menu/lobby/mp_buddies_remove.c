#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_41(u8 *obj, s32 arg1, s32 arg2);
extern s32 mp_buddies_request(u8 *p);
extern s32 mp_buddies_wait_request(u8 *);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_buddies_message_header[];
extern u8 *mp_session;
extern u8 online_session_state_short[];
extern u8 net_forward_buddies_remove_reply[];

/* Sends a remove-buddy request for the account id and waits for the reply; on success fetches
   the list again. Returns 0 on timeout or rejection, setting error 0x13 for failures. */
s32 mp_buddies_remove(u8 *buddies, s32 account_id) {
    s32 request[12];
    s32 success;
    u8 *lobby = mp_session;
    u8 *net;
    void *name = *(void **)(lobby + 0x64);

    *(u16 *)request = mp_buddies_message_header[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = account_id;
    buddies[0x1C] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_41((u8 *)request, (s32)net_forward_buddies_remove_reply, 0));
    net = online_session_state_short;
    success = 1;
    while (buddies[0x1C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x13;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x13;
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
    buddies[0x1C] = 0;
    if (success != 0) {
        s32 code = *(s32 *)(buddies + 0x20);

        if (code == -0x3DD) {
            success = 0;
        } else if (code == -0x3DC) {
            *(s32 *)(lobby + 0x10) = 0x13;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x13;
            }
        }
        if (success != 0) {
            success = mp_buddies_wait_request(buddies);
            if (success != 0) {
                success = mp_buddies_request(buddies);
            }
        }
    }
    return success;
}
