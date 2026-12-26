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
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);

extern s32 net_request_check_timeout(u8 *, s32);
extern u16 mp_game_request_header[];
extern u8 *mp_session;
extern s32 online_session_state_short[];

extern s32 libc_memset(void *, s32, s32);
extern u32 libc_strlen(const char *);
extern void text_to_utf8_n_mp(s32, s32, s32);
extern s32 net_send_request_1_f3(void *, void (*)(void), s32);
extern void net_forward_game_submit_join_reply(void);

/* Submits the optional description and waits for the transfer result. */
s32 mp_game_submit_join(u8 *state, s32 value, const char *description, s32 option) {
    s32 request[49];
    u8 *session = mp_session;
    s32 ok, busy, result;
    libc_memset(request, 0, sizeof(request));
    ok = 1;
    *(u16 *)request = mp_game_request_header[0];
    libc_strcpy((u8 *)request + 0x15, *(void **)(session + 0x64));
    request[10] = value;
    if (description != NULL) {
        text_to_utf8_n_mp((s32)(request + 12), (s32)description, libc_strlen(description));
    } else {
        ((u8 *)request)[0x30] = 0;
    }
    request[20] = option;
    state[2] = 1;
    session[0] = 1;
    busy = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_f3(request, net_forward_game_submit_join_reply, 0));
    while (state[2] != 0) {
        if (net_get_last_result() != 0 || online_session_state_short[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0x30;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x30;
            }
            ok = 0;
            break;
        }
        session[0x1C] = busy;
        net_run_wait_update_callback();
        session[0x1C] = 0;
        if (net_request_check_timeout(session, 1) == 0) {
            ok = 0;
            break;
        }
    }
    session[0] = 0;
    state[2] = 0;
    result = *(s32 *)(state + 0x40);
    if (result == -0x3D2) {
        *(s32 *)(session + 0x10) = 10;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = 10;
        }
        ok = 0;
    } else if (result == -0x3B4) {
        online_session_state_short[0x18E] = 2;
        ok = 0;
    }
    return ok;
}
