#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 mp_session;
extern u16 mp_session_message_header[];
extern u8 online_session_state_short[];
extern void libc_memset(void *, s32, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_forward_session_request_list_second_reply();
extern void net_forward_session_request_list_reply();
extern s32 func_1ED7D30(void *, void *, void *, s32, s32);
extern s32 net_request_check_timeout(void *, s32);

/* Requests a list from the server into the caller's array and waits until it ends. Returns the
   number of records received. */
s32 mp_session_request_list(u8 *session, s32 entries, s32 capacity) {
    u8 *lobby = (u8 *)mp_session;
    s32 request[9];
    u8 *net;

    libc_memset(request, 0, 0x24);
    *(u16 *)request = mp_session_message_header[0];
    request[6] = 0x33C;
    *(s32 *)(session + 0x180) = entries;
    *(s32 *)(session + 0x178) = capacity;
    request[7] = 1;
    request[8] = 1;
    session[0x176] = 1;
    *(s32 *)(session + 0x17C) = 0;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_1ED7D30(request, net_forward_session_request_list_second_reply, net_forward_session_request_list_reply, 0, 0));
    net = online_session_state_short;
    while (session[0x176] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x65;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x65;
            }
            break;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            break;
        }
    }
    lobby[0] = 0;
    session[0x176] = 0;
    return *(s32 *)(session + 0x17C);
}
