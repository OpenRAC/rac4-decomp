#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
} MpFilterRequestLobby;

typedef struct {
    u16 header;
    u8 pad2[0x16];
    s32 f18;
    u8 pad1C[4];
} MpGameListRemoveFilterRequest;

extern u16 mp_game_list_message_header[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern void net_forward_game_list_remove_filter_reply(void);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_31(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);

/* Starts a menu request, polls for completion, and records an error code on failure. */
s32 mp_game_list_remove_filter(u8 *arg0, s32 arg1) {
    MpGameListRemoveFilterRequest request;
    MpFilterRequestLobby *state;
    u8 *profile;
    s32 ok;
    s32 result;

    request.header = mp_game_list_message_header[0];
    request.f18 = arg1;
    state = (MpFilterRequestLobby *)mp_session;
    arg0[0xC] = 1;
    state->busy = 1;
    state->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_31((u8 *)&request, (s32)net_forward_game_list_remove_filter_reply, 0));
    profile = online_session_state_short;
    ok = 1;
    while (arg0[0xC] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            state->error = 0x41;
            if (state->first_error == 0) {
                state->first_error = 0x41;
            }
            ok = 0;
            break;
        }
        state->in_wait_update = 1;
        net_run_wait_update_callback();
        state->in_wait_update = 0;
        if (net_request_check_timeout((u8 *)state, 1) == 0) {
            ok = 0;
            break;
        }
    }
    state->busy = 0;
    arg0[0xC] = 0;
    if (ok != 0) {
        result = *(s32 *)(arg0 + 0x10);
        if (result != -0x3D4 && result != 0) {
            state->error = 0x51;
            if (state->first_error == 0) {
                state->first_error = 0x51;
            }
            ok = 0;
        }
    }
    return ok;
}
