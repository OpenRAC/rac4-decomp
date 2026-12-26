#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u16 header;
    u8 pad2[0x16];
    s32 f18;
    u8 pad1C[4];
} MpLadderCountRequest;

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
} MpLadderCountLobby;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_forward_ladder_entry_count_reply(void);
extern s32 net_send_request_1_d8(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_ladder_message_header[];
extern MpLadderCountLobby *mp_session;
extern u8 online_session_state_short[];

/* Starts a menu request, polls it to completion, and returns its result on success. */
s32 mp_ladder_get_entry_count(u8 *arg0, s32 arg1) {
    MpLadderCountRequest sp;
    MpLadderCountLobby *ctx;
    u8 *state;
    s32 ok;

    sp.header = mp_ladder_message_header[0];
    sp.f18 = arg1;
    ctx = mp_session;
    arg0[0x15] = 1;
    ctx->busy = 1;
    ctx->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_d8((u8 *)&sp, (s32)net_forward_ladder_entry_count_reply, 0));
    state = online_session_state_short;
    ok = 1;
    while (arg0[0x15] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            ctx->error = 0x66;
            if (ctx->first_error == 0) {
                ctx->first_error = 0x66;
            }
            ok = 0;
            break;
        }
        ctx->in_wait_update = 1;
        net_run_wait_update_callback();
        ctx->in_wait_update = 0;
        if (net_request_check_timeout((u8 *)ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    arg0[0x15] = 0;
    ctx->busy = 0;
    if (ok != 0 && *(s32 *)(arg0 + 0x30) != 0) {
        ok = 0;
    }
    return ok ? *(s32 *)(arg0 + 0x34) : 0;
}
